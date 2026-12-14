// Soft Serve - flavour codes, OKLab, blending. C++ side.
// The JavaScript side is site/js/flavour.js. Both must pass flavour/tests.txt and
// flavour/blend-tests.txt. Change one, change the other.
//
// No OpenGL, no FFGL, no file system in here, so it builds and tests anywhere.
#pragma once
#include <string>
#include <vector>

namespace ss
{
struct Flavour
{
	std::string name;
	std::vector< std::string > colours;// 4 to 6, six upper-case hex digits each, no #
	int soft  = 60;
	int grain = 15;
	int move  = 35;
};

struct ParseResult
{
	bool ok = false;
	Flavour flavour;
	std::string error;
};

// Reads one code (or a link with a code after the #). Never throws.
ParseResult Parse( const std::string& input );
std::string Write( const Flavour& f );

struct Tub
{
	std::string name;
	std::vector< Flavour > flavours;// up to 8
	std::vector< std::string > problems;
};
// A tub file: up to 8 flavour lines. # starts a note; the first note names the tub.
Tub ParseTub( const std::string& text, const std::string& fallbackName );
std::string WriteTub( const Tub& tub );

struct Lab
{
	double L = 0, a = 0, b = 0;
};
Lab HexToLab( const std::string& hex );
std::string LabToHex( const Lab& lab );
Lab MixLab( const Lab& x, const Lab& y, double t );
void LabToSrgb( const Lab& lab, double rgb[ 3 ] );// 0..1, clamped
std::string SrgbToHex( const double rgb[ 3 ] );

// What the shader gets: six OKLab colours and the settings as 0..1.
struct Look
{
	Lab lab[ 6 ];
	double soft = 0.6, grain = 0.15, move = 0.35;
};
Look LookOf( const Flavour& f );
Look Blend( const Look& a, const Look& b, double t );
// Flavour knob 0..1 across a tub, eased between steps. Same as lookAt in flavour.js.
Look LookAt( const std::vector< Flavour >& flavours, double knob );
int Nearest( const std::vector< Flavour >& flavours, double knob );
}// namespace ss
