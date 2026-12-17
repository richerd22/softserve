// Soft Serve Probe - a throwaway plugin that asks Resolume the questions the
// real plugin depends on. Each row in probe/PROBE.md is one knob here.
// Nothing in it goes in the release.
//
// Build A is the normal build. Build B (-DPROBE_B) adds one parameter at the
// end, to check that a composition saved with A still loads with B.
#include "../plugin/src/ffgl_sdk.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>
#if defined( _WIN32 )
#include <windows.h>
#else
#include <dlfcn.h>
#endif

using namespace ffglex;

enum
{
	P_LIST,          // option list that grows
	P_GROW,          // event: add an item to the list
	P_RENAME_ME,     // a slider whose shown name changes
	P_RENAME,        // event: rename it
	P_DISPLAY,       // a slider that shows its own text
	P_PASTE,         // text: paste anything
	P_WRITE,         // event: write a file next to the plugin
	P_MOVE,          // event: move the pickers from code
	P_HIDE,          // event: hide or show P_HIDEABLE
	P_HIDEABLE,      // a slider that comes and goes
	P_BEAT,          // a slider whose text is the host's BPM and bar phase
	P_A_HUE,         // picker with alpha
	P_A_SAT,
	P_A_BRI,
	P_A_ALPHA,
	P_B_HUE,         // picker without alpha
	P_B_SAT,
	P_B_BRI,
#if defined( PROBE_B )
	P_ADDED,         // build B only
	P_PUSH,          // B only, row 6b: event: move things from code, raising a value event on every part
	P_PUSHED,        // B only, row 6b: a plain slider the code moves
#endif
	P_COUNT
};

static const char kVertex[] = R"(#version 410 core
layout( location = 0 ) in vec4 vPosition;
layout( location = 1 ) in vec2 vUV;
out vec2 uv;
void main() { gl_Position = vPosition; uv = vUV; }
)";

// Left half: picker A. Right half: picker B. Bottom strip: bar phase.
static const char kFragment[] = R"(#version 410 core
in vec2 uv;
out vec4 fragColor;
uniform vec4 uA;
uniform vec3 uB;
uniform float uPhase;
void main()
{
	vec3 c = uv.x < 0.5 ? uA.rgb * uA.a : uB;
	if( uv.y < 0.06 ) c = uv.x < uPhase ? vec3( 1.0 ) : vec3( 0.1 );
	fragColor = vec4( c, 1.0 );
}
)";

static void HsvToRgb( float h, float s, float v, float out[ 3 ] )
{
	float r = std::fabs( h * 6.0f - 3.0f ) - 1.0f;
	float g = 2.0f - std::fabs( h * 6.0f - 2.0f );
	float b = 2.0f - std::fabs( h * 6.0f - 4.0f );
	float rgb[ 3 ] = { r, g, b };
	for( int i = 0; i < 3; ++i )
	{
		float x  = std::min( 1.0f, std::max( 0.0f, rgb[ i ] ) );
		out[ i ] = v * ( 1.0f - s + s * x );
	}
}

static std::string PluginFolder()
{
#if defined( _WIN32 )
	HMODULE m = nullptr;
	GetModuleHandleExW( GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCWSTR)&PluginFolder, &m );
	char buf[ MAX_PATH ] = {};
	GetModuleFileNameA( m, buf, MAX_PATH );
	std::string p = buf;
	return p.substr( 0, p.find_last_of( "\\/" ) );
#else
	Dl_info info;
	if( !dladdr( (void*)&PluginFolder, &info ) || !info.dli_fname )
		return ".";
	std::string p = info.dli_fname;
	p             = p.substr( 0, p.find_last_of( '/' ) );
	// Inside a bundle: .../Probe.bundle/Contents/MacOS - go up to the folder that holds the bundle.
	size_t b = p.rfind( ".bundle/Contents/MacOS" );
	if( b != std::string::npos )
		p = p.substr( 0, p.find_last_of( '/', b ) );
	return p;
#endif
}

class Probe : public CFFGLPlugin
{
public:
	Probe()
	{
		SetMinInputs( 0 );
		SetMaxInputs( 0 );

		SetOptionParamInfo( P_LIST, "Growing list", 2, 0.0f );
		SetParamElementInfo( P_LIST, 0, "First", 0.0f );
		SetParamElementInfo( P_LIST, 1, "Second", 1.0f );
		SetParamInfo( P_GROW, "Grow the list", FF_TYPE_EVENT, false );
		SetParamInfo( P_RENAME_ME, "Rename me", FF_TYPE_STANDARD, 0.5f );
		SetParamInfo( P_RENAME, "Rename it", FF_TYPE_EVENT, false );
		SetParamInfo( P_DISPLAY, "Own text", FF_TYPE_STANDARD, 0.25f );
		SetParamInfo( P_PASTE, "Paste here", FF_TYPE_TEXT, "" );
		SetParamInfo( P_WRITE, "Write a file", FF_TYPE_EVENT, false );
		SetParamInfo( P_MOVE, "Move pickers", FF_TYPE_EVENT, false );
		SetParamInfo( P_HIDE, "Hide or show", FF_TYPE_EVENT, false );
		SetParamInfo( P_HIDEABLE, "Now you see me", FF_TYPE_STANDARD, 0.5f );
		SetParamInfo( P_BEAT, "Beat readout", FF_TYPE_STANDARD, 0.0f );
		SetParamInfo( P_A_HUE, "With alpha", FF_TYPE_HUE, 0.0f );
		SetParamInfo( P_A_SAT, "With alpha Sat", FF_TYPE_SATURATION, 1.0f );
		SetParamInfo( P_A_BRI, "With alpha Bri", FF_TYPE_BRIGHTNESS, 1.0f );
		SetParamInfo( P_A_ALPHA, "With alpha Alpha", FF_TYPE_ALPHA, 1.0f );
		SetParamInfo( P_B_HUE, "No alpha", FF_TYPE_HUE, 0.6f );
		SetParamInfo( P_B_SAT, "No alpha Sat", FF_TYPE_SATURATION, 1.0f );
		SetParamInfo( P_B_BRI, "No alpha Bri", FF_TYPE_BRIGHTNESS, 1.0f );
#if defined( PROBE_B )
		SetParamInfo( P_ADDED, "Added in B", FF_TYPE_STANDARD, 0.75f );
		SetParamInfo( P_PUSH, "Push values", FF_TYPE_EVENT, false );
		SetParamInfo( P_PUSHED, "Pushed slider", FF_TYPE_STANDARD, 0.1f );
#endif
		values[ P_RENAME_ME ] = 0.5f;
		values[ P_DISPLAY ]   = 0.25f;
		values[ P_HIDEABLE ]  = 0.5f;
		values[ P_A_SAT ] = values[ P_A_BRI ] = values[ P_A_ALPHA ] = 1.0f;
		values[ P_B_HUE ]                                           = 0.6f;
		values[ P_B_SAT ] = values[ P_B_BRI ] = 1.0f;
#if defined( PROBE_B )
		values[ P_ADDED ]  = 0.75f;
		values[ P_PUSHED ] = 0.1f;
#endif
	}

	FFResult InitGL( const FFGLViewportStruct* vp ) override
	{
		Log( std::string( "GL_VERSION " ) + (const char*)glGetString( GL_VERSION ) );
		Log( std::string( "GL_RENDERER " ) + (const char*)glGetString( GL_RENDERER ) );
		Log( std::string( "GLSL " ) + (const char*)glGetString( GL_SHADING_LANGUAGE_VERSION ) );
		Log( "plugin folder " + PluginFolder() );
		if( !shader.Compile( kVertex, kFragment ) || !quad.Initialise() )
		{
			Log( "shader did not compile" );
			DeInitGL();
			return FF_FAIL;
		}
		return CFFGLPlugin::InitGL( vp );
	}

	FFResult DeInitGL() override
	{
		shader.FreeGLResources();
		quad.Release();
		return FF_SUCCESS;
	}

	FFResult ProcessOpenGL( ProcessOpenGLStruct* ) override
	{
		if( !saidHost )// host info can arrive after InitGL, so say it on the first frame
		{
			saidHost = true;
			char s[ 160 ];
			std::snprintf( s, sizeof s, "host \"%s\" version \"%s\" viewport %u x %u", hostInfos.name.c_str(), hostInfos.version.c_str(), currentViewport.width, currentViewport.height );
			Log( s );
		}
		float a[ 3 ], b[ 3 ];
		HsvToRgb( values[ P_A_HUE ], values[ P_A_SAT ], values[ P_A_BRI ], a );
		HsvToRgb( values[ P_B_HUE ], values[ P_B_SAT ], values[ P_B_BRI ], b );
		ScopedShaderBinding bind( shader.GetGLID() );
		glUniform4f( shader.FindUniform( "uA" ), a[ 0 ], a[ 1 ], a[ 2 ], values[ P_A_ALPHA ] );
		glUniform3f( shader.FindUniform( "uB" ), b[ 0 ], b[ 1 ], b[ 2 ] );
		glUniform1f( shader.FindUniform( "uPhase" ), barPhase );
		quad.Draw();
		return FF_SUCCESS;
	}

	void SetBeatInfo( float newBpm, float newPhase ) override
	{
		// Log the first few, and every time the bar wraps, so the log shows what phase means.
		if( beatLogs < 8 || newPhase < barPhase - 0.5f )
		{
			char s[ 96 ];
			std::snprintf( s, sizeof s, "beat bpm %.2f phase %.3f (was %.3f)", newBpm, newPhase, barPhase );
			if( beatLogs < 200 )
				Log( s );
			++beatLogs;
		}
		CFFGLPlugin::SetBeatInfo( newBpm, newPhase );
	}

	FFResult SetFloatParameter( unsigned int i, float v ) override
	{
		if( i >= P_COUNT )
			return FF_FAIL;
		bool press = v > 0.5f && values[ i ] <= 0.5f;
		values[ i ] = v;
		char s[ 64 ];
		std::snprintf( s, sizeof s, "set %u = %.4f", i, v );
		Log( s );
		if( !press )
			return FF_SUCCESS;
		switch( i )
		{
		case P_GROW:
		{
			listSize++;
			std::vector< std::string > names;
			std::vector< float > vals;
			for( int k = 0; k < listSize; ++k )
			{
				names.push_back( k == 0 ? "First" : k == 1 ? "Second" : "Added " + std::to_string( k - 1 ) );
				vals.push_back( float( k ) );
			}
			SetParamElements( P_LIST, names, vals, true );
			Log( "list now has " + std::to_string( listSize ) + " items" );
			break;
		}
		case P_RENAME:
			renamed = !renamed;
			SetParamDisplayName( P_RENAME_ME, renamed ? "Renamed!" : "Rename me", true );
			break;
		case P_WRITE:
		{
			std::string path = PluginFolder() + "/Probe wrote this.txt";
			std::ofstream f( path, std::ios::app );
			f << "softserve1 / Probe / 112233 445566 778899 AABBCC\n";
			Log( std::string( f.good() ? "wrote " : "could not write " ) + path );
			break;
		}
		case P_MOVE:
			values[ P_A_HUE ] = std::fmod( values[ P_A_HUE ] + 0.25f, 1.0f );
			values[ P_B_HUE ] = std::fmod( values[ P_B_HUE ] + 0.25f, 1.0f );
			values[ P_A_ALPHA ] = values[ P_A_ALPHA ] > 0.75f ? 0.5f : 1.0f;
			RaiseParamEvent( P_A_HUE, FF_EVENT_FLAG_VALUE );
			RaiseParamEvent( P_B_HUE, FF_EVENT_FLAG_VALUE );
			Log( "moved both pickers a quarter turn" );
			break;
		case P_HIDE:
			hidden = !hidden;
			SetParamVisibility( P_HIDEABLE, !hidden, true );
			break;
#if defined( PROBE_B )
		case P_PUSH:
		{
			// Row 6b: does the panel follow a value the code sets, for a plain slider, for a picker
			// when every part (hue, sat, bri, alpha) gets an event, and for the list's selection?
			values[ P_PUSHED ] = std::fmod( values[ P_PUSHED ] + 0.3f, 1.0f );
			values[ P_A_HUE ]  = std::fmod( values[ P_A_HUE ] + 0.25f, 1.0f );
			values[ P_B_HUE ]  = std::fmod( values[ P_B_HUE ] + 0.25f, 1.0f );
			values[ P_A_SAT ]  = values[ P_B_SAT ] = values[ P_A_SAT ] > 0.75f ? 0.5f : 1.0f;
			values[ P_A_BRI ]  = values[ P_B_BRI ] = values[ P_A_BRI ] > 0.75f ? 0.6f : 1.0f;
			values[ P_A_ALPHA ] = values[ P_A_ALPHA ] > 0.75f ? 0.5f : 1.0f;
			values[ P_LIST ]   = float( listSize - 1 );
			for( unsigned int k : { (unsigned)P_PUSHED, (unsigned)P_A_HUE, (unsigned)P_A_SAT, (unsigned)P_A_BRI, (unsigned)P_A_ALPHA,
			                        (unsigned)P_B_HUE, (unsigned)P_B_SAT, (unsigned)P_B_BRI, (unsigned)P_LIST } )
				RaiseParamEvent( k, FF_EVENT_FLAG_VALUE );
			char t[ 160 ];
			std::snprintf( t, sizeof t, "pushed: slider %.2f, hues %.2f %.2f, sat %.2f, bri %.2f, alpha %.2f, list item %d",
			               values[ P_PUSHED ], values[ P_A_HUE ], values[ P_B_HUE ], values[ P_A_SAT ], values[ P_A_BRI ], values[ P_A_ALPHA ], listSize - 1 );
			Log( t );
			break;
		}
#endif
		}
		return FF_SUCCESS;
	}

	float GetFloatParameter( unsigned int i ) override
	{
		return i < P_COUNT ? values[ i ] : 0.0f;
	}

	FFResult SetTextParameter( unsigned int i, const char* v ) override
	{
		if( i != P_PASTE )
			return FF_FAIL;
		paste = v ? v : "";
		Log( "pasted " + std::to_string( paste.size() ) + " bytes: " + paste.substr( 0, 120 ) );
		return FF_SUCCESS;
	}

	char* GetTextParameter( unsigned int i ) override
	{
		return i == P_PASTE ? (char*)paste.c_str() : nullptr;
	}

	char* GetParameterDisplay( unsigned int i ) override
	{
		if( i == P_DISPLAY )
			std::snprintf( display, sizeof display, "own %.0f%%", values[ i ] * 100.0f );
		else if( i == P_BEAT )
			std::snprintf( display, sizeof display, "%.1f bpm %.2f", bpm, barPhase );
		else
			return CFFGLPlugin::GetParameterDisplay( i );
		return display;
	}

private:
	void Log( const std::string& s )
	{
		std::string line = "SS Probe: " + s;
		FFGLLog::LogToHost( line.c_str() );
	}

	float values[ P_COUNT ] = {};
	int listSize            = 2;
	bool renamed = false, hidden = false;
	int beatLogs = 0;
	bool saidHost = false;
	std::string paste;
	char display[ 64 ] = {};
	FFGLShader shader;
	FFGLScreenQuad quad;
};

static CFFGLPluginInfo PluginInfo(
	PluginFactory< Probe >,
	"SFPR",
#if defined( PROBE_B )
	"SS Probe",
	2, 1, 1, 1,
#else
	"SS Probe",
	2, 1, 1, 0,
#endif
	FF_SOURCE,
	"Throwaway probe for Soft Serve. Not for release.",
	"Third Polar Arch" );
