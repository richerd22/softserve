#!/bin/bash
# Builds Soft Serve for the Mac (universal arm64 + x86_64). Needs only the Xcode command line tools.
#
#   plugin/build-mac.sh                  build/Soft Serve/            the plugin folder (bundle + Flavors)
#                                        build/Soft Serve.app         the installer (carries the folder)
#   plugin/build-mac.sh app              only re-assemble and re-sign the app from the existing plugin folder
#   plugin/build-mac.sh install          also copy the plugin folder into Arena's Extra Effects (quit Resolume first)
#   plugin/build-mac.sh install avenue   same, for Avenue
#   plugin/build-mac.sh probe            build/probe/A and build/probe/B: the throwaway probe (see probe/PROBE.md)
#   plugin/build-mac.sh probe install    also copy probe A into Arena's Extra Effects
#   plugin/build-mac.sh linux            build/SoftServe.so and build/host, for the checks in tools/ (Linux only)
#
# Set SIGN_ID="Developer ID Application: Name (TEAMID)" to sign for distribution
# (default is an ad-hoc signature, which only works on the Mac that built it).
# Nothing here signs with a real identity unless you set SIGN_ID yourself.
set -euo pipefail
cd "$(dirname "$0")/.."

VERSION=1.0.0
OUT="build/Soft Serve"
B="$OUT/SoftServe.bundle"
SRC=(plugin/sdk.cpp plugin/src/flavor.cpp plugin/src/engine.cpp plugin/src/store.cpp plugin/src/SoftServe.cpp)

CXXFLAGS=(-std=c++17 -O2 -arch arm64 -arch x86_64 -mmacosx-version-min=11.0 -Iplugin/ffgl
          -DGL_SILENCE_DEPRECATION -Wall -Wno-unused-variable -Wno-deprecated-declarations)
FRAMEWORKS=(-framework OpenGL -framework Carbon -framework CoreFoundation)
# Export exactly what the host looks up: plugMain (without it the plugin never loads) and
# SetLogCallback (without it nothing reaches Resolume's log). Everything else stays private.
# Not -fvisibility=hidden: on the Mac FFGL.h gives these no export attribute, so it would hide them.
EXPORTS=(-Wl,-exported_symbol,_plugMain -Wl,-exported_symbol,_SetLogCallback)

plist() {  # plist <file> <executable> <identifier> <package type> [extra xml]
  cat > "$1" <<PLIST
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
	<key>CFBundleExecutable</key><string>$2</string>
	<key>CFBundleIdentifier</key><string>$3</string>
	<key>CFBundleName</key><string>$2</string>
	<key>CFBundlePackageType</key><string>$4</string>
	<key>CFBundleShortVersionString</key><string>$VERSION</string>
	<key>CFBundleVersion</key><string>$VERSION</string>
	<key>LSMinimumSystemVersion</key><string>11.0</string>
	${5:-}
</dict>
</plist>
PLIST
}

sign() { # sign <path>
  if [ -n "${SIGN_ID:-}" ]; then codesign --force --options runtime --timestamp --sign "$SIGN_ID" "$1"
  else codesign --force --sign - "$1"; fi
}

check_generated() {
  # The shader and the built-in tubs are compiled in from files made by tools/build.mjs.
  if command -v node >/dev/null; then node tools/build.mjs --check || { echo "Run: node tools/build.mjs"; exit 1; }; fi
}

# bundle <dir> <executable name> <identifier> <sources...>
bundle() {
  local dir="$1" exe="$2" id="$3"; shift 3
  mkdir -p "$dir/Contents/MacOS"
  clang++ -bundle "${CXXFLAGS[@]}" ${EXTRA_FLAGS[@]+"${EXTRA_FLAGS[@]}"} "${FRAMEWORKS[@]}" "${EXPORTS[@]}" -o "$dir/Contents/MacOS/$exe" "$@"
  plist "$dir/Contents/Info.plist" "$exe" "$id" BNDL
  sign "$dir"
}

where() { # where [avenue] -> the Extra Effects folder
  local app="Resolume Arena"; [ "${1:-}" = "avenue" ] && app="Resolume Avenue"
  echo "$HOME/Documents/$app/Extra Effects"
}

quit_first() {
  if pgrep -xq Arena || pgrep -xq Avenue; then echo "Quit Resolume first."; exit 1; fi
}

build_plugin_folder() {
  check_generated
  rm -rf "$OUT"
  bundle "$B" SoftServe fyi.cold.ffgl.SoftServe "${SRC[@]}"
  mkdir -p "$OUT/Flavors"
  cp plugin/ffgl/LICENSE.md "$OUT/FFGL license.md"   # FFGL is BSD: binaries carry its notice
  echo "Built $OUT"
}

APPDIR="build/Soft Serve.app"
build_app() {   # the installer, with the plugin folder inside it
  rm -rf "$APPDIR"
  mkdir -p "$APPDIR/Contents/MacOS" "$APPDIR/Contents/Resources"
  clang -fobjc-arc -O2 -arch arm64 -arch x86_64 -mmacosx-version-min=11.0 -Wall -framework Cocoa \
    -o "$APPDIR/Contents/MacOS/Soft Serve" installer/App.m
  ICON=""
  if [ -f installer/AppIcon.icns ]; then
    cp installer/AppIcon.icns "$APPDIR/Contents/Resources/AppIcon.icns"
    ICON="<key>CFBundleIconFile</key><string>AppIcon</string>"
  fi
  ditto "$OUT" "$APPDIR/Contents/Resources/Soft Serve"
  plist "$APPDIR/Contents/Info.plist" "Soft Serve" fyi.cold.softserve.app APPL \
        "$ICON<key>NSHighResolutionCapable</key><true/><key>NSDocumentsFolderUsageDescription</key><string>Soft Serve installs its plugin into the Resolume folder in Documents.</string>"
  sign "$APPDIR"
  echo "Built $APPDIR"
}

case "${1:-}" in
  app) build_app ;;
  linux)
    mkdir -p build
    c++ -std=c++17 -O2 -fPIC -shared -Wall -Wno-unused-variable -Iplugin/ffgl -o build/SoftServe.so "${SRC[@]}" -lGLEW -lGL
    c++ -std=c++17 -O1 -o build/host tools/host/host.cpp -lEGL -lGLEW -lGL -lpng -ldl
    echo "Built build/SoftServe.so and build/host"
    ;;
  probe)
    rm -rf build/probe
    EXTRA_FLAGS=()
    bundle "build/probe/A/SSProbe.bundle" SSProbe fyi.cold.ffgl.SSProbe plugin/sdk.cpp probe/Probe.cpp
    EXTRA_FLAGS=(-DPROBE_B)
    bundle "build/probe/B/SSProbe.bundle" SSProbe fyi.cold.ffgl.SSProbe plugin/sdk.cpp probe/Probe.cpp
    echo "Built build/probe/A and build/probe/B"
    if [ "${2:-}" = "install" ]; then
      quit_first
      DEST="$(where "${3:-}")/SS Probe"
      mkdir -p "$DEST"
      ditto build/probe/A "$DEST"
      echo "Installed probe A to $DEST"
    fi
    ;;
  ""|install)
    build_plugin_folder
    build_app
    if [ "${1:-}" = "install" ]; then
      quit_first
      DEST="$(where "${2:-}")/Soft Serve"
      mkdir -p "$DEST"
      ditto "$OUT" "$DEST"     # replaces the program, leaves your own flavor files alone
      echo "Installed to $DEST"
    fi
    ;;
  *) echo "usage: plugin/build-mac.sh [app | install [avenue] | probe [install [avenue]] | linux]"; exit 2 ;;
esac
