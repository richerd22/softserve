// Runs flavour/tests.txt and flavour/blend-tests.txt against the C++ reader.
// Build and run with: sh plugin/test.sh
#include "../src/flavour.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

static int pass = 0;
static std::vector< std::string > failures;

static void Check( const std::string& label, const std::string& got, const std::string& want )
{
	if( got == want )
		++pass;
	else
		failures.push_back( label + "\n    want: " + want + "\n    got:  " + got );
}

static std::vector< std::string > Lines( const std::string& file )
{
	std::ifstream in( file, std::ios::binary );
	if( !in )
	{
		std::fprintf( stderr, "cannot read %s\n", file.c_str() );
		std::exit( 2 );
	}
	std::vector< std::string > out;
	std::string line;
	while( std::getline( in, line ) )
		out.push_back( line );
	return out;
}

static bool HexClose( const std::string& x, const std::string& y )
{
	for( int i = 0; i < 6; i += 2 )
		if( std::abs( std::strtol( x.substr( i, 2 ).c_str(), nullptr, 16 ) - std::strtol( y.substr( i, 2 ).c_str(), nullptr, 16 ) ) > 1 )
			return false;
	return true;
}

int main( int argc, char** argv )
{
	std::string root = argc > 1 ? argv[ 1 ] : ".";
	const char* writeTo = std::getenv( "SOFTSERVE_WRITE" );
	const char* crossFrom = std::getenv( "SOFTSERVE_CROSS" );
	std::ofstream written;
	if( writeTo )
		written.open( writeTo, std::ios::binary );

	// ---- codes ----
	std::vector< std::string > lines = Lines( root + "/flavour/tests.txt" );
	std::string input;
	int inLine = 0;
	bool haveInput = false;
	for( size_t i = 0; i < lines.size(); ++i )
	{
		const std::string& l = lines[ i ];
		if( l.compare( 0, 3, "in:" ) == 0 )
		{
			input     = l.substr( 3 );
			if( !input.empty() && input[ 0 ] == ' ' )
				input = input.substr( 1 );
			inLine    = int( i + 1 );
			haveInput = true;
		}
		else if( haveInput && ( l.compare( 0, 3, "ok:" ) == 0 || l.compare( 0, 4, "err:" ) == 0 ) )
		{
			ss::ParseResult r = ss::Parse( input );
			std::string got   = r.ok ? "ok: " + ss::Write( r.flavour ) : "err: " + r.error;
			Check( "tests.txt line " + std::to_string( inLine ), got, l );
			if( l.compare( 0, 3, "ok:" ) == 0 )
			{
				std::string ok    = l.substr( 4 );
				ss::ParseResult a = ss::Parse( ok );
				Check( "tests.txt line " + std::to_string( inLine ) + " reads back", a.ok ? ss::Write( a.flavour ) : "err: " + a.error, ok );
				if( written && r.ok )
					written << ss::Write( r.flavour ) << "\n";
			}
			haveInput = false;
		}
	}

	// ---- tubs: the same cases as tools/test-flavour.mjs ----
	std::string tubText = "# Test Tub\n\nsoftserve1 / A / 000000 111111 222222 333333\n# a note\nnope\n";
	for( int i = 0; i < 8; ++i )
		tubText += ( i ? "\n" : "" ) + std::string( "softserve1 / B" ) + std::to_string( i ) + " / 000000 111111 222222 333333";
	ss::Tub tub = ss::ParseTub( tubText, "file" );
	Check( "tub name", tub.name, "Test Tub" );
	Check( "tub holds 8", std::to_string( tub.flavours.size() ), "8" );
	std::string problems;
	for( size_t i = 0; i < tub.problems.size(); ++i )
		problems += ( i ? "; " : "" ) + tub.problems[ i ];
	Check( "tub problems", problems, "line 5: does not start with softserve1; line 13: a tub holds 8 flavours" );
	Check( "tub fallback name", ss::ParseTub( "softserve1 / A / 000000 111111 222222 333333", "My File" ).name, "My File" );
	Check( "tub with CRLF", std::to_string( ss::ParseTub( "# W\r\nsoftserve1 / A / 000000 111111 222222 333333\r\nsoftserve1 / B / 000000 111111 222222 333333\r\n", "" ).flavours.size() ), "2" );

	// ---- blending ----
	std::vector< std::string > blend = Lines( root + "/flavour/blend-tests.txt" );
	std::string fa, fb;
	for( size_t i = 0; i < blend.size(); ++i )
	{
		const std::string& l = blend[ i ];
		std::string label    = "blend-tests.txt line " + std::to_string( i + 1 );
		if( l.compare( 0, 4, "mix " ) == 0 )
		{
			std::istringstream s( l.substr( 4 ) );
			std::string a, b, eq, want;
			double t;
			s >> a >> b >> t >> eq >> want;
			std::string got = ss::LabToHex( ss::MixLab( ss::HexToLab( a ), ss::HexToLab( b ), t ) );
			Check( label, HexClose( got, want ) ? want : got, want );
		}
		else if( l.compare( 0, 3, "a: " ) == 0 )
			fa = l.substr( 3 );
		else if( l.compare( 0, 3, "b: " ) == 0 )
			fb = l.substr( 3 );
		else if( l.compare( 0, 8, "flavour " ) == 0 )
		{
			std::istringstream s( l.substr( 8 ) );
			double t;
			std::string eq, word;
			s >> t >> eq;
			std::vector< std::string > want( 6 );
			for( auto& w : want )
				s >> w;
			double soft, grain, move;
			s >> word >> soft >> word >> grain >> word >> move;
			ss::Look look = ss::Blend( ss::LookOf( ss::Parse( fa ).flavour ), ss::LookOf( ss::Parse( fb ).flavour ), t );
			bool ok       = std::fabs( look.soft - soft ) < 5e-4 && std::fabs( look.grain - grain ) < 5e-4 && std::fabs( look.move - move ) < 5e-4;
			std::string got;
			for( int k = 0; k < 6; ++k )
			{
				std::string h = ss::LabToHex( look.lab[ k ] );
				ok            = ok && HexClose( h, want[ k ] );
				got += ( k ? " " : "" ) + h;
			}
			Check( label, ok ? "match" : got, "match" );
		}
	}

	// ---- codes the JavaScript side wrote must read here and write back the same ----
	if( crossFrom )
	{
		std::ifstream in( crossFrom, std::ios::binary );
		std::string line;
		while( std::getline( in, line ) )
		{
			if( line.empty() )
				continue;
			ss::ParseResult r = ss::Parse( line );
			Check( "written by JavaScript: " + line, r.ok ? ss::Write( r.flavour ) : "err: " + r.error, line );
		}
	}

	for( const std::string& f : failures )
		std::printf( "FAIL %s\n", f.c_str() );
	std::printf( "C++ flavour tests: %d passed, %d failed\n", pass, int( failures.size() ) );
	return failures.empty() ? 0 : 1;
}
