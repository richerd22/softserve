#!/bin/sh
# Builds and runs the C++ flavour tests. Needs only a C++17 compiler.
#   sh plugin/test.sh
set -e
cd "$(dirname "$0")/.."
OUT="${TMPDIR:-/tmp}/softserve-test-flavour"
c++ -std=c++17 -O1 -Wall -Wextra -o "$OUT" plugin/tests/test_flavour.cpp plugin/src/flavour.cpp
"$OUT" .
