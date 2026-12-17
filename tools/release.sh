#!/bin/bash
# Builds the signed, notarized release files (Mac only). Modelled on Safety Curtain's tools/release.sh.
#   build/SoftServe.dmg          Soft Serve.app, drag to Applications  (what most people download)
#   build/SoftServe-folder.zip   the plugin folder, for installing by hand
#
#   SIGN_ID="Developer ID Application: Your Name (TEAMID)" NOTARY_PROFILE=<keychain profile> tools/release.sh
#
# Nothing here holds a signing identity or an Apple ID: both come from your shell and your keychain.
# Notarization happens three times: the plugin folder, so the copies that end up in
# Extra Effects carry their own ticket; the app that contains them; and the DMG that carries the app.
# This makes files. It does not publish anything.
set -euo pipefail
cd "$(dirname "$0")/.."

: "${SIGN_ID:?Set SIGN_ID to your Developer ID Application identity}"
: "${NOTARY_PROFILE:?Set NOTARY_PROFILE to your notarytool keychain profile}"

notarize() { xcrun notarytool submit "$1" --keychain-profile "$NOTARY_PROFILE" --wait | grep -E "status:|id:" | tail -2; }
staple()   { xcrun stapler staple "$1" >/dev/null && echo "stapled $(basename "$1")" || echo "note: could not staple $1"; }

sh tools/test-all.sh
plugin/build-mac.sh
OUT="build/Soft Serve"
APP="build/Soft Serve.app"

# 1. the plugin folder
ditto -c -k --keepParent "$OUT" build/upload-folder.zip
notarize build/upload-folder.zip
staple "$OUT/SoftServe.bundle"
ditto -c -k --keepParent "$OUT" build/SoftServe-folder.zip

# 2. the app, rebuilt around the stapled folder
plugin/build-mac.sh app
ditto -c -k --keepParent "$APP" build/upload-app.zip
notarize build/upload-app.zip
staple "$APP"
rm -f build/SoftServe.zip    # 1.0 shipped a zip; the DMG replaces it

# 3. the DMG around the stapled app
tools/make-dmg.sh
notarize build/SoftServe.dmg
staple build/SoftServe.dmg

codesign --verify --deep --strict "$APP"
spctl --assess --type execute -v "$APP"
spctl --assess --type open --context context:primary-signature -v build/SoftServe.dmg
echo "Release files ready: build/SoftServe.dmg and build/SoftServe-folder.zip"
echo "Publishing a release is a separate step, and it waits for stop G."
