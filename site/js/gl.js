// Soft Serve - the WebGL2 wrapper around shader/core.glsl.
// The plugin's wrapper is in plugin/src/SoftServe.cpp. Keep the two thin.
(function( root ) {
	'use strict';

	var VERT = '#version 300 es\nin vec2 aPos;\nvoid main() { gl_Position = vec4( aPos, 0.0, 1.0 ); }\n';

	// The site wrapper adds two test switches that stand in for the deck strip:
	// hue rotate and colorize. They are rough copies of Resolume's effects, for
	// checking that a flavour survives them - not a promise they match exactly.
	function fragment( core ) {
		return '#version 300 es\nprecision highp float;\nprecision highp int;\n' + core + '\n' +
			'uniform float uHue;\nuniform vec4 uColorize;\nout vec4 fragColor;\n' +
			'vec3 hueRotate( vec3 c, float a ) {\n' +
			'  const mat3 toYIQ = mat3( 0.299, 0.596, 0.211, 0.587, -0.274, -0.523, 0.114, -0.322, 0.312 );\n' +
			'  const mat3 toRGB = mat3( 1.0, 1.0, 1.0, 0.956, -0.272, -1.106, 0.621, -0.647, 1.703 );\n' +
			'  vec3 y = toYIQ * c; float h = atan( y.z, y.y ) + a; float r = length( y.yz );\n' +
			'  return clamp( toRGB * vec3( y.x, r * cos( h ), r * sin( h ) ), 0.0, 1.0 );\n}\n' +
			'void main() {\n' +
			'  vec3 c = softserve_colour( gl_FragCoord.xy );\n' +
			'  c = softserve_finish( c, gl_FragCoord.xy );\n' +
			'  if( uHue != 0.0 ) c = hueRotate( c, uHue * 6.28318530718 );\n' +
			'  if( uColorize.w > 0.0 ) { float l = dot( c, vec3( 0.2126, 0.7152, 0.0722 ) ); c = mix( c, uColorize.rgb * l * 1.6, uColorize.w ); }\n' +
			'  fragColor = vec4( c, 1.0 );\n}\n';
	}

	function compile( gl, type, src ) {
		var s = gl.createShader( type );
		gl.shaderSource( s, src );
		gl.compileShader( s );
		if( !gl.getShaderParameter( s, gl.COMPILE_STATUS ) ) throw new Error( gl.getShaderInfoLog( s ) );
		return s;
	}

	function Renderer( canvas, core ) {
		var gl = canvas.getContext( 'webgl2', { antialias: false, alpha: false, preserveDrawingBuffer: true } );
		if( !gl ) throw new Error( 'This browser has no WebGL2.' );
		this.gl = gl;
		var p = gl.createProgram();
		gl.attachShader( p, compile( gl, gl.VERTEX_SHADER, VERT ) );
		gl.attachShader( p, compile( gl, gl.FRAGMENT_SHADER, fragment( core ) ) );
		gl.bindAttribLocation( p, 0, 'aPos' );
		gl.linkProgram( p );
		if( !gl.getProgramParameter( p, gl.LINK_STATUS ) ) throw new Error( gl.getProgramInfoLog( p ) );
		this.program = p;
		var buf = gl.createBuffer();
		gl.bindBuffer( gl.ARRAY_BUFFER, buf );
		gl.bufferData( gl.ARRAY_BUFFER, new Float32Array( [ -1, -1, 3, -1, -1, 3 ] ), gl.STATIC_DRAW );
		gl.enableVertexAttribArray( 0 );
		gl.vertexAttribPointer( 0, 2, gl.FLOAT, false, 0, 0 );
		var names = [ 'uRes', 'uT', 'uLab', 'uSoft', 'uGrain', 'uMove', 'uMelt', 'uPulse', 'uSwirl', 'uSeed', 'uHue', 'uColorize' ];
		this.loc = {};
		for( var i = 0; i < names.length; i++ ) this.loc[ names[ i ] ] = gl.getUniformLocation( p, names[ i ] );
		this.hue = 0;
		this.colorize = [ 0, 0, 0, 0 ];
	}
	Renderer.prototype.draw = function( u, width, height ) {
		var gl = this.gl, L = this.loc;
		gl.viewport( 0, 0, width, height );
		gl.useProgram( this.program );
		var lab = new Float32Array( 18 );
		for( var i = 0; i < 6; i++ ) { lab[ i * 3 ] = u.lab[ i ][ 0 ]; lab[ i * 3 + 1 ] = u.lab[ i ][ 1 ]; lab[ i * 3 + 2 ] = u.lab[ i ][ 2 ]; }
		gl.uniform2f( L.uRes, width, height );
		gl.uniform1f( L.uT, u.T );
		gl.uniform3fv( L.uLab, lab );
		gl.uniform1f( L.uSoft, u.soft );
		gl.uniform1f( L.uGrain, u.grain );
		gl.uniform1f( L.uMove, u.move );
		gl.uniform1f( L.uMelt, u.melt );
		gl.uniform1f( L.uPulse, u.pulse );
		gl.uniform3f( L.uSwirl, u.swirl[ 0 ], u.swirl[ 1 ], u.swirl[ 2 ] );
		gl.uniform1f( L.uSeed, u.seed );
		gl.uniform1f( L.uHue, this.hue );
		gl.uniform4f( L.uColorize, this.colorize[ 0 ], this.colorize[ 1 ], this.colorize[ 2 ], this.colorize[ 3 ] );
		gl.drawArrays( gl.TRIANGLES, 0, 3 );
	};

	root.SoftServeGL = { Renderer: Renderer, fragment: fragment };
})( typeof window !== 'undefined' ? window : globalThis );
