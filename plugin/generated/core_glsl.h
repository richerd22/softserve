// Made by tools/build.mjs - do not edit. Change the source and run: node tools/build.mjs
#pragma once

static const char* const kCoreGlsl[] = {
R"SS(// Soft Serve - the drawing code. This is the only copy.
//
// The plugin (GLSL 4.10 core) and the site (WebGL2, GLSL ES 3.00) both paste this
// file between their own few lines of wrapper. If you change it, run
// `node tools/build.mjs` so both get the new copy, and look at it in both.
//
// Everything the CPU side works out (palette in OKLab, motion time, swirl) comes in
// as uniforms. Nothing in here reads a clock.
//
// Motion is periodic over SS_PERIOD units of uT, with every frequency a whole
// number of turns per period, so the CPU can wrap uT without a jump. At the
// fastest Melt that period is about 17 minutes; at the default it is over an hour.

uniform vec2  uRes;      // output size in pixels
uniform float uT;        // motion time, 0 .. SS_PERIOD, wrapped by the CPU
uniform vec3  uLab[6];   // palette, OKLab (L, a, b)
uniform float uSoft;     // 0..1  how hazy the blend is
uniform float uGrain;    // 0..2  grain amount (flavour grain x Sprinkles)
uniform float uMove;     // 0..1  how far the colour wanders
uniform float uMelt;     // 0..1  Melt knob (speed is already in uT)
uniform float uPulse;    // 0..1  Pulse knob
uniform vec3  uSwirl;    // x, y: centre in 0..1 of the frame; z: twist in radians
uniform float uSeed;     // changes every frame, for grain

#define SS_PERIOD 4096.0
#define SS_TAU 6.28318530718

// One phase per frequency: k whole turns per period.
float ss_ph( float k, float offset )
{
	return uT * ( SS_TAU / SS_PERIOD ) * k + offset;
}

mat2 ss_rot( float a )
{
	float c = cos( a ), s = sin( a );
	return mat2( c, s, -s, c );
}

// Hash without sine (Dave Hoskins), stable at 4K coordinates.
float ss_hash( vec2 p )
{
	vec3 p3 = fract( vec3( p.xyx ) * 0.1031 );
	p3 += dot( p3, p3.yzx + 33.33 );
	return fract( ( p3.x + p3.y ) * p3.z );
}

vec3 ss_oklab_to_linear( vec3 c )
{
	float l_ = c.x + 0.3963377774 * c.y + 0.2158037573 * c.z;
	float m_ = c.x - 0.1055613458 * c.y - 0.0638541728 * c.z;
	float s_ = c.x - 0.0894841775 * c.y - 1.2914855480 * c.z;
	float l = l_ * l_ * l_;
	float m = m_ * m_ * m_;
	float s = s_ * s_ * s_;
	return vec3(
		 4.0767416621 * l - 3.3077115913 * m + 0.2309699292 * s,
		-1.2684380046 * l + 2.6097574011 * m - 0.3413193965 * s,
		-0.0041960863 * l - 0.7034186147 * m + 1.7076147010 * s );
}

vec3 ss_linear_to_srgb( vec3 c )
{
	c = clamp( c, 0.0, 1.0 );
	vec3 lo = c * 12.92;
	vec3 hi = 1.055 * pow( c, vec3( 1.0 / 2.4 ) ) - 0.055;
	return mix( lo, hi, step( vec3( 0.0031308 ), c ) );
}

// Where colour i sits at the current time. Six slow orbits, each from two
// sines on different whole-number frequencies, so the paths never line up.
vec2 ss_centre( int i, float aspect, float reach )
{
	float fi = float( i );
	float kx = 37.0 + 17.0 * fi;
	float ky = 29.0 + 13.0 * fi + 2.0 * mod( fi, 2.0 );
	vec2 home = vec2( cos( fi * 1.0472 + 0.4 ), sin( fi * 1.0472 + 0.4 ) ) * vec2( 0.26 * aspect, 0.22 );
	vec2 wander = vec2(
		sin( ss_ph( kx, fi * 2.1 ) ) + 0.35 * sin( ss_ph( kx * 2.0 + 7.0, fi ) ),
		sin( ss_ph( ky, fi * 1.3 + 0.7 ) ) + 0.35 * sin( ss_ph( ky * 2.0 + 5.0, fi * 0.5 ) ) );
	return home * ( 1.0 - 0.35 * reach ) + wander * vec2( 0.22 * aspect, 0.17 ) * reach;
}

// The picture before grain: sRGB, 0..1.
vec3 softserve_colour( vec2 fragCoord )
{
	float aspect = uRes.x / uRes.y;
	vec2 p = ( fragCoord - 0.5 * uRes ) / uRes.y;   // height is -0.5 .. 0.5, round blobs at any aspect

	// Swirl: twist around a point, strongest in the middle, fading out.
	vec2 sc = ( uSwirl.xy - 0.5 ) * vec2( aspect, 1.0 );
	vec2 sd = p - sc;
	p = sc + ss_rot( uSwirl.z * exp( -dot( sd, sd ) / 0.10 ) ) * sd;

	// Fold: two passes of a slow domain warp. This is what makes the fields
	// drift and fold into each other instead of sliding around as discs.
	float reach = mix( 0.25, 1.0, uMove );
	float amp = ( 0.10 + 0.26 * uMove ) * ( 0.75 + 0.5 * uMelt );
	vec2 q = p;
	q += amp * vec2(
		sin( dot( q, vec2( 4.3, 2.1 ) ) + ss_ph( 41.0, 0.0 ) ),
		sin( dot( q, vec2( -2.4, 4.6 ) ) + ss_ph( 53.0, 1.7 ) ) );
	q += amp * 0.7 * vec2(
		sin( dot( q, vec2( -4.2, 2.9 ) ) + ss_ph( 67.0, 2.9 ) ),
		sin( dot( q, vec2( 3.4, 4.6 ) ) + ss_ph( 79.0, 0.3 ) ) );
	q += amp * 0.35 * vec2(
		sin( dot( q, vec2( 6.3, -5.1 ) ) + ss_ph( 97.0, 4.1 ) ),
		sin( dot( q, vec2( 5.7, 6.9 ) ) + ss_ph( 89.0, 2.2 ) ) );

	// Six soft fields. Weights are a softmax of distance, so there is never an edge.
	// Each colour gets its own size, so the fields are not all the same.
	float s = mix( 0.15, 0.40, uSoft ) * ( 1.0 + 0.30 * uPulse );
	float d2[ 6 ];
	float dmin = 1e9;
	for( int i = 0; i < 6; ++i )
	{
		vec2 d = q - ss_centre( i, aspect, reach );
		float size = s * ( 0.75 + 0.5 * fract( float( i ) * 0.618034 + 0.3 ) );
		d2[ i ] = dot( d, d ) / ( size * size );
		dmin = min( dmin, d2[ i ] );
	}
	vec3 lab = vec3( 0.0 );
	float wsum = 0.0;
	for( int i = 0; i < 6; ++i )
	{
		float w = exp( -( d2[ i ] - dmin ) );
		lab += w * uLab[ i ];
		wsum += w;
	}
	lab /= wsum;

	// Haze: pull towards the palette's middle, more when soft is high.
	vec3 mid = ( uLab[ 0 ] + uLab[ 1 ] + uLab[ 2 ] + uLab[ 3 ] + uLab[ 4 ] + uLab[ 5 ] ) / 6.0;
	lab = mix( lab, mid, 0.22 * uSoft * uSoft );

	// Frosted glass: a slow, very wide ripple of light over the top.
	float light = sin( q.x * 1.7 + ss_ph( 23.0, 0.5 ) ) * sin( q.y * 2.1 - ss_ph( 31.0, 1.1 ) );
	lab.x += 0.035 * light;

	// Pulse: breathe brighter.
	lab.x += 0.10 * uPulse * ( 1.0 - lab.x );

	return ss_linear_to_srgb( ss_oklab_to_linear( lab ) );
}

// Grain, then a little dither that stays on even at grain 0 so dark flavours
// do not band on 8-bit outputs.
vec3 softserve_finish( vec3 rgb, vec2 fragCoord )
{
	vec2 fc = floor( fragCoord );
	float n1 = ss_hash( fc + uSeed * 1.37 );
	float n2 = ss_hash( fc.yx + uSeed * 2.71 + 17.0 );
	float g = ( n1 + n2 - 1.0 );                       // triangular, -1 .. 1
	float lum = dot( rgb, vec3( 0.2126, 0.7152, 0.0722 ) );
	float body = 0.35 + 0.65 * sqrt( clamp( lum, 0.0, 1.0 ) );   // less grain in the blacks
	rgb += g * 0.07 * uGrain * body;
	rgb += ( ss_hash( fc * 1.17 + uSeed ) + ss_hash( fc * 0.91 + uSeed + 5.3 ) - 1.0 ) / 255.0;
	return clamp( rgb, 0.0, 1.0 );
}
)SS",
nullptr };
