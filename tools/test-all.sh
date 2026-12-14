#!/bin/sh
# Every check that runs without a Mac, in one go:
#   the built files are up to date, both flavour readers pass the shared tests,
#   and a code written by each side loads on the other.
#   sh tools/test-all.sh
set -e
cd "$(dirname "$0")/.."
T="${TMPDIR:-/tmp}/softserve-cross"
mkdir -p "$T"
node tools/build.mjs --check
SOFTSERVE_WRITE="$T/js.txt" node tools/test-flavour.mjs
SOFTSERVE_WRITE="$T/cpp.txt" SOFTSERVE_CROSS="$T/js.txt" sh plugin/test.sh
SOFTSERVE_CROSS="$T/cpp.txt" node tools/test-flavour.mjs
echo "All checks passed."
