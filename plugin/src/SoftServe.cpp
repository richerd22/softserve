// Soft Serve - the FFGL source plugin.
// Everything about the look is in shader/core.glsl (shared with the site).
// Everything about the flavor format is in flavor.cpp (shared tests with the site).
// This file wires those to Resolume's knobs.
#include "SoftServe.h"
#include "../generated/core_glsl.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>

using namespace ffglex;

static CFFGLPluginInfo PluginInfo(
	PluginFactory< SoftServe >,
	"SFSV",                // unique ID
	"Soft Serve",          // name, 16 characters at most
	2,                     // API major
	1,                     // API minor
	1,                     // plugin major
	0,                     // plugin minor
	FF_SOURCE,
	"A living gradient. Leave it, play it, share it.",
	"Third Polar Arch - softserve.cold.fyi" );

static const char kVertex[] = R"(#version 410 core
layout( location = 0 ) in vec4 vPosition;
layout( location = 1 ) in vec2 vUV;
out vec2 uv;
void main()
{
	gl_Position = vPosition;
	uv = vUV;
}
)";

static std::string FragmentSource()
{
	std::string s = "#version 410 core\n";
	for( int i = 0; kCoreGlsl[ i ]; ++i )
		s += kCoreGlsl[ i ];
	s += R"(
in vec2 uv;
out vec4 fragColor;
void main()
{
	vec2 fc = uv * uRes;
	vec3 c = softserve_color( fc );
	fragColor = vec4( softserve_finish( c, fc ), 1.0 );
}
)";
	return s;
}

static const char* const kUniforms[ 11 ] = { "uRes", "uT", "uLab", "uSoft", "uGrain", "uMove", "uMelt", "uPulse", "uSwirl", "uSeed", nullptr };

// ---- color helpers for the pickers ----
static void RgbToHsv( const double rgb[ 3 ], float& h, float& s, float& v )
{
	double mx = std::max( rgb[ 0 ], std::max( rgb[ 1 ], rgb[ 2 ] ) );
	double mn = std::min( rgb[ 0 ], std::min( rgb[ 1 ], rgb[ 2 ] ) );
	double d  = mx - mn;
	double hh = 0.0;
	if( d > 1e-9 )
	{
		if( mx == rgb[ 0 ] )
			hh = std::fmod( ( rgb[ 1 ] - rgb[ 2 ] ) / d, 6.0 );
		else if( mx == rgb[ 1 ] )
			hh = ( rgb[ 2 ] - rgb[ 0 ] ) / d + 2.0;
		else
			hh = ( rgb[ 0 ] - rgb[ 1 ] ) / d + 4.0;
		hh /= 6.0;
		if( hh < 0.0 )
			hh += 1.0;
	}
	h = float( hh );
	s = float( mx > 1e-9 ? d / mx : 0.0 );
	v = float( mx );
}

static void HsvToRgb( float h, float s, float v, double rgb[ 3 ] )
{
	double hh = std::fmod( double( h ), 1.0 ) * 6.0;
	if( hh < 0.0 )
		hh += 6.0;
	double c = double( v ) * double( s );
	double x = c * ( 1.0 - std::fabs( std::fmod( hh, 2.0 ) - 1.0 ) );
	double m = double( v ) - c;
	double r = 0, g = 0, b = 0;
	switch( int( hh ) % 6 )
	{
	case 0: r = c, g = x; break;
	case 1: r = x, g = c; break;
	case 2: g = c, b = x; break;
	case 3: g = x, b = c; break;
	case 4: r = x, b = c; break;
	default: r = c, b = x; break;
	}
	rgb[ 0 ] = r + m, rgb[ 1 ] = g + m, rgb[ 2 ] = b + m;
}

// ---- plugin ----

SoftServe::SoftServe() :
	engine( uint32_t( std::chrono::steady_clock::now().time_since_epoch().count() & 0xFFFFFFFFu ) ),
	start( std::chrono::steady_clock::now() )
{
	SetMinInputs( 0 );
	SetMaxInputs( 0 );
	display[ 0 ] = textOut[ 0 ] = 0;
	for( int i = 0; i < 11; ++i )
		loc[ i ] = -1;

	// Default pickers: the first built-in flavor.
	for( int i = 0; i < 6; ++i )
		hsb[ i ][ 0 ] = 0.0f, hsb[ i ][ 1 ] = 0.0f, hsb[ i ][ 2 ] = 1.0f, hsb[ i ][ 3 ] = 1.0f;

	std::vector< std::string > log;
	tubs = ss::LoadTubs( log );
	for( const std::string& l : log )
		Log( l );
	if( !tubs.empty() && !tubs[ 0 ].tub.flavors.empty() )
	{
		ss::Look first = ss::LookOf( tubs[ 0 ].tub.flavors[ 0 ] );
		for( int i = 0; i < 6; ++i )
		{
			double rgb[ 3 ];
			ss::LabToSrgb( first.lab[ i ], rgb );
			RgbToHsv( rgb, hsb[ i ][ 0 ], hsb[ i ][ 1 ], hsb[ i ][ 2 ] );
		}
	}

	SetParamInfof( PT_FLAVOR, "Flavor", FF_TYPE_STANDARD );
	SetParamInfof( PT_MELT, "Melt", FF_TYPE_STANDARD );
	SetParamInfof( PT_SWIRL, "Swirl", FF_TYPE_EVENT );
	SetParamInfof( PT_SPRINKLES, "Sprinkles", FF_TYPE_STANDARD );
	SetParamInfof( PT_PULSE, "Pulse", FF_TYPE_STANDARD );
	SetOptionParamInfo( PT_TUB, "Tub", unsigned( std::max< size_t >( 1, tubs.size() ) ), 0.0f );
	if( tubs.empty() )
		SetParamElementInfo( PT_TUB, 0, "(none)", 0.0f );
	for( size_t i = 0; i < tubs.size(); ++i )
		SetParamElementInfo( PT_TUB, unsigned( i ), tubs[ i ].tub.name.c_str(), float( i ) );
	SetParamInfo( PT_FOLLOW, "Follow the beat", FF_TYPE_BOOLEAN, false );
	SetParamInfo( PT_PASTE, "Paste flavor", FF_TYPE_TEXT, "" );
	SetParamInfof( PT_KEEP, "Keep this one", FF_TYPE_EVENT );
	SetParamInfo( PT_MAKE, "Make your own", FF_TYPE_BOOLEAN, false );
	for( int i = 0; i < 6; ++i )
	{
		std::string n = "Color " + std::to_string( i + 1 );
		SetParamInfof( HueID( i ) + 0, n.c_str(), FF_TYPE_HUE );
		SetParamInfof( HueID( i ) + 1, ( n + " Sat" ).c_str(), FF_TYPE_SATURATION );
		SetParamInfof( HueID( i ) + 2, ( n + " Bri" ).c_str(), FF_TYPE_BRIGHTNESS );
		SetParamInfof( HueID( i ) + 3, ( n + " Alpha" ).c_str(), FF_TYPE_ALPHA );
		SetParamVisibility( HueID( i ), false, false );// shown when Make your own is on
	}

	// For tests: SOFTSERVE_FREEZE=<time> stops the clock and the grain.
	if( const char* f = std::getenv( "SOFTSERVE_FREEZE" ) )
	{
		engine.frozen = true;
		engine.t      = std::atof( f );
	}
}

void SoftServe::Log( const std::string& s ) const
{
	std::string line = "Soft Serve: " + s;
	FFGLLog::LogToHost( line.c_str() );
}

double SoftServe::Now() const
{
	return std::chrono::duration< double >( std::chrono::steady_clock::now() - start ).count();
}

FFResult SoftServe::InitGL( const FFGLViewportStruct* vp )
{
	if( !shader.Compile( kVertex, FragmentSource().c_str() ) )
	{
		Log( "the shader did not compile on this machine" );
		DeInitGL();
		return FF_FAIL;
	}
	if( !quad.Initialise() )
	{
		DeInitGL();
		return FF_FAIL;
	}
	ScopedShaderBinding bind( shader.GetGLID() );
	for( int i = 0; kUniforms[ i ]; ++i )
		loc[ i ] = shader.FindUniform( kUniforms[ i ] );
	return CFFGLPlugin::InitGL( vp );
}

FFResult SoftServe::DeInitGL()
{
	shader.FreeGLResources();
	quad.Release();
	return FF_SUCCESS;
}

const std::vector< ss::Flavor >& SoftServe::TubFlavors() const
{
	static const std::vector< ss::Flavor > none;
	if( tubs.empty() )
		return none;
	return tubs[ std::min( size_t( tubIndex ), tubs.size() - 1 ) ].tub.flavors;
}

ss::Look SoftServe::CurrentLook() const
{
	if( make )
	{
		ss::Look look;
		for( int i = 0; i < 6; ++i )
		{
			double rgb[ 3 ];
			HsvToRgb( hsb[ i ][ 0 ], hsb[ i ][ 1 ], hsb[ i ][ 2 ], rgb );
			look.lab[ i ] = ss::HexToLab( ss::SrgbToHex( rgb ) );
		}
		look.soft  = makeSoft;
		look.grain = makeGrain;
		look.move  = makeMove;
		return look;
	}
	if( hasOverride )
		return ss::LookOf( override_ );
	return ss::LookAt( TubFlavors(), knob );
}

FFResult SoftServe::ProcessOpenGL( ProcessOpenGLStruct* )
{
	double now = Now();
	double dt  = lastNow < 0.0 ? 0.0 : now - lastNow;
	lastNow    = now;

	engine.melt      = melt;
	engine.sprinkles = sprinkles;
	engine.pulse     = pulse;
	if( follow )
		engine.FollowBeat( now, hostBpm, hostPhase );
	ss::Uniforms u = engine.Step( dt, now, CurrentLook() );

	ScopedShaderBinding bind( shader.GetGLID() );
	glUniform2f( loc[ 0 ], float( currentViewport.width ), float( currentViewport.height ) );
	glUniform1f( loc[ 1 ], u.T );
	glUniform3fv( loc[ 2 ], 6, u.lab );
	glUniform1f( loc[ 3 ], u.soft );
	glUniform1f( loc[ 4 ], u.grain );
	glUniform1f( loc[ 5 ], u.move );
	glUniform1f( loc[ 6 ], u.melt );
	glUniform1f( loc[ 7 ], u.pulse );
	glUniform3f( loc[ 8 ], u.swirl[ 0 ], u.swirl[ 1 ], u.swirl[ 2 ] );
	glUniform1f( loc[ 9 ], u.seed );
	quad.Draw();
	return FF_SUCCESS;
}

void SoftServe::SetBeatInfo( float bpm, float barPhase )
{
	CFFGLPlugin::SetBeatInfo( bpm, barPhase );
	hostBpm   = bpm;
	hostPhase = barPhase;
}

FFResult SoftServe::SetFloatParameter( unsigned int index, float value )
{
	switch( index )
	{
	case PT_FLAVOR:
		knob = value;
		// Turning the knob after a paste goes back to the tub.
		if( hasOverride && std::fabs( knob - knobAtPaste ) > 0.01f )
			hasOverride = false;
		return FF_SUCCESS;
	case PT_MELT: melt = value; return FF_SUCCESS;
	case PT_SPRINKLES: sprinkles = value; return FF_SUCCESS;
	case PT_PULSE: pulse = value; return FF_SUCCESS;
	case PT_SWIRL:
		if( value != 0.0f )
			engine.StartSwirl( Now(), hostBpm );
		return FF_SUCCESS;
	case PT_KEEP:
		if( value != 0.0f )
			Keep();
		return FF_SUCCESS;
	case PT_TUB:
		tubIndex = std::max( 0, std::min( int( std::lround( value ) ), int( tubs.size() ) - 1 ) );
		hasOverride = false;
		RaiseParamEvent( PT_FLAVOR, FF_EVENT_FLAG_VALUE );// the knob text changed; Resolume re-reads it only on a value event
		return FF_SUCCESS;
	case PT_FOLLOW: follow = value > 0.5f; return FF_SUCCESS;
	case PT_MAKE:
		if( ( value > 0.5f ) != make )
		{
			MakeYourOwn( value > 0.5f );
			RaiseParamEvent( PT_FLAVOR, FF_EVENT_FLAG_VALUE );// the knob text changed; Resolume re-reads it only on a value event
		}
		return FF_SUCCESS;
	default:
		if( index >= PT_COLOR_FIRST && index < PT_COUNT )
		{
			unsigned k = index - PT_COLOR_FIRST;
			hsb[ k / 4 ][ k % 4 ] = value;
			return FF_SUCCESS;
		}
		return FF_FAIL;
	}
}

float SoftServe::GetFloatParameter( unsigned int index )
{
	switch( index )
	{
	case PT_FLAVOR: return knob;
	case PT_MELT: return melt;
	case PT_SPRINKLES: return sprinkles;
	case PT_PULSE: return pulse;
	case PT_TUB: return float( tubIndex );
	case PT_FOLLOW: return follow ? 1.0f : 0.0f;
	case PT_MAKE: return make ? 1.0f : 0.0f;
	case PT_SWIRL:
	case PT_KEEP: return 0.0f;
	default:
		if( index >= PT_COLOR_FIRST && index < PT_COUNT )
		{
			unsigned k = index - PT_COLOR_FIRST;
			return hsb[ k / 4 ][ k % 4 ];
		}
		return 0.0f;
	}
}

FFResult SoftServe::SetTextParameter( unsigned int index, const char* value )
{
	if( index != PT_PASTE )
		return FF_FAIL;
	Paste( value ? std::string( value ) : std::string() );
	return FF_SUCCESS;
}

char* SoftServe::GetTextParameter( unsigned int index )
{
	if( index != PT_PASTE )
		return nullptr;
	size_t n = std::min( pasteText.size(), sizeof( textOut ) - 1 );
	std::memcpy( textOut, pasteText.data(), n );
	textOut[ n ] = 0;
	return textOut;
}

char* SoftServe::GetParameterDisplay( unsigned int index )
{
	if( index != PT_FLAVOR )
		return CFFGLPlugin::GetParameterDisplay( index );
	// The knob shows the flavor it is on, or the nearer of the two it is between.
	std::string text;
	const std::vector< ss::Flavor >& fl = TubFlavors();
	if( make )
		text = "Your own";
	else if( hasOverride )
		text = override_.name;
	else if( !fl.empty() )
	{
		double x = std::min( 1.0, std::max( 0.0, double( knob ) ) ) * double( fl.size() - 1 );
		size_t i = std::min( fl.size() - 1, size_t( std::floor( x ) ) );
		double f = x - double( i );
		// The nearer one: "A / B" did not fit in Resolume's slider (Arena 7.29).
		text = ( f < 0.5 || i + 1 >= fl.size() ) ? fl[ i ].name : fl[ i + 1 ].name;
	}
	std::strncpy( display, text.c_str(), sizeof( display ) - 1 );
	display[ sizeof( display ) - 1 ] = 0;
	return display;
}

void SoftServe::Paste( const std::string& text )
{
	pasteText = text;
	if( text.find_first_not_of( " \t\r\n" ) == std::string::npos )
	{
		hasOverride = false;
		RaiseParamEvent( PT_FLAVOR, FF_EVENT_FLAG_VALUE );// the knob text changed; Resolume re-reads it only on a value event
		return;
	}
	ss::ParseResult r = ss::Parse( text );
	if( !r.ok )
	{
		Log( "that flavor code did not load - " + r.error );// nothing changes on screen
		return;
	}
	override_   = r.flavor;
	hasOverride = true;
	knobAtPaste = knob;
	Log( "loaded " + r.flavor.name );
	RaiseParamEvent( PT_FLAVOR, FF_EVENT_FLAG_VALUE );// the knob text changed; Resolume re-reads it only on a value event
}

void SoftServe::Keep()
{
	ss::Flavor f;
	ss::Look look = CurrentLook();
	const std::vector< ss::Flavor >& fl = TubFlavors();
	bool exact    = false;
	if( !make && hasOverride )
		f = override_, exact = true;
	else if( !make && !fl.empty() )
	{
		double x = std::min( 1.0, std::max( 0.0, double( knob ) ) ) * double( fl.size() - 1 );
		double r = std::floor( x + 0.5 );
		if( std::fabs( x - r ) < 0.02 )
			f = fl[ size_t( r ) ], exact = true;
	}
	if( !exact )
	{
		f.colors.clear();
		for( int i = 0; i < 6; ++i )
			f.colors.push_back( ss::LabToHex( look.lab[ i ] ) );
		f.soft  = int( std::lround( look.soft * 100.0 ) );
		f.grain = int( std::lround( look.grain * 100.0 ) );
		f.move  = int( std::lround( look.move * 100.0 ) );
	}
	f.name = ss::NextKeptName();
	std::string error;
	std::string file = ss::KeepFlavor( f, error );
	if( file.empty() )
	{
		Log( "Keep this one could not save - " + error + ". The code is: " + ss::Write( f ) );
		return;
	}
	Log( "kept " + f.name + " in " + file );
	ReloadTubs( true );
}

void SoftServe::ReloadTubs( bool raiseEvent )
{
	std::string current = tubs.empty() ? std::string() : tubs[ size_t( tubIndex ) ].tub.name;
	std::vector< std::string > log;
	std::vector< ss::TubEntry > fresh = ss::LoadTubs( log );
	if( fresh.empty() )
		return;
	tubs     = fresh;
	tubIndex = 0;
	for( size_t i = 0; i < tubs.size(); ++i )
		if( tubs[ i ].tub.name == current )
			tubIndex = int( i );
	std::vector< std::string > names;
	std::vector< float > values;
	for( size_t i = 0; i < tubs.size(); ++i )
		names.push_back( tubs[ i ].tub.name ), values.push_back( float( i ) );
	SetParamElements( PT_TUB, names, values, raiseEvent );
	if( raiseEvent )
		RaiseParamEvent( PT_TUB, FF_EVENT_FLAG_VALUE );
}

void SoftServe::MakeYourOwn( bool on )
{
	if( on )
	{
		// Start the pickers from what is on screen, and ask the host to show them.
		ss::Look look = CurrentLook();
		for( int i = 0; i < 6; ++i )
		{
			double rgb[ 3 ];
			ss::LabToSrgb( look.lab[ i ], rgb );
			RgbToHsv( rgb, hsb[ i ][ 0 ], hsb[ i ][ 1 ], hsb[ i ][ 2 ] );
			// Resolume moves the picker only when every part gets an event, not hue alone (probe row 6).
			for( int part = 0; part < 4; ++part )
				RaiseParamEvent( HueID( i ) + part, FF_EVENT_FLAG_VALUE );
		}
		makeSoft  = look.soft;
		makeGrain = look.grain;
		makeMove  = look.move;
	}
	make = on;
	for( int i = 0; i < 6; ++i )
		SetParamVisibility( HueID( i ), on, true );
}
