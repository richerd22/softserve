#include "engine.h"
#include <algorithm>
#include <cmath>

namespace ss
{
static const double kSwirlTwist = 2.4;// radians at the peak

double MeltRate( double melt )
{
	return 0.15 + 3.85 * melt * melt;
}

static double Smooth( double a, double b, double x )
{
	double t = std::min( 1.0, std::max( 0.0, ( x - a ) / ( b - a ) ) );
	return t * t * ( 3.0 - 2.0 * t );
}

double SwirlEnvelope( double x )
{
	if( x <= 0.0 || x >= 1.0 )
		return 0.0;
	return x < 0.2 ? Smooth( 0.0, 0.2, x ) : 1.0 - Smooth( 0.2, 1.0, x );
}

Engine::Engine( uint32_t seed ) :
	rng( seed ? seed : 0x5EED5u )
{
}

double Engine::Random()// xorshift32, 0..1
{
	uint32_t x = rng;
	x ^= x << 13;
	x ^= x >> 17;
	x ^= x << 5;
	rng = x;
	return x / 4294967296.0;
}

void Engine::StartSwirl( double now, double bpm )
{
	swirlStart = now;
	swirlDur   = bpm > 0.0 ? 240.0 / bpm : 1.5;
	swirlCx    = 0.2 + 0.6 * Random();
	swirlCy    = 0.2 + 0.6 * Random();
	swirlSign  = Random() < 0.5 ? -1.0 : 1.0;
}

void Engine::FollowBeat( double now, double bpm, double barPhase )
{
	if( lastPhase >= 0.0 && barPhase < lastPhase - 0.5 )
		StartSwirl( now, bpm );
	lastPhase = barPhase;
}

Uniforms Engine::Step( double dt, double now, const Look& look )
{
	if( frozen )
		dt = 0.0;
	dt = std::min( 0.1, std::max( 0.0, dt ) );
	t  = std::fmod( t + dt * MeltRate( melt ), kPeriod );
	if( !frozen )
		frame = ( frame + 1 ) % 100000;

	Uniforms u;
	u.T = float( t );
	for( int i = 0; i < 6; ++i )
	{
		u.lab[ i * 3 + 0 ] = float( look.lab[ i ].L );
		u.lab[ i * 3 + 1 ] = float( look.lab[ i ].a );
		u.lab[ i * 3 + 2 ] = float( look.lab[ i ].b );
	}
	u.soft   = float( look.soft );
	u.grain  = float( look.grain * 2.0 * sprinkles );
	u.move   = float( look.move );
	u.melt   = float( melt );
	u.pulse  = float( pulse );
	double x = swirlStart < 0.0 ? 1.0 : ( now - swirlStart ) / swirlDur;
	u.swirl[ 0 ] = float( swirlCx );
	u.swirl[ 1 ] = float( swirlCy );
	u.swirl[ 2 ] = float( swirlSign * kSwirlTwist * SwirlEnvelope( x ) );
	u.seed       = float( ( frame % 977 ) * 1.618 );
	return u;
}
}// namespace ss
