// Plugin vs browser: the same flavour at the same frozen time must give the
// same picture. Renders the plugin through tools/host (Linux, Mesa) and the
// page through headless Chromium, then compares pixel by pixel.
//
//   node tools/compare-plugin.mjs [time] [knob]
//
// Sprinkles is 0 so the only noise left is the dither, which is the same
// on both sides because the frame number is pinned to 0.
import { createRequire } from 'module';
import { execFileSync } from 'child_process';
import fs from 'fs';
import os from 'os';
import path from 'path';
import { fileURLToPath } from 'url';

const require = createRequire( import.meta.url );
const { chromium } = require( 'playwright' );
const zlib = require( 'zlib' );

const root = path.resolve( path.dirname( fileURLToPath( import.meta.url ) ), '..' );
const T = +( process.argv[ 2 ] || 100 ), KNOB = +( process.argv[ 3 ] || 0 );
const W = 640, H = 360;
const tmp = fs.mkdtempSync( path.join( os.tmpdir(), 'ss-compare-' ) );

// ---- plugin ----
const pluginPng = path.join( tmp, 'plugin.png' );
execFileSync( path.join( root, 'build/host' ), [ path.join( root, 'build/SoftServe.so' ), 'run', W, H,
	`set 3=0;set 0=${ KNOB };frames 1;png ${ pluginPng }` ].map( String ),
	{ env: { ...process.env, SOFTSERVE_FREEZE: String( T ) }, stdio: 'pipe' } );

// A tiny PNG reader: 8-bit RGBA, no interlace (what tools/host writes).
function readPng( file ) {
	const b = fs.readFileSync( file );
	let p = 8, w = 0, h = 0;
	const idat = [];
	while( p < b.length ) {
		const len = b.readUInt32BE( p ), type = b.toString( 'ascii', p + 4, p + 8 );
		if( type === 'IHDR' ) { w = b.readUInt32BE( p + 8 ); h = b.readUInt32BE( p + 12 ); }
		if( type === 'IDAT' ) idat.push( b.subarray( p + 8, p + 8 + len ) );
		p += 12 + len;
	}
	const raw = zlib.inflateSync( Buffer.concat( idat ) ), out = Buffer.alloc( w * h * 4 ), s = w * 4;
	for( let y = 0; y < h; y++ ) {
		const f = raw[ y * ( s + 1 ) ], row = raw.subarray( y * ( s + 1 ) + 1, ( y + 1 ) * ( s + 1 ) );
		for( let x = 0; x < s; x++ ) {
			const a = x >= 4 ? out[ y * s + x - 4 ] : 0, up = y ? out[ ( y - 1 ) * s + x ] : 0, c = x >= 4 && y ? out[ ( y - 1 ) * s + x - 4 ] : 0;
			let v = row[ x ];
			if( f === 1 ) v += a; else if( f === 2 ) v += up; else if( f === 3 ) v += ( a + up ) >> 1;
			else if( f === 4 ) { const pp = a + up - c, pa = Math.abs( pp - a ), pb = Math.abs( pp - up ), pc = Math.abs( pp - c ); v += pa <= pb && pa <= pc ? a : pb <= pc ? up : c; }
			out[ y * s + x ] = v & 255;
		}
	}
	return { w, h, px: out };
}
const plug = readPng( pluginPng );

// ---- browser ----
const browser = await chromium.launch( { args: [ '--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader' ] } );
const page = await browser.newPage( { viewport: { width: W, height: H }, deviceScaleFactor: 1 } );
await page.goto( 'file://' + path.join( root, 'proto/softserve-m1.html' ) + '?freeze' );
await page.waitForFunction( () => window.__softserve );
const web = await page.evaluate( ( [ T, KNOB ] ) => {
	const s = window.__softserve, e = s.engine;
	e.sprinkles = 0; e.knob = KNOB; e.t = T; e.frame = -1; e.melt = 0.25; e.pulse = 0;
	s.drawNow();
	const gl = s.renderer.gl, w = gl.drawingBufferWidth, h = gl.drawingBufferHeight, px = new Uint8Array( w * h * 4 );
	gl.readPixels( 0, 0, w, h, gl.RGBA, gl.UNSIGNED_BYTE, px );
	return { w, h, px: Array.from( px ) };
}, [ T, KNOB ] );
await browser.close();

if( web.w !== plug.w || web.h !== plug.h ) { console.log( 'sizes differ', web.w, web.h, plug.w, plug.h ); process.exit( 1 ); }
// GL rows are bottom up in the page read; the PNG is top down.
let sum = 0, max = 0, over2 = 0;
for( let y = 0; y < H; y++ )
	for( let x = 0; x < W; x++ )
		for( let c = 0; c < 3; c++ ) {
			const d = Math.abs( plug.px[ ( y * W + x ) * 4 + c ] - web.px[ ( ( H - 1 - y ) * W + x ) * 4 + c ] );
			sum += d; if( d > max ) max = d; if( d > 2 ) over2++;
		}
const mean = sum / ( W * H * 3 );
console.log( `t ${ T } knob ${ KNOB }: mean difference ${ mean.toFixed( 3 ) } / 255, largest ${ max }, values off by more than 2: ${ over2 }` );
fs.rmSync( tmp, { recursive: true } );
process.exit( mean < 1 && max <= 8 ? 0 : 1 );
