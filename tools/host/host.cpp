// A small FFGL host for checking Soft Serve without Resolume.
// Linux only: OpenGL 4.1 core through EGL with no window (Mesa works).
// It loads the plugin the way a host does - plugMain and nothing else - and
// renders frames to PNG files.
//
//   host <plugin.so> info
//   host <plugin.so> run <W> <H> <script>
//
// A script is a list of steps separated by ';':
//   set N=V        float parameter N to V
//   text N=TEXT    text parameter N (no ';' in TEXT)
//   event N        press an event parameter (1 then 0)
//   beat BPM PHASE set the host's beat
//   frames K       render K frames
//   png FILE       write the last frame
//   display N      print what the host would show next to parameter N
//   elements N     print an option parameter's elements
//   events         print and clear the plugin's pending parameter events
//   soak K         render K frames with a fast beat, printing memory every K/10
//   value N        print parameter N's value
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GL/glew.h>
#include <dlfcn.h>
#include <png.h>
#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "../../plugin/ffgl/ffgl/FFGL.h"

static FF_Main_FuncPtr plug;
static FFInstanceID inst;

static void LogCallback( char* s ) { std::printf( "[plugin log] %s\n", s ); }

static FFMixed Call( FFUInt32 code, FFMixed in, FFInstanceID id = nullptr )
{
	return plug( code, in, id );
}
static FFMixed U( FFUInt32 v ) { FFMixed m; m.PointerValue = nullptr; m.UIntValue = v; return m; }
static FFMixed P( void* p ) { FFMixed m; m.PointerValue = p; return m; }

static long RssKb()
{
	std::ifstream f( "/proc/self/status" );
	std::string line;
	while( std::getline( f, line ) )
		if( line.compare( 0, 6, "VmRSS:" ) == 0 )
			return std::atol( line.c_str() + 6 );
	return -1;
}

static bool WritePng( const char* file, int w, int h )
{
	std::vector< unsigned char > px( size_t( w ) * h * 4 );
	glReadPixels( 0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, px.data() );
	FILE* fp = std::fopen( file, "wb" );
	if( !fp )
		return false;
	png_structp png = png_create_write_struct( PNG_LIBPNG_VER_STRING, nullptr, nullptr, nullptr );
	png_infop info  = png_create_info_struct( png );
	png_init_io( png, fp );
	png_set_IHDR( png, info, w, h, 8, PNG_COLOR_TYPE_RGBA, PNG_INTERLACE_NONE, PNG_COMPRESSION_TYPE_DEFAULT, PNG_FILTER_TYPE_DEFAULT );
	png_write_info( png, info );
	for( int y = h - 1; y >= 0; --y )// GL rows are bottom up
		png_write_row( png, px.data() + size_t( y ) * w * 4 );
	png_write_end( png, nullptr );
	png_destroy_write_struct( &png, &info );
	std::fclose( fp );
	return true;
}

int main( int argc, char** argv )
{
	if( argc < 3 )
	{
		std::fprintf( stderr, "usage: host <plugin.so> info | run W H script\n" );
		return 2;
	}
	// ---- GL 4.1 core, no window ----
	auto getDisplay = (PFNEGLGETPLATFORMDISPLAYEXTPROC)eglGetProcAddress( "eglGetPlatformDisplayEXT" );
	EGLDisplay dpy  = getDisplay ? getDisplay( EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, nullptr ) : eglGetDisplay( EGL_DEFAULT_DISPLAY );
	if( !eglInitialize( dpy, nullptr, nullptr ) )
	{
		std::fprintf( stderr, "eglInitialize failed\n" );
		return 1;
	}
	EGLint cfgAttr[] = { EGL_RENDERABLE_TYPE, EGL_OPENGL_BIT, EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_NONE };
	EGLConfig cfg;
	EGLint n = 0;
	eglChooseConfig( dpy, cfgAttr, &cfg, 1, &n );
	eglBindAPI( EGL_OPENGL_API );
	EGLint ctxAttr[] = { EGL_CONTEXT_MAJOR_VERSION, 4, EGL_CONTEXT_MINOR_VERSION, 1, EGL_CONTEXT_OPENGL_PROFILE_MASK, EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT, EGL_NONE };
	EGLContext ctx   = eglCreateContext( dpy, n ? cfg : nullptr, EGL_NO_CONTEXT, ctxAttr );
	if( ctx == EGL_NO_CONTEXT || !eglMakeCurrent( dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, ctx ) )
	{
		std::fprintf( stderr, "no GL 4.1 core context\n" );
		return 1;
	}
	glewExperimental = GL_TRUE;
	glewInit();
	glGetError();
	std::printf( "GL %s | GLSL %s | %s\n", glGetString( GL_VERSION ), glGetString( GL_SHADING_LANGUAGE_VERSION ), glGetString( GL_RENDERER ) );

	// ---- load the plugin ----
	void* lib = dlopen( argv[ 1 ], RTLD_NOW | RTLD_LOCAL );
	if( !lib )
	{
		std::fprintf( stderr, "dlopen: %s\n", dlerror() );
		return 1;
	}
	plug = (FF_Main_FuncPtr)dlsym( lib, "plugMain" );
	if( auto setLog = (FF_SetLogCallback_FuncPtr)dlsym( lib, "SetLogCallback" ) )
		setLog( LogCallback );
	if( !plug )
	{
		std::fprintf( stderr, "no plugMain\n" );
		return 1;
	}
	PluginInfoStruct* info = (PluginInfoStruct*)Call( FF_GET_INFO, U( 0 ) ).PointerValue;
	std::printf( "plugin %.4s \"%.16s\" API %u.%u type %u\n", info->PluginUniqueID, info->PluginName, info->APIMajorVersion, info->APIMinorVersion, info->PluginType );
	if( Call( FF_INITIALISE_V2, U( 0 ) ).UIntValue != FF_SUCCESS )
	{
		std::fprintf( stderr, "initialise failed\n" );
		return 1;
	}
	FFUInt32 numParams = Call( FF_GET_NUM_PARAMETERS, U( 0 ) ).UIntValue;

	if( std::string( argv[ 2 ] ) == "info" )
	{
		for( FFUInt32 i = 0; i < numParams; ++i )
		{
			char* name     = (char*)Call( FF_GET_PARAMETER_NAME, U( i ) ).PointerValue;
			FFUInt32 type  = Call( FF_GET_PARAMETER_TYPE, U( i ) ).UIntValue;
			FFMixed def    = Call( FF_GET_PARAMETER_DEFAULT, U( i ) );
			FFUInt32 vis   = Call( FF_GET_PRAMETER_VISIBILITY, U( i ) ).UIntValue;
			std::printf( "%2u  %-16.16s type %-3u visible %u", i, name, type, vis );
			if( type == FF_TYPE_TEXT )
				std::printf( "  default \"%s\"", def.PointerValue ? (char*)def.PointerValue : "" );
			else if( type != FF_TYPE_EVENT )
			{
				float f;
				std::memcpy( &f, &def.UIntValue, 4 );
				std::printf( "  default %g", f );
			}
			if( type == FF_TYPE_OPTION )
			{
				FFUInt32 ne = Call( FF_GET_NUM_PARAMETER_ELEMENTS, U( i ) ).UIntValue;
				std::printf( "  elements:" );
				for( FFUInt32 e = 0; e < ne; ++e )
				{
					GetParameterElementNameStruct q = { i, e };
					std::printf( " [%s]", (char*)Call( FF_GET_PARAMETER_ELEMENT_NAME, P( &q ) ).PointerValue );
				}
			}
			std::printf( "\n" );
		}
		return 0;
	}

	int W = std::atoi( argv[ 3 ] ), H = std::atoi( argv[ 4 ] );
	std::string script = argc > 5 ? argv[ 5 ] : "frames 1";

	GLuint fbo, tex;
	glGenTextures( 1, &tex );
	glBindTexture( GL_TEXTURE_2D, tex );
	glTexImage2D( GL_TEXTURE_2D, 0, GL_RGBA8, W, H, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr );
	glBindTexture( GL_TEXTURE_2D, 0 );
	glGenFramebuffers( 1, &fbo );
	glBindFramebuffer( GL_FRAMEBUFFER, fbo );
	glFramebufferTexture2D( GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0 );
	glViewport( 0, 0, W, H );

	FFGLViewportStruct vp = { 0, 0, GLuint( W ), GLuint( H ) };
	inst                  = Call( FF_INSTANTIATE_GL, P( &vp ) ).PointerValue;
	if( !inst || inst == (void*)(intptr_t)FF_FAIL )
	{
		std::fprintf( stderr, "instantiate failed (shader did not compile?)\n" );
		return 1;
	}
	SetHostinfoStruct hi = { "Soft Serve test host", "1" };
	Call( FF_SET_HOSTINFO, P( &hi ), inst );

	auto setF = [&]( FFUInt32 i, float v ) {
		SetParameterStruct s;
		s.ParameterNumber = i;
		std::memcpy( &s.NewParameterValue.UIntValue, &v, 4 );
		Call( FF_SET_PARAMETER, P( &s ), inst );
	};
	SetBeatinfoStruct beat = { 0.0f, 0.0f };
	auto frame = [&]() {
		Call( FF_SET_BEATINFO, P( &beat ), inst );
		ProcessOpenGLStruct p = { 0, nullptr, fbo };
		glBindFramebuffer( GL_FRAMEBUFFER, fbo );
		glViewport( 0, 0, W, H );
		Call( FF_PROCESS_OPENGL, P( &p ), inst );
		glFinish();// a real host presents the frame; without this Mesa only queues work
		GLenum e = glGetError();
		if( e )
			std::printf( "GL error 0x%x after a frame\n", e );
	};

	std::stringstream steps( script );
	std::string step;
	while( std::getline( steps, step, ';' ) )
	{
		std::stringstream s( step );
		std::string cmd;
		s >> cmd;
		if( cmd == "set" )
		{
			std::string kv;
			s >> kv;
			setF( std::atoi( kv.c_str() ), std::atof( kv.substr( kv.find( '=' ) + 1 ).c_str() ) );
		}
		else if( cmd == "text" )
		{
			size_t eq       = step.find( '=' );
			std::string rest = step.substr( step.find( "text" ) + 4 );
			FFUInt32 idx    = std::atoi( rest.c_str() );
			std::string val = step.substr( eq + 1 );
			SetParameterStruct ps;
			ps.ParameterNumber                = idx;
			ps.NewParameterValue.PointerValue = (void*)val.c_str();
			Call( FF_SET_PARAMETER, P( &ps ), inst );
		}
		else if( cmd == "event" )
		{
			int i;
			s >> i;
			setF( i, 1.0f );
			setF( i, 0.0f );
		}
		else if( cmd == "beat" )
			s >> beat.bpm >> beat.barPhase;
		else if( cmd == "frames" )
		{
			int k;
			s >> k;
			for( int i = 0; i < k; ++i )
				frame();
		}
		else if( cmd == "png" )
		{
			std::string f;
			s >> f;
			std::printf( "%s %s\n", WritePng( f.c_str(), W, H ) ? "wrote" : "could not write", f.c_str() );
		}
		else if( cmd == "display" )
		{
			FFUInt32 i;
			s >> i;
			std::printf( "display %u: %s\n", i, (char*)Call( FF_GET_PARAMETER_DISPLAY, U( i ), inst ).PointerValue );
		}
		else if( cmd == "value" )
		{
			FFUInt32 i;
			s >> i;
			FFMixed v = Call( FF_GET_PARAMETER, U( i ), inst );
			FFUInt32 type = Call( FF_GET_PARAMETER_TYPE, U( i ) ).UIntValue;
			if( type == FF_TYPE_TEXT )
				std::printf( "value %u: \"%s\"\n", i, v.PointerValue ? (char*)v.PointerValue : "" );
			else
			{
				float f;
				std::memcpy( &f, &v.UIntValue, 4 );
				std::printf( "value %u: %g\n", i, f );
			}
		}
		else if( cmd == "elements" )
		{
			FFUInt32 i;
			s >> i;
			FFUInt32 ne = Call( FF_GET_NUM_PARAMETER_ELEMENTS, U( i ), inst ).UIntValue;
			std::printf( "elements %u:", i );
			for( FFUInt32 e = 0; e < ne; ++e )
			{
				GetParameterElementNameStruct q = { i, e };
				std::printf( " [%s]", (char*)Call( FF_GET_PARAMETER_ELEMENT_NAME, P( &q ), inst ).PointerValue );
			}
			std::printf( "\n" );
		}
		else if( cmd == "events" )
		{
			ParamEventStruct ev[ 64 ];
			GetParamEventsStruct q = { 64, ev };
			Call( FF_GET_PARAMETER_EVENTS, P( &q ), inst );
			std::printf( "events:" );
			for( FFUInt32 e = 0; e < q.numEvents; ++e )
				std::printf( " %u:0x%llx", ev[ e ].ParameterNumber, (unsigned long long)ev[ e ].eventFlags );
			std::printf( "\n" );
		}
		else if( cmd == "soak" )
		{
			int k;
			s >> k;
			beat.bpm = 128.0f;
			for( int i = 0; i < k; ++i )
			{
				beat.barPhase = std::fmod( i * 0.05f, 1.0f );// a bar every 20 frames
				frame();
				if( i % ( k / 10 ) == 0 || i == k - 1 )
					std::printf( "soak frame %d rss %ld KB\n", i, RssKb() );
			}
		}
		else if( !cmd.empty() )
			std::printf( "unknown step: %s\n", cmd.c_str() );
	}
	Call( FF_DEINSTANTIATE_GL, U( 0 ), inst );
	Call( FF_DEINITIALISE, U( 0 ) );
	std::printf( "done\n" );
	return 0;
}
