// Builds everything that is made from the shared sources:
//   proto/softserve-m1.html            the M1 page, one self-contained file
//   site/index.html                    the site, one self-contained file (once site/index.template.html exists)
//   plugin/generated/core_glsl.h       shader/core.glsl as a C++ string
//   plugin/generated/builtin_flavours.h  the tubs compiled into the plugin
// Run after changing shader/core.glsl, site/js/*.js, flavours/ or a template:
//   node tools/build.mjs           build
//   node tools/build.mjs --check   fail if any built file is out of date (used by the tests)
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const root = path.resolve( path.dirname( fileURLToPath( import.meta.url ) ), '..' );
const read = p => fs.readFileSync( path.join( root, p ), 'utf8' );
const check = process.argv.includes( '--check' );
let stale = [];

function out( rel, text ) {
	const file = path.join( root, rel );
	const old = fs.existsSync( file ) ? fs.readFileSync( file, 'utf8' ) : null;
	if( old === text ) return;
	if( check ) { stale.push( rel ); return; }
	fs.mkdirSync( path.dirname( file ), { recursive: true } );
	fs.writeFileSync( file, text );
	console.log( 'wrote', rel );
}

const core = read( 'shader/core.glsl' );
// Built-in tubs: the files in flavours/ whose names start with a number, in order.
const tubFiles = fs.readdirSync( path.join( root, 'flavours' ) ).filter( f => /^\d+ .*\.txt$/.test( f ) ).sort();
const tubs = tubFiles.map( f => ( { file: f.replace( /^\d+ /, '' ).replace( /\.txt$/, '' ), text: read( 'flavours/' + f ) } ) );
const BUILTIN_TUBS = 12;  // how many tubs the plugin carries: all 96 flavours, so a clean install has every one

const js = [ 'site/js/flavour.js', 'site/js/engine.js', 'site/js/gl.js' ].map( read ).join( '\n' );
const safe = s => s.replace( /<\/script/gi, '<\\/script' ).replace( /<!--/g, '<\\!--' );

function page( template, extra = {} ) {
	let html = read( template );
	const subs = { CORE: JSON.stringify( core ), TUBS: JSON.stringify( tubs ), JS: js, ...extra };
	for( const [ k, v ] of Object.entries( subs ) ) html = html.split( `/*@${k}@*/` ).join( safe( v ) );
	if( /\/\*@\w+@\*\//.test( html ) ) throw new Error( template + ' has a placeholder left over' );
	return html;
}

out( 'proto/softserve-m1.html', page( 'proto/m1.template.html' ) );
if( fs.existsSync( path.join( root, 'site/index.template.html' ) ) ) out( 'site/index.html', page( 'site/index.template.html' ) );

// C++: raw string literals, split so no piece is too long for MSVC (16 KB limit per literal).
function cppString( name, text ) {
	const chunks = [];
	for( let i = 0; i < text.length; i += 8000 ) chunks.push( text.slice( i, i + 8000 ) );
	if( text.includes( ')SS"' ) ) throw new Error( 'text contains the raw string delimiter' );
	return `static const char* const ${name}[] = {\n` + chunks.map( c => `R"SS(${c})SS"` ).join( ',\n' ) + `,\nnullptr };\n`;
}
const banner = '// Made by tools/build.mjs - do not edit. Change the source and run: node tools/build.mjs\n#pragma once\n\n';
out( 'plugin/generated/core_glsl.h', banner + cppString( 'kCoreGlsl', core ) );
out( 'plugin/generated/builtin_flavours.h', banner +
	`// ${tubs.slice( 0, BUILTIN_TUBS ).map( t => t.file ).join( ', ' )}\n` +
	'struct BuiltinTub { const char* file; const char* text; };\n' +
	`static const BuiltinTub kBuiltinTubs[] = {\n` +
	tubs.slice( 0, BUILTIN_TUBS ).map( t => `\t{ ${JSON.stringify( t.file )}, R"SS(${t.text})SS" },` ).join( '\n' ) +
	`\n};\nstatic const int kNumBuiltinTubs = ${Math.min( BUILTIN_TUBS, tubs.length )};\n` );

if( check ) {
	if( stale.length ) { console.log( 'Out of date - run node tools/build.mjs:\n  ' + stale.join( '\n  ' ) ); process.exit( 1 ); }
	console.log( 'Built files are up to date.' );
}
