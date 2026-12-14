// Soft Serve - flavour codes, OKLab, blending. JavaScript side.
// The C++ side is plugin/src/flavour.cpp. Both must pass flavour/tests.txt and
// flavour/blend-tests.txt. Change one, change the other.
//
// A flavour code is one line:
//   softserve1 / Blue Raspberry / 0A1F5C 1E6BFF 8FD3FF F6F1E7 / soft 60 / grain 20 / move 35
(function( root ) {
	'use strict';

	var DEFAULTS = { soft: 60, grain: 15, move: 35 };
	var SETTINGS = [ 'soft', 'grain', 'move' ];
	var NAME_OK = /^[A-Za-z0-9 \-'&!.]+$/;
	var HEX_OK = /^[0-9A-Fa-f]{6}$/;

	function fail( reason ) { return { ok: false, error: reason }; }

	function isSpace( c ) { return c === ' ' || c === '\t' || c === '\n' || c === '\r' || c === '\f' || c === '\v'; }
	function trim( s ) {
		var a = 0, b = s.length;
		while( a < b && isSpace( s[ a ] ) ) a++;
		while( b > a && isSpace( s[ b - 1 ] ) ) b--;
		return s.slice( a, b );
	}
	function words( s ) {
		var out = [], cur = '';
		for( var i = 0; i < s.length; i++ ) {
			if( isSpace( s[ i ] ) ) { if( cur ) { out.push( cur ); cur = ''; } }
			else cur += s[ i ];
		}
		if( cur ) out.push( cur );
		return out;
	}

	// %XX decoding, bytes as UTF-8. Bad escapes are left as they are.
	function percentDecode( s ) {
		var bytes = [];
		for( var i = 0; i < s.length; i++ ) {
			var c = s.charCodeAt( i );
			if( s[ i ] === '%' && i + 2 < s.length + 0 && /^[0-9A-Fa-f]{2}$/.test( s.substr( i + 1, 2 ) ) ) {
				bytes.push( parseInt( s.substr( i + 1, 2 ), 16 ) );
				i += 2;
			} else if( s[ i ] === '+' ) {
				bytes.push( 32 );
			} else if( c < 128 ) {
				bytes.push( c );
			} else {
				var enc = unescape( encodeURIComponent( s[ i ] ) );
				for( var j = 0; j < enc.length; j++ ) bytes.push( enc.charCodeAt( j ) );
			}
		}
		var str = '';
		for( var k = 0; k < bytes.length; k++ ) str += String.fromCharCode( bytes[ k ] );
		try { return decodeURIComponent( escape( str ) ); } catch( e ) { return str; }
	}

	// Read one code. Never throws. Returns { ok:true, flavour } or { ok:false, error }.
	function parse( input ) {
		if( typeof input !== 'string' ) return fail( 'not text' );
		var s = trim( input );
		// A pasted link: everything after the first # is the code.
		if( s.indexOf( '://' ) !== -1 ) {
			var hash = s.indexOf( '#' );
			if( hash === -1 ) return fail( 'link has no flavour in it' );
			s = trim( percentDecode( s.slice( hash + 1 ) ) );
		}
		if( s === '' ) return fail( 'empty' );
		if( s.length > 400 ) return fail( 'too long' );

		var parts = s.split( '/' ).map( trim );
		var head = parts[ 0 ].toLowerCase();
		if( !/^softserve[0-9]+$/.test( head ) ) return fail( 'does not start with softserve1' );
		if( head !== 'softserve1' ) return fail( 'made by a newer Soft Serve' );
		if( parts.length < 3 ) return fail( 'needs a name and colours' );

		var name = words( parts[ 1 ] ).join( ' ' );
		if( name === '' ) return fail( 'name is empty' );
		if( !NAME_OK.test( name ) ) return fail( 'name has a character that is not allowed' );
		if( name.length > 32 ) return fail( 'name is longer than 32 characters' );

		var cols = words( parts[ 2 ] );
		if( cols.length < 4 ) return fail( 'needs at least 4 colours' );
		if( cols.length > 6 ) return fail( 'has more than 6 colours' );
		var colours = [];
		for( var i = 0; i < cols.length; i++ ) {
			var c = cols[ i ];
			if( c[ 0 ] === '#' ) c = c.slice( 1 );
			if( !HEX_OK.test( c ) ) return fail( 'colour ' + ( i + 1 ) + ' is not six hex digits' );
			colours.push( c.toUpperCase() );
		}

		var f = { name: name, colours: colours, soft: DEFAULTS.soft, grain: DEFAULTS.grain, move: DEFAULTS.move };
		for( var p = 3; p < parts.length; p++ ) {
			var w = words( parts[ p ] );
			if( w.length === 0 ) continue;
			if( w.length % 2 !== 0 ) return fail( 'setting ' + ( p - 2 ) + ' needs a word and a number' );
			for( var q = 0; q < w.length; q += 2 ) {
				var key = w[ q ].toLowerCase();
				if( SETTINGS.indexOf( key ) === -1 ) continue;   // unknown word: skipped, not an error
				var num = w[ q + 1 ];
				if( !/^[0-9]{1,3}$/.test( num ) || parseInt( num, 10 ) > 100 )
					return fail( key + ' is not a whole number from 0 to 100' );
				f[ key ] = parseInt( num, 10 );
			}
		}
		return { ok: true, flavour: f };
	}

	function write( f ) {
		return 'softserve1 / ' + f.name + ' / ' + f.colours.join( ' ' ) +
			' / soft ' + f.soft + ' / grain ' + f.grain + ' / move ' + f.move;
	}

	// A tub file: up to 8 flavour lines. Lines starting with # are notes; the first
	// note names the tub. Bad lines are reported and skipped.
	function parseTub( text, fallbackName ) {
		var lines = String( text ).split( /\r\n|\r|\n/ );
		var tub = { name: '', flavours: [], problems: [] };
		for( var i = 0; i < lines.length; i++ ) {
			var line = trim( lines[ i ] );
			if( line === '' ) continue;
			if( line[ 0 ] === '#' ) {
				if( tub.name === '' && tub.flavours.length === 0 ) tub.name = trim( line.slice( 1 ) );
				continue;
			}
			var r = parse( line );
			if( !r.ok ) { tub.problems.push( 'line ' + ( i + 1 ) + ': ' + r.error ); continue; }
			if( tub.flavours.length >= 8 ) { tub.problems.push( 'line ' + ( i + 1 ) + ': a tub holds 8 flavours' ); continue; }
			tub.flavours.push( r.flavour );
		}
		if( tub.name === '' ) tub.name = fallbackName || 'Tub';
		return tub;
	}

	function writeTub( tub ) {
		return '# ' + tub.name + '\n' + tub.flavours.map( write ).join( '\n' ) + '\n';
	}

	// ---- colour ----

	function hexToSrgb( hex ) {
		var n = parseInt( hex, 16 );
		return [ ( ( n >> 16 ) & 255 ) / 255, ( ( n >> 8 ) & 255 ) / 255, ( n & 255 ) / 255 ];
	}
	function toLinear( c ) { return c <= 0.04045 ? c / 12.92 : Math.pow( ( c + 0.055 ) / 1.055, 2.4 ); }
	function toSrgb( c ) {
		c = Math.min( 1, Math.max( 0, c ) );
		return c <= 0.0031308 ? c * 12.92 : 1.055 * Math.pow( c, 1 / 2.4 ) - 0.055;
	}
	function hexToLab( hex ) {
		var s = hexToSrgb( hex );
		var r = toLinear( s[ 0 ] ), g = toLinear( s[ 1 ] ), b = toLinear( s[ 2 ] );
		var l = Math.cbrt( 0.4122214708 * r + 0.5363325363 * g + 0.0514459929 * b );
		var m = Math.cbrt( 0.2119034982 * r + 0.6806995451 * g + 0.1073969566 * b );
		var t = Math.cbrt( 0.0883024619 * r + 0.2817188376 * g + 0.6299787005 * b );
		return [
			0.2104542553 * l + 0.7936177850 * m - 0.0040720468 * t,
			1.9779984951 * l - 2.4285922050 * m + 0.4505937099 * t,
			0.0259040371 * l + 0.7827717662 * m - 0.8086757660 * t ];
	}
	function labToHex( lab ) {
		var l_ = lab[ 0 ] + 0.3963377774 * lab[ 1 ] + 0.2158037573 * lab[ 2 ];
		var m_ = lab[ 0 ] - 0.1055613458 * lab[ 1 ] - 0.0638541728 * lab[ 2 ];
		var s_ = lab[ 0 ] - 0.0894841775 * lab[ 1 ] - 1.2914855480 * lab[ 2 ];
		var l = l_ * l_ * l_, m = m_ * m_ * m_, s = s_ * s_ * s_;
		var rgb = [
			 4.0767416621 * l - 3.3077115913 * m + 0.2309699292 * s,
			-1.2684380046 * l + 2.6097574011 * m - 0.3413193965 * s,
			-0.0041960863 * l - 0.7034186147 * m + 1.7076147010 * s ];
		return rgb.map( function( c ) {
			var v = Math.round( toSrgb( c ) * 255 );
			return ( v < 16 ? '0' : '' ) + v.toString( 16 ).toUpperCase();
		} ).join( '' );
	}
	function mixLab( a, b, t ) { return [ a[ 0 ] + ( b[ 0 ] - a[ 0 ] ) * t, a[ 1 ] + ( b[ 1 ] - a[ 1 ] ) * t, a[ 2 ] + ( b[ 2 ] - a[ 2 ] ) * t ]; }

	// The six colour slots the shader draws. A flavour with fewer colours repeats
	// from the start: 4 colours -> 1 2 3 4 1 2.
	function slots( f ) {
		var out = [];
		for( var i = 0; i < 6; i++ ) out.push( hexToLab( f.colours[ i % f.colours.length ] ) );
		return out;
	}

	// What the shader gets: 6 OKLab colours and the three settings as 0..1.
	function look( f ) {
		return { lab: slots( f ), soft: f.soft / 100, grain: f.grain / 100, move: f.move / 100 };
	}
	function blendLooks( a, b, t ) {
		var lab = [];
		for( var i = 0; i < 6; i++ ) lab.push( mixLab( a.lab[ i ], b.lab[ i ], t ) );
		return {
			lab: lab,
			soft: a.soft + ( b.soft - a.soft ) * t,
			grain: a.grain + ( b.grain - a.grain ) * t,
			move: a.move + ( b.move - a.move ) * t };
	}
	// Flavour knob 0..1 across a tub. Each flavour sits at an exact step; between
	// steps the blend is eased so the knob lingers a little on each flavour.
	function lookAt( flavours, knob ) {
		var n = flavours.length;
		if( n === 0 ) return null;
		if( n === 1 ) return look( flavours[ 0 ] );
		var x = Math.min( 1, Math.max( 0, knob ) ) * ( n - 1 );
		var i = Math.min( n - 2, Math.floor( x ) );
		var t = x - i;
		t = t * t * ( 3 - 2 * t );
		return blendLooks( look( flavours[ i ] ), look( flavours[ i + 1 ] ), t );
	}
	function nearest( flavours, knob ) {
		var n = flavours.length;
		if( n === 0 ) return -1;
		return Math.round( Math.min( 1, Math.max( 0, knob ) ) * ( n - 1 ) );
	}

	var api = {
		DEFAULTS: DEFAULTS, parse: parse, write: write, parseTub: parseTub, writeTub: writeTub,
		hexToLab: hexToLab, labToHex: labToHex, mixLab: mixLab,
		look: look, blendLooks: blendLooks, lookAt: lookAt, nearest: nearest, percentDecode: percentDecode
	};
	root.SoftServeFlavour = api;
	if( typeof module !== 'undefined' && module.exports ) module.exports = api;
})( typeof window !== 'undefined' ? window : globalThis );
