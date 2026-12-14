#include "flavour.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace ss
{
namespace
{
const char* const kSettings[ 3 ] = { "soft", "grain", "move" };

ParseResult Fail( const std::string& reason )
{
	ParseResult r;
	r.ok    = false;
	r.error = reason;
	return r;
}

bool IsSpace( char c )
{
	return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\v';
}

std::string Trim( const std::string& s )
{
	size_t a = 0, b = s.size();
	while( a < b && IsSpace( s[ a ] ) )
		++a;
	while( b > a && IsSpace( s[ b - 1 ] ) )
		--b;
	return s.substr( a, b - a );
}

std::vector< std::string > Words( const std::string& s )
{
	std::vector< std::string > out;
	std::string cur;
	for( char c : s )
	{
		if( IsSpace( c ) )
		{
			if( !cur.empty() )
				out.push_back( cur ), cur.clear();
		}
		else
			cur += c;
	}
	if( !cur.empty() )
		out.push_back( cur );
	return out;
}

std::vector< std::string > Split( const std::string& s, char sep )
{
	std::vector< std::string > out;
	size_t start = 0;
	for( size_t i = 0; i <= s.size(); ++i )
	{
		if( i == s.size() || s[ i ] == sep )
		{
			out.push_back( s.substr( start, i - start ) );
			start = i + 1;
		}
	}
	return out;
}

std::string Lower( std::string s )
{
	for( char& c : s )
		if( c >= 'A' && c <= 'Z' )
			c = char( c - 'A' + 'a' );
	return s;
}

bool IsHex( char c )
{
	return ( c >= '0' && c <= '9' ) || ( c >= 'a' && c <= 'f' ) || ( c >= 'A' && c <= 'F' );
}

int HexVal( char c )
{
	if( c >= '0' && c <= '9' )
		return c - '0';
	if( c >= 'a' && c <= 'f' )
		return c - 'a' + 10;
	return c - 'A' + 10;
}

bool NameCharOk( char c )
{
	return ( c >= 'A' && c <= 'Z' ) || ( c >= 'a' && c <= 'z' ) || ( c >= '0' && c <= '9' ) ||
		   c == ' ' || c == '-' || c == '\'' || c == '&' || c == '!' || c == '.';
}

std::string PercentDecode( const std::string& s )
{
	std::string out;
	for( size_t i = 0; i < s.size(); ++i )
	{
		if( s[ i ] == '%' && i + 2 < s.size() + 0 && IsHex( s[ i + 1 ] ) && IsHex( s[ i + 2 ] ) )
		{
			out += char( HexVal( s[ i + 1 ] ) * 16 + HexVal( s[ i + 2 ] ) );
			i += 2;
		}
		else if( s[ i ] == '+' )
			out += ' ';
		else
			out += s[ i ];
	}
	return out;
}

double ToLinear( double c )
{
	return c <= 0.04045 ? c / 12.92 : std::pow( ( c + 0.055 ) / 1.055, 2.4 );
}

double ToSrgb( double c )
{
	c = std::min( 1.0, std::max( 0.0, c ) );
	return c <= 0.0031308 ? c * 12.92 : 1.055 * std::pow( c, 1.0 / 2.4 ) - 0.055;
}
}// namespace

ParseResult Parse( const std::string& input )
{
	std::string s = Trim( input );
	if( s.find( "://" ) != std::string::npos )
	{
		size_t hash = s.find( '#' );
		if( hash == std::string::npos )
			return Fail( "link has no flavour in it" );
		s = Trim( PercentDecode( s.substr( hash + 1 ) ) );
	}
	if( s.empty() )
		return Fail( "empty" );
	if( s.size() > 400 )
		return Fail( "too long" );

	std::vector< std::string > parts = Split( s, '/' );
	for( std::string& p : parts )
		p = Trim( p );

	std::string head = Lower( parts[ 0 ] );
	bool versioned   = head.size() > 9 && head.compare( 0, 9, "softserve" ) == 0;
	for( size_t i = 9; versioned && i < head.size(); ++i )
		if( head[ i ] < '0' || head[ i ] > '9' )
			versioned = false;
	if( !versioned )
		return Fail( "does not start with softserve1" );
	if( head != "softserve1" )
		return Fail( "made by a newer Soft Serve" );
	if( parts.size() < 3 )
		return Fail( "needs a name and colours" );

	Flavour f;
	std::vector< std::string > nameWords = Words( parts[ 1 ] );
	for( size_t i = 0; i < nameWords.size(); ++i )
		f.name += ( i ? " " : "" ) + nameWords[ i ];
	if( f.name.empty() )
		return Fail( "name is empty" );
	for( char c : f.name )
		if( !NameCharOk( c ) )
			return Fail( "name has a character that is not allowed" );
	if( f.name.size() > 32 )
		return Fail( "name is longer than 32 characters" );

	std::vector< std::string > cols = Words( parts[ 2 ] );
	if( cols.size() < 4 )
		return Fail( "needs at least 4 colours" );
	if( cols.size() > 6 )
		return Fail( "has more than 6 colours" );
	for( size_t i = 0; i < cols.size(); ++i )
	{
		std::string c = cols[ i ];
		if( !c.empty() && c[ 0 ] == '#' )
			c = c.substr( 1 );
		bool ok = c.size() == 6;
		for( char ch : c )
			ok = ok && IsHex( ch );
		if( !ok )
			return Fail( "colour " + std::to_string( i + 1 ) + " is not six hex digits" );
		for( char& ch : c )
			if( ch >= 'a' && ch <= 'f' )
				ch = char( ch - 'a' + 'A' );
		f.colours.push_back( c );
	}

	for( size_t p = 3; p < parts.size(); ++p )
	{
		std::vector< std::string > w = Words( parts[ p ] );
		if( w.empty() )
			continue;
		if( w.size() % 2 != 0 )
			return Fail( "setting " + std::to_string( p - 2 ) + " needs a word and a number" );
		for( size_t q = 0; q < w.size(); q += 2 )
		{
			std::string key = Lower( w[ q ] );
			int* target     = key == kSettings[ 0 ] ? &f.soft : key == kSettings[ 1 ] ? &f.grain : key == kSettings[ 2 ] ? &f.move : nullptr;
			if( !target )
				continue;// a word from a later version: skipped
			const std::string& num = w[ q + 1 ];
			bool digits            = !num.empty() && num.size() <= 3;
			for( char ch : num )
				digits = digits && ch >= '0' && ch <= '9';
			if( !digits || std::atoi( num.c_str() ) > 100 )
				return Fail( key + " is not a whole number from 0 to 100" );
			*target = std::atoi( num.c_str() );
		}
	}
	ParseResult r;
	r.ok      = true;
	r.flavour = f;
	return r;
}

std::string Write( const Flavour& f )
{
	std::string cols;
	for( size_t i = 0; i < f.colours.size(); ++i )
		cols += ( i ? " " : "" ) + f.colours[ i ];
	return "softserve1 / " + f.name + " / " + cols + " / soft " + std::to_string( f.soft ) +
		   " / grain " + std::to_string( f.grain ) + " / move " + std::to_string( f.move );
}

Tub ParseTub( const std::string& text, const std::string& fallbackName )
{
	Tub tub;
	size_t start = 0;
	int lineNo   = 0;
	while( start <= text.size() )
	{
		size_t end = text.find_first_of( "\r\n", start );
		if( end == std::string::npos )
			end = text.size();
		std::string line = Trim( text.substr( start, end - start ) );
		++lineNo;
		// \r\n is one line break
		start = end + ( end + 1 < text.size() && text[ end ] == '\r' && text[ end + 1 ] == '\n' ? 2 : 1 );
		if( line.empty() )
		{
			if( end >= text.size() )
				break;
			continue;
		}
		if( line[ 0 ] == '#' )
		{
			if( tub.name.empty() && tub.flavours.empty() )
				tub.name = Trim( line.substr( 1 ) );
		}
		else
		{
			ParseResult r = Parse( line );
			if( !r.ok )
				tub.problems.push_back( "line " + std::to_string( lineNo ) + ": " + r.error );
			else if( tub.flavours.size() >= 8 )
				tub.problems.push_back( "line " + std::to_string( lineNo ) + ": a tub holds 8 flavours" );
			else
				tub.flavours.push_back( r.flavour );
		}
		if( end >= text.size() )
			break;
	}
	if( tub.name.empty() )
		tub.name = fallbackName.empty() ? "Tub" : fallbackName;
	return tub;
}

std::string WriteTub( const Tub& tub )
{
	std::string out = "# " + tub.name + "\n";
	for( const Flavour& f : tub.flavours )
		out += Write( f ) + "\n";
	return out;
}

Lab HexToLab( const std::string& hex )
{
	long n   = std::strtol( hex.c_str(), nullptr, 16 );
	double r = ToLinear( ( ( n >> 16 ) & 255 ) / 255.0 );
	double g = ToLinear( ( ( n >> 8 ) & 255 ) / 255.0 );
	double b = ToLinear( ( n & 255 ) / 255.0 );
	double l = std::cbrt( 0.4122214708 * r + 0.5363325363 * g + 0.0514459929 * b );
	double m = std::cbrt( 0.2119034982 * r + 0.6806995451 * g + 0.1073969566 * b );
	double s = std::cbrt( 0.0883024619 * r + 0.2817188376 * g + 0.6299787005 * b );
	Lab out;
	out.L = 0.2104542553 * l + 0.7936177850 * m - 0.0040720468 * s;
	out.a = 1.9779984951 * l - 2.4285922050 * m + 0.4505937099 * s;
	out.b = 0.0259040371 * l + 0.7827717662 * m - 0.8086757660 * s;
	return out;
}

void LabToSrgb( const Lab& lab, double rgb[ 3 ] )
{
	double l_ = lab.L + 0.3963377774 * lab.a + 0.2158037573 * lab.b;
	double m_ = lab.L - 0.1055613458 * lab.a - 0.0638541728 * lab.b;
	double s_ = lab.L - 0.0894841775 * lab.a - 1.2914855480 * lab.b;
	double l = l_ * l_ * l_, m = m_ * m_ * m_, s = s_ * s_ * s_;
	rgb[ 0 ] = ToSrgb( 4.0767416621 * l - 3.3077115913 * m + 0.2309699292 * s );
	rgb[ 1 ] = ToSrgb( -1.2684380046 * l + 2.6097574011 * m - 0.3413193965 * s );
	rgb[ 2 ] = ToSrgb( -0.0041960863 * l - 0.7034186147 * m + 1.7076147010 * s );
}

std::string SrgbToHex( const double rgb[ 3 ] )
{
	char buf[ 8 ];
	int v[ 3 ];
	for( int i = 0; i < 3; ++i )
		v[ i ] = int( std::floor( std::min( 1.0, std::max( 0.0, rgb[ i ] ) ) * 255.0 + 0.5 ) );
	std::snprintf( buf, sizeof buf, "%02X%02X%02X", v[ 0 ], v[ 1 ], v[ 2 ] );
	return buf;
}

std::string LabToHex( const Lab& lab )
{
	double rgb[ 3 ];
	LabToSrgb( lab, rgb );
	return SrgbToHex( rgb );
}

Lab MixLab( const Lab& x, const Lab& y, double t )
{
	Lab o;
	o.L = x.L + ( y.L - x.L ) * t;
	o.a = x.a + ( y.a - x.a ) * t;
	o.b = x.b + ( y.b - x.b ) * t;
	return o;
}

Look LookOf( const Flavour& f )
{
	Look look;
	for( int i = 0; i < 6; ++i )
		look.lab[ i ] = HexToLab( f.colours.empty() ? std::string( "000000" ) : f.colours[ i % f.colours.size() ] );
	look.soft  = f.soft / 100.0;
	look.grain = f.grain / 100.0;
	look.move  = f.move / 100.0;
	return look;
}

Look Blend( const Look& a, const Look& b, double t )
{
	Look o;
	for( int i = 0; i < 6; ++i )
		o.lab[ i ] = MixLab( a.lab[ i ], b.lab[ i ], t );
	o.soft  = a.soft + ( b.soft - a.soft ) * t;
	o.grain = a.grain + ( b.grain - a.grain ) * t;
	o.move  = a.move + ( b.move - a.move ) * t;
	return o;
}

Look LookAt( const std::vector< Flavour >& flavours, double knob )
{
	size_t n = flavours.size();
	if( n == 0 )
		return Look();
	if( n == 1 )
		return LookOf( flavours[ 0 ] );
	double x = std::min( 1.0, std::max( 0.0, knob ) ) * double( n - 1 );
	size_t i = std::min( n - 2, size_t( std::floor( x ) ) );
	double t = x - double( i );
	t        = t * t * ( 3.0 - 2.0 * t );
	return Blend( LookOf( flavours[ i ] ), LookOf( flavours[ i + 1 ] ), t );
}

int Nearest( const std::vector< Flavour >& flavours, double knob )
{
	if( flavours.empty() )
		return -1;
	return int( std::floor( std::min( 1.0, std::max( 0.0, knob ) ) * double( flavours.size() - 1 ) + 0.5 ) );
}
}// namespace ss
