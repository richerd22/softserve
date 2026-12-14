// Checks site/index.html the way M5's "done when" asks:
//   - no page errors
//   - zero requests to any other site (every request is logged and printed)
//   - works with JavaScript storage blocked (localStorage, sessionStorage, indexedDB, cookies all throw)
//   - a link made on a phone opens on a laptop playing the same flavour
// Also writes screenshots to sheets/site-*.png.
//   node tools/check-site.mjs
import { createRequire } from 'node:module';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const require = createRequire( import.meta.url );
const { chromium, devices } = require( 'playwright' );
const root = path.resolve( path.dirname( fileURLToPath( import.meta.url ) ), '..' );
const url = 'file://' + path.join( root, 'site/index.html' );
let failed = 0;
const say = ( ok, msg ) => { console.log( ( ok ? 'ok   ' : 'FAIL ' ) + msg ); if( !ok ) failed++; };

const browser = await chromium.launch( { args: [ '--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader' ] } );

const blockStorage = () => {
	for( const k of [ 'localStorage', 'sessionStorage', 'indexedDB' ] )
		Object.defineProperty( window, k, { get() { throw new DOMException( 'blocked for the test', 'SecurityError' ); } } );
	Object.defineProperty( Document.prototype, 'cookie', { get() { throw new DOMException( 'blocked', 'SecurityError' ); }, set() { throw new DOMException( 'blocked', 'SecurityError' ); } } );
};

async function open( contextOptions, link ) {
	const ctx = await browser.newContext( contextOptions );
	await ctx.addInitScript( blockStorage );
	const page = await ctx.newPage();
	const requests = [], errors = [];
	page.on( 'request', r => requests.push( r.url() ) );
	page.on( 'pageerror', e => errors.push( String( e ) ) );
	page.on( 'console', m => { if( m.type() === 'error' ) errors.push( m.text() ); } );
	await page.goto( link || url );
	await page.waitForFunction( () => window.__softserve );
	await page.waitForTimeout( 400 );
	return { ctx, page, requests, errors };
}

// ---- phone: make a flavour, take its link ----
const phone = await open( { ...devices[ 'iPhone 13' ] } );
await phone.page.screenshot( { path: path.join( root, 'sheets/site-phone.png' ) } );
await phone.page.fill( '#mname', 'Test Phone Flavour' );
await phone.page.evaluate( () => document.getElementById( 'mrandom' ).click() );
await phone.page.fill( '#mname', 'Test Phone Flavour' );
const made = await phone.page.evaluate( () => ( { code: window.SoftServeFlavour.write( window.__softserve.current() ), link: window.__softserve.link( window.__softserve.current() ) } ) );
console.log( '     phone made:', made.code );
console.log( '     link:', made.link.replace( /^.*#/, '#' ) );

// ---- laptop: open that link ----
const laptop = await open( { viewport: { width: 1440, height: 900 } }, url + made.link.replace( /^[^#]*/, '' ) );
const playing = await laptop.page.evaluate( () => window.SoftServeFlavour.write( window.__softserve.current() ) );
say( playing === made.code, 'a link made on a phone plays the same flavour on a laptop' );
await laptop.page.screenshot( { path: path.join( root, 'sheets/site-laptop-top.png' ) } );
for( const id of [ 'play', 'make', 'tubs', 'get' ] ) {
	await laptop.page.evaluate( id => document.getElementById( id ).scrollIntoView( { behavior: 'instant' } ), id );
	await laptop.page.waitForTimeout( 150 );
	await laptop.page.screenshot( { path: path.join( root, `sheets/site-laptop-${ id }.png` ) } );
}

// ---- a broken link changes nothing and says why ----
const broken = await open( { viewport: { width: 1000, height: 700 } }, url + '#softserve1/Bad/123/soft+60' );
const toast = await broken.page.textContent( '#toast' );
say( /broken flavour/.test( toast ), 'a broken link says why: "' + toast + '"' );

// ---- paste box ----
await laptop.page.fill( '#paste', 'softserve1 / Pasted / 112233 445566 778899 AABBCC' );
say( await laptop.page.evaluate( () => window.__softserve.current().name ) === 'Pasted', 'the paste box loads a code' );
await laptop.page.fill( '#paste', 'nonsense' );
say( /Did not load/.test( await laptop.page.textContent( '#pasteerr' ) ), 'the paste box explains a bad code' );

// ---- gallery and tub download ----
const tubCount = await laptop.page.locator( '.tubcard' ).count();
say( tubCount >= 1, `gallery shows ${ tubCount } tubs` );
const [ dl ] = await Promise.all( [ laptop.page.waitForEvent( 'download' ), laptop.page.locator( '.tubcard .meta button' ).first().click() ] );
const fs = await import( 'node:fs' );
const text = fs.readFileSync( await dl.path(), 'utf8' );
const F = require( path.join( root, 'site/js/flavour.js' ) );
say( F.parseTub( text ).flavours.length === 8, `Download tub gives a file the reader loads (${ dl.suggestedFilename() })` );

// ---- requests and errors ----
for( const p of [ phone, laptop, broken ] ) {
	const outside = p.requests.filter( r => !r.startsWith( 'file://' ) && !r.startsWith( 'blob:' ) && !r.startsWith( 'data:' ) );
	say( outside.length === 0, `requests to other sites: ${ outside.length } (all requests: ${ p.requests.length } - ${ [ ...new Set( p.requests.map( r => r.split( ':' )[ 0 ] ) ) ].join( ', ' ) })` );
	say( p.errors.length === 0, 'no page errors with storage blocked' + ( p.errors.length ? ': ' + p.errors.join( ' | ' ) : '' ) );
}
await browser.close();
console.log( failed ? `${ failed } failed` : 'Site checks passed.' );
process.exit( failed ? 1 : 0 );
