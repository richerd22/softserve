#include <cctype>
#include "store.h"
#include "../generated/builtin_flavours.h"
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>

#if defined( _WIN32 )
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace fs = std::filesystem;

namespace ss
{
namespace
{
const char* const kMine = "My Flavours";

fs::path ModulePath()
{
#if defined( _WIN32 )
	HMODULE mod = nullptr;
	if( !GetModuleHandleExW( GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
							 reinterpret_cast< LPCWSTR >( &ModulePath ), &mod ) )
		return fs::path();
	wchar_t buf[ 32768 ];
	DWORD n = GetModuleFileNameW( mod, buf, 32768 );
	if( n == 0 || n >= 32768 )
		return fs::path();
	return fs::path( std::wstring( buf, n ) );
#else
	Dl_info info;
	if( !dladdr( reinterpret_cast< void* >( &ModulePath ), &info ) || !info.dli_fname )
		return fs::path();
	return fs::path( info.dli_fname );
#endif
}

bool ReadSmallFile( const fs::path& p, std::string& out )
{
	std::error_code ec;
	if( fs::file_size( p, ec ) > 64 * 1024 || ec )
		return false;
	std::ifstream in( p, std::ios::binary );
	if( !in )
		return false;
	std::ostringstream s;
	s << in.rdbuf();
	out = s.str();
	return true;
}

std::string MineFileName( int n )
{
	return n == 1 ? std::string( kMine ) + ".txt" : std::string( kMine ) + " " + std::to_string( n ) + ".txt";
}

std::string MineTubName( int n )
{
	return n == 1 ? std::string( kMine ) : std::string( kMine ) + " " + std::to_string( n );
}
}// namespace

std::string FlavoursFolder()
{
	if( const char* env = std::getenv( "SOFTSERVE_FLAVOURS" ) )// for tests
		return env;
	fs::path bin = ModulePath();
	if( bin.empty() )
		return std::string();
	std::error_code ec;
	// An existing Flavours folder within four levels up wins.
	fs::path dir = bin.parent_path();
	for( int i = 0; i < 4 && !dir.empty(); ++i, dir = dir.parent_path() )
	{
		if( fs::is_directory( dir / "Flavours", ec ) )
			return ( dir / "Flavours" ).u8string();
		if( dir == dir.parent_path() )
			break;
	}
	// Otherwise: next to the .bundle on a Mac, next to the library elsewhere.
	fs::path base = bin.parent_path();
	for( fs::path p = bin.parent_path(); !p.empty() && p != p.parent_path(); p = p.parent_path() )
	{
		if( p.extension() == ".bundle" )
		{
			base = p.parent_path();
			break;
		}
	}
	return ( base / "Flavours" ).u8string();
}

// File order: by name without ".txt", numbers by value, so
// "My Flavours" < "My Flavours 2" < "My Flavours 10".
static bool NaturalLess( const std::string& a, const std::string& b )
{
	size_t i = 0, j = 0;
	while( i < a.size() && j < b.size() )
	{
		if( isdigit( (unsigned char)a[ i ] ) && isdigit( (unsigned char)b[ j ] ) )
		{
			size_t i2 = i, j2 = j;
			while( i2 < a.size() && a[ i2 ] == '0' ) ++i2;
			while( j2 < b.size() && b[ j2 ] == '0' ) ++j2;
			size_t ie = i2, je = j2;
			while( ie < a.size() && isdigit( (unsigned char)a[ ie ] ) ) ++ie;
			while( je < b.size() && isdigit( (unsigned char)b[ je ] ) ) ++je;
			if( ie - i2 != je - j2 )
				return ie - i2 < je - j2;
			int c = a.compare( i2, ie - i2, b, j2, je - j2 );
			if( c )
				return c < 0;
			i = ie, j = je;
			continue;
		}
		int ca = tolower( (unsigned char)a[ i ] ), cb = tolower( (unsigned char)b[ j ] );
		if( ca != cb )
			return ca < cb;
		++i, ++j;
	}
	return a.size() - i < b.size() - j;
}

std::vector< TubEntry > LoadTubs( std::vector< std::string >& log )
{
	std::vector< TubEntry > tubs;
	for( int i = 0; i < kNumBuiltinTubs; ++i )
	{
		TubEntry e;
		e.tub = ParseTub( kBuiltinTubs[ i ].text, kBuiltinTubs[ i ].file );
		for( const std::string& p : e.tub.problems )
			log.push_back( "built-in tub " + e.tub.name + ": " + p );
		tubs.push_back( e );
	}

	std::string folder = FlavoursFolder();
	std::error_code ec;
	if( folder.empty() || !fs::is_directory( fs::u8path( folder ), ec ) )
		return tubs;

	std::vector< fs::path > files;
	for( fs::directory_iterator it( fs::u8path( folder ), ec ), end; !ec && it != end; it.increment( ec ) )
	{
		const fs::path& p = it->path();
		std::string ext   = p.extension().u8string();
		std::transform( ext.begin(), ext.end(), ext.begin(), []( unsigned char c ) { return char( std::tolower( c ) ); } );
		if( ext == ".txt" && it->is_regular_file( ec ) && p.filename().u8string()[ 0 ] != '.' )
			files.push_back( p );
	}
	std::sort( files.begin(), files.end(), []( const fs::path& a, const fs::path& b ) {
		return NaturalLess( a.stem().u8string(), b.stem().u8string() );
	} );
	for( const fs::path& p : files )
	{
		if( tubs.size() >= 200 )
		{
			log.push_back( "more than 200 tubs - the rest are left out" );
			break;
		}
		std::string text;
		if( !ReadSmallFile( p, text ) )
		{
			log.push_back( p.filename().u8string() + ": could not be read (or is over 64 KB)" );
			continue;
		}
		TubEntry e;
		e.tub  = ParseTub( text, p.stem().u8string() );
		e.file = p.u8string();
		for( const std::string& problem : e.tub.problems )
			log.push_back( p.filename().u8string() + " " + problem );
		if( e.tub.flavours.empty() )
		{
			log.push_back( p.filename().u8string() + ": no flavours in it - left out" );
			continue;
		}
		tubs.push_back( e );
	}
	return tubs;
}

std::string NextKeptName()
{
	std::set< std::string > used;
	std::string folder = FlavoursFolder();
	for( int n = 1; n < 1000 && !folder.empty(); ++n )
	{
		std::string text;
		if( !ReadSmallFile( fs::u8path( folder ) / MineFileName( n ), text ) )
			break;
		for( const Flavour& f : ParseTub( text, "" ).flavours )
			used.insert( f.name );
	}
	for( int i = 1;; ++i )
	{
		std::string name = "Kept " + std::to_string( i );
		if( !used.count( name ) )
			return name;
	}
}

std::string KeepFlavour( const Flavour& f, std::string& error )
{
	std::string folder = FlavoursFolder();
	if( folder.empty() )
	{
		error = "cannot tell where the plugin is installed";
		return std::string();
	}
	std::error_code ec;
	fs::create_directories( fs::u8path( folder ), ec );
	if( ec )
	{
		error = "cannot make the Flavours folder: " + ec.message();
		return std::string();
	}
	for( int n = 1; n < 1000; ++n )
	{
		fs::path p = fs::u8path( folder ) / MineFileName( n );
		std::string text;
		bool exists = fs::exists( p, ec );
		if( exists && !ReadSmallFile( p, text ) )
			continue;
		if( exists && ParseTub( text, "" ).flavours.size() >= 8 )
			continue;
		std::ofstream out( p, std::ios::binary | std::ios::app );
		if( !out )
		{
			error = "cannot write " + p.u8string();
			return std::string();
		}
		if( !exists )
			out << "# " << MineTubName( n ) << "\n";
		else if( !text.empty() && text.back() != '\n' )
			out << "\n";
		out << Write( f ) << "\n";
		out.flush();
		if( !out )
		{
			error = "writing " + p.u8string() + " failed";
			return std::string();
		}
		return p.u8string();
	}
	error = "too many My Flavours files";
	return std::string();
}
}// namespace ss
