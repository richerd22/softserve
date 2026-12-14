// Soft Serve - the motion engine. C++ side of site/js/engine.js; same rules:
//   - Melt sets speed. Time is integrated, so turning Melt never jumps the picture.
//   - Time wraps at kPeriod; the shader's motion is periodic over it, so no jump.
//   - Swirl twists from a random point and settles in one bar (1.5 s with no BPM).
//   - Follow the beat swirls when a new bar starts.
#pragma once
#include "flavour.h"
#include <cstdint>

namespace ss
{
static const double kPeriod = 4096.0;

struct Uniforms
{
	float T;
	float lab[ 18 ];
	float soft, grain, move, melt, pulse;
	float swirl[ 3 ];
	float seed;
};

double MeltRate( double melt );
double SwirlEnvelope( double x );

class Engine
{
public:
	explicit Engine( uint32_t seed );

	double melt      = 0.25;
	double pulse     = 0.0;
	double sprinkles = 0.5;

	void StartSwirl( double now, double bpm );
	void FollowBeat( double now, double bpm, double barPhase );
	// Advance by dt seconds and return what the shader needs for this frame.
	Uniforms Step( double dt, double now, const Look& look );

	double t = 0.0;// motion time, 0 .. kPeriod
	bool frozen = false;// for tests: time and grain stand still

private:
	double Random();
	uint32_t rng;
	double swirlStart = -1.0, swirlDur = 1.5, swirlCx = 0.5, swirlCy = 0.5, swirlSign = 1.0;
	double lastPhase  = -1.0;
	uint32_t frame    = 0;
};
}// namespace ss
