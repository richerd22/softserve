#!/bin/sh
# Builds and runs the C++ flavor tests. Needs only a C++17 compiler.
#   sh plugin/test.sh
set -e
cd "$(dirname "$0")/.."
OUT="${TMPDIR:-/tmp}/softserve-test-flavor"
c++ -std=c++17 -O1 -Wall -Wextra -o "$OUT" plugin/tests/test_flavor.cpp plugin/src/flavor.cpp
"$OUT" .
