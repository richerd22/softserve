// Soft Serve - the motion engine. JavaScript side.
// Turns knobs, the clock and the beat into the uniforms shader/core.glsl reads.
// The C++ side is plugin/src/engine.cpp and follows the same rules:
//   - Melt sets speed. Time is integrated, so turning Melt never jumps the picture.
//   - Time wraps at PERIOD; the shader's motion is periodic over it, so no jump.
//   - Swirl twists from a random point and settles in one bar (1.5 s with no BPM).
//   - Follow the beat swirls at the start of each bar.
(function( root ) {
	'use strict';
	var F = root.SoftServeFlavour || ( typeof require !== 'undefined' ? require( './flavour.js' ) : null );

	var PERIOD = 4096;
	var SWIRL_TWIST = 2.4;   // radians at the peak

	function rate( melt ) { return 0.15 + 3.85 * melt * melt; }
	function smooth( a, b, x ) { var t = Math.min( 1, Math.max( 0, ( x - a ) / ( b - a ) ) ); return t * t * ( 3 - 2 * t ); }
	function swirlEnvelope( x ) {
		if( x <= 0 || x >= 1 ) return 0;
		return x < 0.2 ? smooth( 0, 0.2, x ) : 1 - smooth( 0.2, 1, x );
	}

	function Engine( seed ) {
		this.t = 0;
		this.melt = 0.25;
		this.pulse = 0;
		this.sprinkles = 0.5;
		this.knob = 0;
		this.flavours = [];
		this.override = null;      // a single flavour shown instead of the tub (pasted, or made)
		this.swirl = { start: -1, dur: 1.5, cx: 0.5, cy: 0.5, sign: 1 };
		this.lastPhase = -1;
		this.frame = 0;
		this.rng = ( seed >>> 0 ) || 0x5EED5;
	}
	Engine.prototype.random = function() {   // xorshift32, 0..1
		var x = this.rng;
		x ^= x << 13; x >>>= 0; x ^= x >>> 17; x ^= x << 5; x >>>= 0;
		this.rng = x;
		return x / 4294967296;
	};
	Engine.prototype.setTub = function( flavours ) { this.flavours = flavours.slice(); };
	Engine.prototype.startSwirl = function( now, bpm ) {
		this.swirl.start = now;
		this.swirl.dur = bpm > 0 ? 240 / bpm : 1.5;
		this.swirl.cx = 0.2 + 0.6 * this.random();
		this.swirl.cy = 0.2 + 0.6 * this.random();
		this.swirl.sign = this.random() < 0.5 ? -1 : 1;
	};
	// Call every frame with the host's beat, if any. Swirls when a new bar starts.
	Engine.prototype.followBeat = function( now, bpm, phase ) {
		if( this.lastPhase >= 0 && phase < this.lastPhase - 0.5 ) this.startSwirl( now, bpm );
		this.lastPhase = phase;
	};
	Engine.prototype.currentLook = function() {
		if( this.override ) return F.look( this.override );
		return F.lookAt( this.flavours, this.knob );
	};
	// dt and now in seconds.
	Engine.prototype.step = function( dt, now ) {
		dt = Math.min( 0.1, Math.max( 0, dt ) );
		this.t = ( this.t + dt * rate( this.melt ) ) % PERIOD;
		this.frame = ( this.frame + 1 ) % 100000;
		var look = this.currentLook();
		var x = this.swirl.start < 0 ? 1 : ( now - this.swirl.start ) / this.swirl.dur;
		return {
			T: this.t,
			lab: look.lab,
			soft: look.soft,
			grain: look.grain * 2 * this.sprinkles,
			move: look.move,
			melt: this.melt,
			pulse: this.pulse,
			swirl: [ this.swirl.cx, this.swirl.cy, this.swirl.sign * SWIRL_TWIST * swirlEnvelope( x ) ],
			seed: ( this.frame % 977 ) * 1.618
		};
	};

	var api = { Engine: Engine, PERIOD: PERIOD, rate: rate, swirlEnvelope: swirlEnvelope };
	root.SoftServeEngine = api;
	if( typeof module !== 'undefined' && module.exports ) module.exports = api;
})( typeof window !== 'undefined' ? window : globalThis );
