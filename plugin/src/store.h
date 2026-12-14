// Soft Serve - flavour files on disk.
// The Flavours folder sits next to the plugin:
//   .../Extra Effects/Soft Serve/SoftServe.bundle   (Mac)
//   .../Extra Effects/Soft Serve/Flavours/*.txt
// Each .txt file there is a tub. "Keep this one" writes to My Flavours.txt
// (then My Flavours 2.txt and so on, 8 to a tub).
// No network, ever. Only plain files in that one folder.
#pragma once
#include "flavour.h"
#include <string>
#include <vector>

namespace ss
{
struct TubEntry
{
	Tub tub;
	std::string file;// empty for a built-in tub
};

// Where the Flavours folder is (or would be). Empty if the plugin cannot tell where it lives.
std::string FlavoursFolder();

// Built-in tubs first, then every .txt in the Flavours folder, sorted by file name.
// Files with no good flavours are left out. Problems are added to `log`.
std::vector< TubEntry > LoadTubs( std::vector< std::string >& log );

// Appends one flavour to the My Flavours tubs. Returns the file written, or empty
// and a reason in `error`.
std::string KeepFlavour( const Flavour& f, std::string& error );

// "Kept 1", "Kept 2" ... the first name not already used in the My Flavours files.
std::string NextKeptName();
}// namespace ss
