#pragma once
#include "ffgl_sdk.h"
#include <chrono>
#include <string>
#include <vector>
#include "engine.h"
#include "flavor.h"
#include "store.h"

// Parameter order is part of the contract (frozen at release). Only ever add at the end.
enum ParamID : FFUInt32
{
	PT_FLAVOR = 0,
	PT_MELT,
	PT_SWIRL,
	PT_SPRINKLES,
	PT_PULSE,
	PT_TUB,
	PT_FOLLOW,
	PT_PASTE,
	PT_KEEP,
	PT_MAKE,
	PT_COLOR_FIRST,// then 6 colors x (hue, saturation, brightness, alpha)
	PT_COUNT = PT_COLOR_FIRST + 6 * 4
};

class SoftServe : public CFFGLPlugin
{
public:
	SoftServe();

	FFResult InitGL( const FFGLViewportStruct* vp ) override;
	FFResult ProcessOpenGL( ProcessOpenGLStruct* pGL ) override;
	FFResult DeInitGL() override;

	FFResult SetFloatParameter( unsigned int index, float value ) override;
	float GetFloatParameter( unsigned int index ) override;
	FFResult SetTextParameter( unsigned int index, const char* value ) override;
	char* GetTextParameter( unsigned int index ) override;
	char* GetParameterDisplay( unsigned int index ) override;
	void SetBeatInfo( float bpm, float barPhase ) override;

private:
	static FFUInt32 HueID( int color ) { return PT_COLOR_FIRST + color * 4; }
	double Now() const;
	ss::Look CurrentLook() const;
	const std::vector< ss::Flavor >& TubFlavors() const;
	void Paste( const std::string& text );
	void Keep();
	void MakeYourOwn( bool on );
	void ReloadTubs( bool raiseEvent );
	void Log( const std::string& s ) const;

	ss::Engine engine;
	std::vector< ss::TubEntry > tubs;
	int tubIndex = 0;
	float knob   = 0.0f;
	float melt = 0.25f, sprinkles = 0.5f, pulse = 0.0f;
	bool follow  = false;
	bool make    = false;

	std::string pasteText;
	bool hasOverride = false;
	ss::Flavor override_;
	float knobAtPaste = 0.0f;

	float hsb[ 6 ][ 4 ];// hue, saturation, brightness, alpha (alpha is not used)
	double makeSoft = 0.6, makeGrain = 0.15, makeMove = 0.35;

	float hostBpm = 0.0f, hostPhase = 0.0f;
	std::chrono::steady_clock::time_point start;
	double lastNow = -1.0;

	char display[ 128 ];
	char textOut[ 512 ];

	ffglex::FFGLShader shader;
	ffglex::FFGLScreenQuad quad;
	GLint loc[ 11 ];
};
