// Contact sheets, drawn by the real shader in headless Chromium.
//   node tools/sheet.mjs m1                     sheets/m1-blends.png: the 8 Classics and the 7 halfway blends
//   node tools/sheet.mjs tubs [file ...]        sheets/<tub>.png per tub: plain, hue rotated, colorized
//   node tools/sheet.mjs candidates             sheets/candidates/*.png: the M6 drafts, numbered, plus all.png
//   node tools/sheet.mjs frames                 sheets/m1-motion.png: one flavour over two minutes
// Options: --t=<motion time>  --w=<tile width>
import fs from 'node:fs';
import path from 'node:path';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';

const require = createRequire( import.meta.url );
const { chromium } = require( 'playwright' );
const root = path.resolve( path.dirname( fileURLToPath( import.meta.url ) ), '..' );
const F = require( path.join( root, 'site/js/flavour.js' ) );
const args = process.argv.slice( 2 );
const opt = ( k, d ) => { const a = args.find( x => x.startsWith( `--${k}=` ) ); return a ? a.split( '=' )[ 1 ] : d; };
const mode = args[ 0 ] || 'm1';
const W = +opt( 'w', 480 ), H = Math.round( W * 9 / 16 );
const T = +opt( 't', 731 );

const browser = await chromium.launch( { args: [ '--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader' ] } );
const page = await browser.newPage( { viewport: { width: W, height: H }, deviceScaleFactor: 1 } );
const errors = [];
page.on( 'pageerror', e => errors.push( String( e ) ) );
await page.goto( 'file://' + path.join( root, 'proto/softserve-m1.html' ) + '?freeze' );
await page.waitForFunction( () => window.__softserve );
await page.evaluate( () => document.body.classList.add( 'hidden' ) );

// tiles: [{ label, sub, setup: {knob|code, hue, colorize, t} }]
async function sheet( title, tiles, cols, file ) {
	const png = await page.evaluate( async ( { title, tiles, cols, W, H } ) => {
		const S = window.__softserve, F = window.SoftServeFlavour;
		const gl = document.getElementById( 'c' );
		gl.width = W; gl.height = H;
		const pad = 10, head = 56, cap = 34;
		const rows = Math.ceil( tiles.length / cols );
		const out = document.createElement( 'canvas' );
		out.width = pad + cols * ( W + pad );
		out.height = head + rows * ( H + cap + pad );
		const c = out.getContext( '2d' );
		c.fillStyle = '#0b0b0d'; c.fillRect( 0, 0, out.width, out.height );
		c.fillStyle = '#fff'; c.font = '800 22px -apple-system, Helvetica, Arial, sans-serif';
		c.fillText( title, pad, 34 );
		tiles.forEach( ( t, i ) => {
			const e = S.engine;
			e.override = t.code ? F.parse( t.code ).flavour : null;
			if( t.knob !== undefined ) e.knob = t.knob;
			e.t = t.t; e.melt = 0.25; e.sprinkles = 0.5; e.pulse = 0;
			S.renderer.hue = t.hue || 0;
			S.renderer.colorize = [ 1.0, 0.55, 0.18, t.colorize || 0 ];
			S.drawNow();
			const x = pad + ( i % cols ) * ( W + pad ), y = head + Math.floor( i / cols ) * ( H + cap + pad );
			c.drawImage( gl, x, y );
			c.fillStyle = '#fff'; c.font = '700 13px -apple-system, Helvetica, Arial, sans-serif';
			c.fillText( t.label, x, y + H + 16 );
			c.fillStyle = 'rgba(255,255,255,.55)'; c.font = '11px Menlo, monospace';
			c.fillText( t.sub || '', x, y + H + 30 );
		} );
		return out.toDataURL( 'image/png' );
	}, { title, tiles, cols, W, H } );
	fs.mkdirSync( path.dirname( file ), { recursive: true } );
	fs.writeFileSync( file, Buffer.from( png.split( ',' )[ 1 ], 'base64' ) );
	console.log( 'wrote', path.relative( root, file ) );
}

const classics = F.parseTub( fs.readFileSync( path.join( root, 'flavours/01 Classics.txt' ), 'utf8' ) );

if( mode === 'm1' ) {
	const n = classics.flavours.length, tiles = [];
	for( let i = 0; i < n; i++ ) {
		tiles.push( { label: `${i + 1}  ${classics.flavours[ i ].name}`, sub: `Flavour ${( i / ( n - 1 ) ).toFixed( 3 )}`, knob: i / ( n - 1 ), t: T } );
		if( i < n - 1 ) tiles.push( { label: `${classics.flavours[ i ].name} / ${classics.flavours[ i + 1 ].name}`, sub: `halfway - Flavour ${( ( i + 0.5 ) / ( n - 1 ) ).toFixed( 3 )}`, knob: ( i + 0.5 ) / ( n - 1 ), t: T } );
	}
	await sheet( 'Soft Serve - Classics: 8 flavours and the 7 halfway blends (read left to right)', tiles, 5, path.join( root, 'sheets/m1-blends.png' ) );
} else if( mode === 'frames' ) {
	const code = F.write( classics.flavours[ +opt( 'flavour', 4 ) ] );
	const tiles = [];
	for( let k = 0; k < 10; k++ ) tiles.push( { label: `${k * 12} s`, sub: 'Melt 0.25', code, t: T + k * 12 * 0.39 } );
	await sheet( 'Soft Serve - one flavour, every 12 seconds at the default Melt', tiles, 5, path.join( root, 'sheets/m1-motion.png' ) );
} else if( mode === 'tubs' ) {
	const dir = path.join( root, opt( 'dir', 'flavours' ) );
	const files = args.slice( 1 ).filter( a => !a.startsWith( '--' ) );
	const list = files.length ? files : fs.readdirSync( dir ).filter( f => f.endsWith( '.txt' ) ).sort();
	const outDir = path.join( root, opt( 'out', 'sheets' ) );
	for( const f of list ) {
		const tub = F.parseTub( fs.readFileSync( path.join( dir, f ), 'utf8' ), f.replace( /\.txt$/, '' ) );
		const tiles = [];
		for( const fl of tub.flavours ) {
			const code = F.write( fl ), num = ( fl.number ? fl.number + '  ' : '' );
			tiles.push( { label: num + fl.name, sub: 'plain', code, t: T } );
			tiles.push( { label: num + fl.name, sub: 'hue rotate 0.33', code, t: T, hue: 0.33 } );
			tiles.push( { label: num + fl.name, sub: 'colorize amber', code, t: T, colorize: 1 } );
		}
		await sheet( `Soft Serve - ${tub.name}`, tiles, 6, path.join( outDir, f.replace( /\.txt$/, '.png' ) ) );
	}
}
else if( mode === 'candidates' ) {
	const dir = path.join( root, 'flavours/candidates' ), outDir = path.join( root, 'sheets/candidates' );
	const all = [];
	for( const f of fs.readdirSync( dir ).filter( f => f.endsWith( '.txt' ) ).sort() ) {
		const tubName = f.replace( /^\d+ /, '' ).replace( /\.txt$/, '' ), tiles = [];
		for( const line of fs.readFileSync( path.join( dir, f ), 'utf8' ).split( '\n' ) ) {
			const m = line.match( /^(\d{3}) (.*)$/ );
			if( !m ) continue;
			const r = F.parse( m[ 2 ] );
			if( !r.ok ) throw new Error( line + ': ' + r.error );
			const label = `${m[ 1 ]}  ${r.flavour.name}`, code = m[ 2 ];
			tiles.push( { label, sub: 'plain', code, t: T } );
			tiles.push( { label, sub: 'hue rotate 0.33', code, t: T, hue: 0.33 } );
			tiles.push( { label, sub: 'colorize amber', code, t: T, colorize: 1 } );
			all.push( { label, sub: tubName, code, t: T } );
		}
		await sheet( `Soft Serve - ${tubName} - candidates (each: plain, hue rotated, colorized)`, tiles, 6, path.join( outDir, f.replace( /\.txt$/, '.png' ) ) );
	}
	await sheet( `Soft Serve - all ${ all.length } candidates. Reply with the numbers to kill.`, all, 10, path.join( outDir, '00 all.png' ) );
}
if( errors.length ) { console.log( 'page errors:', errors ); process.exitCode = 1; }
await browser.close();
