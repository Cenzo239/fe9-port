#!/bin/zsh
# Builds "Path of Radiance.app" from the game binary (docs/port/P7_APP.md).
#
#   tools/macos/make_app.sh [-o OUTPUT_DIR] [-b FE9_HOST]
#     -o  where the app goes (default <checkout>/dist)
#     -b  game binary (default <checkout>/build/port-gfx/fe9_host, the Aurora build:
#         tools/port/host_build.sh --aurora <Aurora checkout>)
#
# The bundle holds no game data: on its first start the app asks for your own disc image (.iso)
# or extracted disc (port/dol-extra/app_mac.cpp) and keeps everything it writes in
# ~/Library/Application Support/FE9Port (settings.ini, input.ini, card_a/, fe9.log).
#   Contents/MacOS/fe9_host            the game
#   Contents/Frameworks/*.dylib        Homebrew libraries (SDL3, libpng, ...), see bundle_dylibs.py
#   Contents/Resources/AppIcon.icns    original icon drawn by make_icon.py
#
# Note: the game binary contains tables generated from YOUR main.dol at build time. The app is
# for your own use: do not share it.
set -euo pipefail

HERE="${0:A:h}"
ROOT="${HERE:h:h}"
OUT="$ROOT/dist"
BIN="$ROOT/build/port-gfx/fe9_host"
while getopts "o:b:" opt; do
  case $opt in
    o) OUT="${OPTARG:A}" ;;
    b) BIN="${OPTARG:A}" ;;
    *) sed -n '2,18p' "$0" >&2; exit 2 ;;
  esac
done

NAME="Path of Radiance"
APP="$OUT/$NAME.app"
BUNDLE_ID="local.fe9port.pathofradiance"

[[ -x "$BIN" ]] || { echo "error: no game binary at $BIN (tools/port/host_build.sh --aurora DIR)" >&2; exit 1; }
otool -L "$BIN" | grep -q libSDL3 || { echo "error: $BIN is not the Aurora (window) build" >&2; exit 1; }
# a failed rebuild leaves the previous binary in place: say so when it predates the checkout's
# last commit or its last host build log (an app from an old build is easy to miss otherwise)
LAST_COMMIT=$(git -C "$ROOT" log -1 --format=%ct 2>/dev/null || echo 0)
BIN_TIME=$(stat -f %m "$BIN")
if (( BIN_TIME < LAST_COMMIT )); then
  echo "warning: $BIN is older than the last commit ($(date -r $LAST_COMMIT '+%F %T')): rebuild first?" >&2
fi
LOG="${BIN:h}/qb.log"
if [[ -f "$LOG" ]] && (( $(stat -f %m "$LOG") > BIN_TIME )) && grep -q "FAILED" "$LOG"; then
  echo "warning: the last build after this binary failed ($LOG): the app gets the old binary" >&2
fi

mkdir -p "$OUT"
TMP="$(mktemp -d "$OUT/.por-app-build.XXXXXX")"
trap 'rm -rf "$TMP"' EXIT
B="$TMP/$NAME.app/Contents"
mkdir -p "$B/MacOS" "$B/Resources" "$B/Frameworks"

# --- binary + libraries ---------------------------------------------------------------------
cp "$BIN" "$B/MacOS/fe9_host"
chmod 755 "$B/MacOS/fe9_host"
/usr/bin/python3 -I "$HERE/bundle_dylibs.py" "$B" "$B/MacOS/fe9_host" | sed 's/^/  /'
cp "$ROOT/LICENSE" "$B/Resources/LICENSE.txt"
cp "$HERE/THIRD_PARTY.txt" "$B/Resources/THIRD_PARTY.txt"

# --- icon (pure Python, make_icon.py) -------------------------------------------------------
ICONSET="$TMP/AppIcon.iconset"
mkdir -p "$ICONSET"
# FE9_APP_ICON=<square PNG, 1024 px> replaces the drawn icon in a local build (the image is
# never part of the repository).
if [ -n "${FE9_APP_ICON:-}" ]; then
  [ -f "$FE9_APP_ICON" ] || { echo "FE9_APP_ICON: no such file: $FE9_APP_ICON" >&2; exit 1; }
  cp "$FE9_APP_ICON" "$TMP/AppIcon.png"
else
  /usr/bin/python3 -I "$HERE/make_icon.py" "$TMP/AppIcon.png"
fi
for s in 16 32 128 256 512; do
  sips -z $s $s "$TMP/AppIcon.png" --out "$ICONSET/icon_${s}x${s}.png" >/dev/null
  sips -z $((s * 2)) $((s * 2)) "$TMP/AppIcon.png" --out "$ICONSET/icon_${s}x${s}@2x.png" >/dev/null
done
iconutil -c icns "$ICONSET" -o "$B/Resources/AppIcon.icns"

# --- Info.plist -----------------------------------------------------------------------------
VERSION="$(git -C "$ROOT" rev-parse --short HEAD 2>/dev/null || echo dev)"
cat > "$B/Info.plist" <<EOF
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
  <key>CFBundleName</key><string>$NAME</string>
  <key>CFBundleDisplayName</key><string>Fire Emblem: Path of Radiance</string>
  <key>CFBundleIdentifier</key><string>$BUNDLE_ID</string>
  <key>CFBundleExecutable</key><string>fe9_host</string>
  <key>CFBundleIconFile</key><string>AppIcon</string>
  <key>CFBundlePackageType</key><string>APPL</string>
  <key>CFBundleShortVersionString</key><string>0.1</string>
  <key>CFBundleVersion</key><string>$VERSION</string>
  <key>CFBundleInfoDictionaryVersion</key><string>6.0</string>
  <key>LSApplicationCategoryType</key><string>public.app-category.role-playing-games</string>
  <key>LSMinimumSystemVersion</key><string>13.0</string>
  <key>NSHighResolutionCapable</key><true/>
  <key>GCSupportsControllerUserInteraction</key><true/>
  <key>NSSupportsAutomaticGraphicsSwitching</key><true/>
</dict>
</plist>
EOF

# --- sign (ad hoc) + install ----------------------------------------------------------------
for l in "$B/Frameworks"/*(N); do /usr/bin/codesign --force --sign - "$l" 2>/dev/null; done
/usr/bin/codesign --force --sign - --identifier "$BUNDLE_ID" "$TMP/$NAME.app" 2>/dev/null
/usr/bin/codesign --verify --strict "$TMP/$NAME.app"
[[ "$APP" == */"$NAME.app" ]] || { echo "error: refusing to replace $APP" >&2; exit 1; }
rm -rf "$APP"
mv "$TMP/$NAME.app" "$APP"
echo "built: $APP ($(du -sh "$APP" | cut -f1), version $VERSION)"
echo "user data: ~/Library/Application Support/FE9Port (the first start asks for your disc)"
