// Soft Serve - flavor files on disk.
// The Flavors folder sits next to the plugin:
//   .../Extra Effects/Soft Serve/SoftServe.bundle   (Mac)
//   .../Extra Effects/Soft Serve/Flavors/*.txt
// Each .txt file there is a tub. "Keep this one" writes to My Flavors.txt
// (then My Flavors 2.txt and so on, 8 to a tub).
// No network, ever. Only plain files in that one folder.
#pragma once
#include "flavor.h"
#include <string>
#include <vector>

namespace ss
{
struct TubEntry
{
	Tub tub;
	std::string file;// empty for a built-in tub
};

// Where the Flavors folder is (or would be). Empty if the plugin cannot tell where it lives.
std::string FlavorsFolder();

// Built-in tubs first, then every .txt in the Flavors folder, sorted by file name.
// Files with no good flavors are left out. Problems are added to `log`.
std::vector< TubEntry > LoadTubs( std::vector< std::string >& log );

// Appends one flavor to the My Flavors tubs. Returns the file written, or empty
// and a reason in `error`.
std::string KeepFlavor( const Flavor& f, std::string& error );

// "Kept 1", "Kept 2" ... the first name not already used in the My Flavors files.
std::string NextKeptName();
}// namespace ss
