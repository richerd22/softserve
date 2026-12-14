// Runs flavour/tests.txt and flavour/blend-tests.txt against the JavaScript reader.
//   node tools/test-flavour.mjs            run the tests
//   node tools/test-flavour.mjs --write-blend   (re)write the expected blend numbers
// Exits 1 on any failure.
import fs from 'node:fs';
import path from 'node:path';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';

const root = path.resolve( path.dirname( fileURLToPath( import.meta.url ) ), '..' );
const require = createRequire( import.meta.url );
const F = require( path.join( root, 'site/js/flavour.js' ) );

let pass = 0, failures = [];
function check( label, got, want ) {
	if( got === want ) pass++;
	else failures.push( `${label}\n    want: ${want}\n    got:  ${got}` );
}

// ---- codes ----
export function readCases( file ) {
	const lines = fs.readFileSync( file, 'utf8' ).split( '\n' );
	const cases = [];
	let cur = null;
	lines.forEach( ( line, i ) => {
		if( line.startsWith( 'in:' ) ) cur = { line: i + 1, input: line.slice( 3 ).replace( /^ /, '' ) };
		else if( line.startsWith( 'ok:' ) && cur ) { cur.ok = line.slice( 4 ); cases.push( cur ); cur = null; }
		else if( line.startsWith( 'err:' ) && cur ) { cur.err = line.slice( 5 ); cases.push( cur ); cur = null; }
	} );
	return cases;
}

const cases = readCases( path.join( root, 'flavour/tests.txt' ) );
for( const c of cases ) {
	const r = F.parse( c.input );
	const got = r.ok ? 'ok: ' + F.write( r.flavour ) : 'err: ' + r.error;
	const want = c.ok !== undefined ? 'ok: ' + c.ok : 'err: ' + c.err;
	check( `tests.txt line ${c.line}`, got, want );
	if( c.ok !== undefined ) {
		const again = F.parse( c.ok );
		check( `tests.txt line ${c.line} reads back`, again.ok ? F.write( again.flavour ) : 'err: ' + again.error, c.ok );
	}
}

// ---- tubs ----
const tub = F.parseTub( '# Test Tub\n\nsoftserve1 / A / 000000 111111 222222 333333\n# a note\nnope\n' +
	Array.from( { length: 8 }, ( _, i ) => `softserve1 / B${i} / 000000 111111 222222 333333` ).join( '\n' ), 'file' );
check( 'tub name', tub.name, 'Test Tub' );
check( 'tub holds 8', String( tub.flavours.length ), '8' );
check( 'tub problems', tub.problems.join( '; ' ), 'line 5: does not start with softserve1; line 13: a tub holds 8 flavours' );
check( 'tub fallback name', F.parseTub( 'softserve1 / A / 000000 111111 222222 333333', 'My File' ).name, 'My File' );

// ---- blending ----
const blendFile = path.join( root, 'flavour/blend-tests.txt' );
const blendCases = [
	[ '000000', 'FFFFFF', 0.5 ], [ 'FF0000', '0000FF', 0.5 ], [ 'FF0000', '00FF00', 0.5 ],
	[ '0A1F5C', 'F6F1E7', 0.25 ], [ '0A1F5C', 'F6F1E7', 0.75 ], [ 'E5170F', '34A1E5', 0.5 ],
	[ 'FFC870', '003FBA', 0.33 ], [ '1ED760', 'FF71CE', 0.5 ], [ '101010', '202020', 0.5 ],
	[ '123456', '123456', 0.9 ], [ '000000', '000000', 0.0 ], [ 'FFFFFF', '000000', 1.0 ],
	[ '00C8FF', 'FFA000', 0.1 ], [ '8FD3FF', '3B0A45', 0.6 ], [ '050505', '0A0A14', 0.5 ],
];
const flavourBlends = [
	[ 'softserve1 / A / 0A1F5C 1E6BFF 8FD3FF F6F1E7 / soft 60 / grain 20 / move 35',
	  'softserve1 / B / FF7A00 FFD1A1 FFF4E0 F25C05 C73E1D / soft 80 / grain 10 / move 50', 0.5 ],
	[ 'softserve1 / A / 000000 FFFFFF 000000 FFFFFF',
	  'softserve1 / B / FF0000 00FF00 0000FF FFFF00 00FFFF FF00FF / soft 0 / grain 100 / move 100', 0.25 ],
];
function blendLine( a, b, t ) { return `mix ${a} ${b} ${t} = ${F.labToHex( F.mixLab( F.hexToLab( a ), F.hexToLab( b ), t ) )}`; }
function flavourLine( a, b, t ) {
	const l = F.blendLooks( F.look( F.parse( a ).flavour ), F.look( F.parse( b ).flavour ), t );
	return `flavour ${t} = ${l.lab.map( F.labToHex ).join( ' ' )} soft ${l.soft.toFixed( 4 )} grain ${l.grain.toFixed( 4 )} move ${l.move.toFixed( 4 )}`;
}

if( process.argv.includes( '--write-blend' ) ) {
	let out = '# Soft Serve - OKLab blend numbers. Written by tools/test-flavour.mjs --write-blend.\n' +
		'# Both sides must give these to within 1 in each 8-bit channel and 0.0005 in settings.\n' +
		'# "mix A B t = C": colour A blended to colour B by t in OKLab, back to sRGB.\n' +
		'# "flavour": the two codes on the next two lines blended by t, as the six slots the shader draws.\n';
	for( const [ a, b, t ] of blendCases ) out += blendLine( a, b, t ) + '\n';
	for( const [ a, b, t ] of flavourBlends ) out += `a: ${a}\nb: ${b}\n` + flavourLine( a, b, t ) + '\n';
	fs.writeFileSync( blendFile, out );
	console.log( 'wrote', blendFile );
}

// Compare within tolerance, so the file is a check on both sides, not just a copy of this one.
function hexClose( x, y ) {
	for( let i = 0; i < 6; i += 2 ) if( Math.abs( parseInt( x.substr( i, 2 ), 16 ) - parseInt( y.substr( i, 2 ), 16 ) ) > 1 ) return false;
	return true;
}
const blendLines = fs.readFileSync( blendFile, 'utf8' ).split( '\n' );
let fa = null, fb = null;
blendLines.forEach( ( line, i ) => {
	let m;
	if( ( m = line.match( /^mix (\w{6}) (\w{6}) ([\d.]+) = (\w{6})$/ ) ) ) {
		const got = F.labToHex( F.mixLab( F.hexToLab( m[ 1 ] ), F.hexToLab( m[ 2 ] ), +m[ 3 ] ) );
		check( `blend-tests.txt line ${i + 1}`, hexClose( got, m[ 4 ] ) ? m[ 4 ] : got, m[ 4 ] );
	} else if( line.startsWith( 'a: ' ) ) fa = line.slice( 3 );
	else if( line.startsWith( 'b: ' ) ) fb = line.slice( 3 );
	else if( ( m = line.match( /^flavour ([\d.]+) = (.*) soft ([\d.]+) grain ([\d.]+) move ([\d.]+)$/ ) ) ) {
		const l = F.blendLooks( F.look( F.parse( fa ).flavour ), F.look( F.parse( fb ).flavour ), +m[ 1 ] );
		const got = l.lab.map( F.labToHex );
		const want = m[ 2 ].split( ' ' );
		const okCols = got.every( ( g, k ) => hexClose( g, want[ k ] ) );
		const okSet = Math.abs( l.soft - m[ 3 ] ) < 5e-4 && Math.abs( l.grain - m[ 4 ] ) < 5e-4 && Math.abs( l.move - m[ 5 ] ) < 5e-4;
		check( `blend-tests.txt line ${i + 1}`, okCols && okSet ? 'match' : got.join( ' ' ), 'match' );
	}
} );

// Optional cross-check: codes the C++ side wrote must read here and write back the same.
const cross = process.env.SOFTSERVE_CROSS;
if( cross && fs.existsSync( cross ) ) {
	for( const line of fs.readFileSync( cross, 'utf8' ).split( '\n' ).filter( Boolean ) ) {
		const r = F.parse( line );
		check( 'written by C++: ' + line, r.ok ? F.write( r.flavour ) : 'err: ' + r.error, line );
	}
}
if( process.env.SOFTSERVE_WRITE ) {
	fs.writeFileSync( process.env.SOFTSERVE_WRITE, cases.filter( c => c.ok !== undefined ).map( c => F.write( F.parse( c.input ).flavour ) ).join( '\n' ) + '\n' );
}

for( const f of failures ) console.log( 'FAIL ' + f );
console.log( `JavaScript flavour tests: ${pass} passed, ${failures.length} failed` );
process.exit( failures.length ? 1 : 0 );
