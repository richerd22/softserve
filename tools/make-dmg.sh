#!/bin/bash
# Makes build/SoftServe.dmg: a window with Soft Serve.app, an arrow, and an Applications shortcut.
#   tools/make-dmg.sh                     from the current build/Soft Serve.app (tools/release.sh calls this)
# Set SIGN_ID to sign the DMG (tools/release.sh then notarizes and staples it).
# The layout is set by Finder over AppleScript; if macOS refuses that, the DMG still works, unarranged.
set -euo pipefail
cd "$(dirname "$0")/.."

APP="build/Soft Serve.app"
DMG="build/SoftServe.dmg"
VOL="Soft Serve"
[ -d "$APP" ] || { echo "No $APP - build it first"; exit 1; }

STAGE="$(mktemp -d)"; RW="$(mktemp -u).dmg"
trap 'rm -rf "$STAGE" "$RW"' EXIT
ditto "$APP" "$STAGE/Soft Serve.app"
ln -s /Applications "$STAGE/Applications"
mkdir "$STAGE/.background"
swift tools/dmg-background.swift "$STAGE/.background/bg1.png" 1
swift tools/dmg-background.swift "$STAGE/.background/bg2.png" 2
tiffutil -cathidpicheck "$STAGE/.background/bg1.png" "$STAGE/.background/bg2.png" -out "$STAGE/.background/background.tiff" >/dev/null
rm "$STAGE/.background/bg1.png" "$STAGE/.background/bg2.png"

# A detached volume of the same name would get mounted as "Soft Serve 1"; refuse instead of guessing.
[ -d "/Volumes/$VOL" ] && { echo "/Volumes/$VOL is already mounted - eject it first"; exit 1; }
hdiutil create -quiet -srcfolder "$STAGE" -volname "$VOL" -fs HFS+ -format UDRW -ov "$RW"
DEV="$(hdiutil attach -readwrite -noverify -noautoopen "$RW" | awk '/Apple_HFS/{print $1}')"

osascript <<APPLESCRIPT || echo "note: Finder layout skipped (macOS refused); the DMG works unarranged"
tell application "Finder"
  tell disk "$VOL"
    open
    set current view of container window to icon view
    set toolbar visible of container window to false
    set statusbar visible of container window to false
    set the bounds of container window to {200, 120, 840, 548}
    set opts to the icon view options of container window
    set arrangement of opts to not arranged
    set icon size of opts to 112
    set text size of opts to 13
    set background picture of opts to file ".background:background.tiff"
    set position of item "Soft Serve.app" of container window to {160, 190}
    set position of item "Applications" of container window to {480, 190}
    update without registering applications
    delay 1
    close
  end tell
end tell
APPLESCRIPT

sync
hdiutil detach -quiet "$DEV" || hdiutil detach -force -quiet "$DEV"
rm -f "$DMG"
hdiutil convert -quiet "$RW" -format UDZO -imagekey zlib-level=9 -o "$DMG"
if [ -n "${SIGN_ID:-}" ]; then codesign --force --timestamp --sign "$SIGN_ID" "$DMG"; fi
echo "Built $DMG"
