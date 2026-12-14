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
# The plugin itself, on Linux, if the GL libraries are here (see tools/host/host.cpp).
if [ "$(uname)" = Linux ] && [ -f /usr/include/EGL/egl.h ] && [ -f /usr/include/GL/glew.h ]; then
	plugin/build-mac.sh linux >/dev/null 2>&1 || { echo "plugin build failed - run plugin/build-mac.sh linux"; exit 1; }
	F="$T/flavours"; rm -rf "$F"; mkdir -p "$F"
	OUT=$(SOFTSERVE_FLAVOURS="$F" build/host build/SoftServe.so run 160 90 \
		"frames 2;display 0;text 7=softserve1 / Check / 112233 445566 778899 aabbcc;frames 1;display 0;event 8;elements 5" 2>&1)
	echo "$OUT" | grep -q "display 0: Vanilla Bean" || { echo "$OUT"; echo "plugin: first flavour wrong"; exit 1; }
	echo "$OUT" | grep -q "display 0: Check" || { echo "$OUT"; echo "plugin: paste did not load"; exit 1; }
	echo "$OUT" | grep -q "\[My Flavours\]" || { echo "$OUT"; echo "plugin: keep did not make a tub"; exit 1; }
	grep -q "softserve1 / Kept 1 / 112233 445566 778899 AABBCC" "$F/My Flavours.txt" || { echo "plugin: kept file wrong"; exit 1; }
	echo "Plugin in the test host: paste, keep and the tub list work."
	if node -e "require('playwright')" 2>/dev/null || [ -d /opt/pw-browsers ]; then
		node tools/compare-plugin.mjs 777 0.5
	fi
else
	echo "Plugin host check skipped (needs Linux with EGL and GLEW headers)."
fi
if node -e "require('playwright')" 2>/dev/null || [ -d /opt/pw-browsers ]; then node tools/check-site.mjs; fi
echo "All checks passed."
