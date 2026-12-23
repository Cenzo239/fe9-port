#!/bin/zsh
# Builds "Path of Radiance.app" from the game binary (docs/port/P7_APP.md).
#
#   tools/macos/make_app.sh [-r] [-o OUTPUT_DIR] [-b FE9_HOST]
#     -o  where the app goes (default <checkout>/dist)
#     -b  game binary (default <checkout>/build/port-gfx/fe9_host, the Aurora build:
#         tools/port/host_build.sh --aurora <Aurora checkout>)
#     -r  release (docs/port/RELEASE.md): refuses a build with embedded game data, bundles the
#         mod builder (Python + Pillow + numpy, the scripts, pre-rendered button glyphs), runs
#         check_release.py on the whole app and makes dist/fepor-macOS-arm64.dmg.
#         Inputs (environment):
#           FE9_RELEASE_PYTHON  python-build-standalone "install_only" CPython 3.11, aarch64-apple-
#                               darwin: an unpacked folder or the .tar.gz; unset: the pinned
#                               archive below is downloaded and its SHA-256 checked
#           FE9_RELEASE_SITE    a site-packages with Pillow and numpy for that Python (cp311 arm64
#                               wheels); unset: pip installs the pinned versions
#           FE9_RELEASE_GLYPHS  pre-rendered glyphs (tools/mods/button_icons/prerender_glyphs.py),
#                               or FE9_RELEASE_KENNEY = the Kenney Input Prompts folder to render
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
RELEASE=0
# pinned mod-builder Python (python-build-standalone) and packages, used when FE9_RELEASE_PYTHON /
# FE9_RELEASE_SITE are not given
PBS_URL="https://github.com/astral-sh/python-build-standalone/releases/download/20260901/cpython-3.11.16+20260901-aarch64-apple-darwin-install_only.tar.gz"
PBS_SHA256="${PBS_SHA256:-50424fa409e8ae84b82a3052522f64695b47dff2158b70bb7358e0ebd6c085c9}"   # SHA256SUMS of release 20260901
PIP_PKGS=(pillow==13.0.0 numpy==2.4.6)
while getopts "o:b:r" opt; do
  case $opt in
    r) RELEASE=1 ;;
    o) OUT="${OPTARG:A}" ;;
    b) BIN="${OPTARG:A}" ;;
    *) sed -n '2,32p' "$0" >&2; exit 2 ;;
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

if (( RELEASE )); then
  # a release holds no game data: the build must read it from the player's disc
  STAMP="${BIN:h}/hostgen/data_mode.txt"
  [[ -f "$STAMP" && "$(cat "$STAMP")" == disc ]] || {
    echo "error: $BIN is not a data-from-disc build ($STAMP; build without FE9_DATA_EMBED)" >&2; exit 1; }
  [[ -n "$(nm "$BIN" | grep ' _fe9_dol_ops$')" ]] || { echo "error: $BIN has no data-from-disc ops" >&2; exit 1; }
  [[ -z "${FE9_APP_ICON:-}" ]] || { echo "error: FE9_APP_ICON is for local builds only" >&2; exit 1; }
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
# release: no debug map (it names every object file with the build machine's folders); the
# symbol table stays for dladdr and the crash dialog
(( RELEASE )) && /usr/bin/strip -S "$B/MacOS/fe9_host"
cp "$ROOT/LICENSE" "$B/Resources/LICENSE.txt"
cp "$HERE/THIRD_PARTY.txt" "$B/Resources/THIRD_PARTY.txt"

# --- release: the mod builder (docs/port/RELEASE.md) ------------------------------------------
if (( RELEASE )); then
  MB="$B/Resources/modbuilder"
  mkdir -p "$MB/tools/mods/battle_models" "$MB/tools/mods/button_icons/glyphs" "$MB/tools/formats"
  # Python
  PYSRC="${FE9_RELEASE_PYTHON:-}"
  if [[ -z "$PYSRC" ]]; then
    [[ -n "$PBS_SHA256" ]] || { echo "error: set FE9_RELEASE_PYTHON, or PBS_SHA256 for $PBS_URL" >&2; exit 1; }
    PYSRC="$TMP/python.tar.gz"
    curl -fsSL -o "$PYSRC" "$PBS_URL"
    [[ "$(shasum -a 256 "$PYSRC" | cut -d' ' -f1)" == "$PBS_SHA256" ]] || { echo "error: SHA-256 of $PBS_URL differs" >&2; exit 1; }
  fi
  if [[ -f "$PYSRC" ]]; then
    tar -xzf "$PYSRC" -C "$MB"          # install_only: python/
  else
    ditto "$PYSRC" "$MB/python"
  fi
  PYB="$MB/python/bin/python3"
  [[ -x "$PYB" ]] && PYTHONDONTWRITEBYTECODE=1 "$PYB" -I -c 'import sys; assert sys.version_info[:2] == (3, 11)' ||
    { echo "error: no CPython 3.11 at $PYB" >&2; exit 1; }
  rm -rf "$MB/python/include" "$MB/python/share" "$MB/python/lib/pkgconfig" "$MB/python/lib/itcl"* "$MB/python/lib/tcl"* "$MB/python/lib/tk"* \
         "$MB/python/lib"/lib{tcl,tk}*.dylib(N) "$MB/python/lib"/libtcl9tk*.dylib(N)
  PYLIB="$MB/python/lib/python3.11"
  rm -rf "$PYLIB/test" "$PYLIB/idlelib" "$PYLIB/tkinter" "$PYLIB/turtledemo" "$PYLIB/lib2to3" "$PYLIB/ensurepip" \
         "$PYLIB"/lib-dynload/_tkinter* "$PYLIB"/config-3.11-darwin
  SITE="$PYLIB/site-packages"
  if [[ -n "${FE9_RELEASE_SITE:-}" ]]; then
    for f in "$FE9_RELEASE_SITE"/{PIL,numpy,numpy.libs,pillow-*.dist-info,numpy-*.dist-info}(N); do
      ditto "$f" "$SITE/${f:t}"
    done
  else
    "$PYB" -m pip install --disable-pip-version-check --no-cache-dir --only-binary=:all: --target "$SITE" "${PIP_PKGS[@]}"
  fi
  rm -rf "$SITE"/pip "$SITE"/pip-*.dist-info "$SITE"/bin   # bin/: console scripts with this machine's path
  find "$MB/python" -name __pycache__ -type d -prune -exec rm -rf {} +
  PYTHONDONTWRITEBYTECODE=1 "$PYB" -I -c 'import PIL.Image, numpy; print("  mod builder Python:", __import__("sys").version.split()[0], "Pillow", PIL.__version__, "numpy", numpy.__version__)'
  # scripts (only what tools/mods/build_all.py runs) and the updater (docs/port/UPDATE.md)
  cp "$ROOT"/tools/mods/{build_all,gcdisc,font_build,font_trace,pack_replace,texkeys,decode_tpls,app_update}.py "$MB/tools/mods/"
  cp "$ROOT/tools/mods/mod_versions.tsv" "$MB/tools/mods/"
  cp "$ROOT"/tools/mods/battle_models/*.py "$MB/tools/mods/battle_models/"
  cp "$ROOT"/tools/mods/button_icons/{build_button_icons.py,mapping.tsv,styles.tsv,LICENSE.txt} "$MB/tools/mods/button_icons/"
  cp "$ROOT"/tools/mods/button_icons/glyphs/*.svg "$MB/tools/mods/button_icons/glyphs/"
  cp "$ROOT"/tools/formats/*.py "$ROOT/tools/formats/lz10_fast.c" "$MB/tools/formats/"
  # -install_name / -S: no folder of this machine in the helpers (ctypes loads them by path)
  cc -O2 -shared -Wl,-S -Wl,-install_name,@loader_path/liblz10.dylib -o "$MB/tools/formats/liblz10.dylib" "$ROOT/tools/formats/lz10_fast.c"
  # texkeys.py's XXH64 helper, prebuilt (else it falls back to slower pure Python)
  AUR="$(sed -n 's/^FE9_AURORA_DIR:PATH=//p' "${BIN:h}/CMakeCache.txt" 2>/dev/null)"
  XXH="$(find "${BIN:h}/_deps" ${AUR:+"$AUR/build/_deps"} -maxdepth 2 -name xxhash.h 2>/dev/null | head -1)"
  if [[ -n "$XXH" ]]; then
    printf '#define XXH_INLINE_ALL\n#include "xxhash.h"\nunsigned long long fe9_xxh64(const void* p, unsigned long n) { return XXH64(p, n, 0); }\n' > "$TMP/xxh64.c"
    cc -O2 -shared -Wl,-S -Wl,-install_name,@loader_path/libxxh64.dylib -I "${XXH:h}" -o "$MB/tools/mods/libxxh64.dylib" "$TMP/xxh64.c"
  else
    echo "  note: no xxhash.h found, the mod builder hashes textures in pure Python"
  fi
  # pre-rendered button glyphs (Kenney Input Prompts, CC0)
  if [[ -n "${FE9_RELEASE_GLYPHS:-}" ]]; then
    ditto "$FE9_RELEASE_GLYPHS" "$MB/glyphs"
  elif [[ -n "${FE9_RELEASE_KENNEY:-}" ]]; then
    /usr/bin/python3 -I "$ROOT/tools/mods/button_icons/prerender_glyphs.py" --kenney "$FE9_RELEASE_KENNEY" --out "$MB/glyphs" >/dev/null 2>&1 ||
      PYTHONDONTWRITEBYTECODE=1 "$PYB" -I "$ROOT/tools/mods/button_icons/prerender_glyphs.py" --kenney "$FE9_RELEASE_KENNEY" --out "$MB/glyphs"
  else
    echo "error: set FE9_RELEASE_GLYPHS or FE9_RELEASE_KENNEY" >&2; exit 1
  fi
  [[ -f "$MB/glyphs/LICENSE.txt" ]] || { echo "error: no Kenney license in the glyphs" >&2; exit 1; }
  # bytecode written by any Python run above holds the build folder: the player's Python writes its own
  find "$MB" -name __pycache__ -type d -prune -exec rm -rf {} +
fi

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
SHORT_VERSION="$(<"$ROOT/port/version.txt")"   # the version Finder shows (the release's number)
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
  <key>CFBundleShortVersionString</key><string>$SHORT_VERSION</string>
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
if (( RELEASE )); then   # the mod builder's Mach-O files (python, extension modules, dylibs)
  find "$B/Resources/modbuilder" -type f \( -perm -u+x -o -name '*.so' -o -name '*.dylib' \) -print0 |
    while IFS= read -r -d '' f; do
      file -b "$f" | grep -q Mach-O && /usr/bin/codesign --force --sign - "$f" 2>/dev/null
    done
fi
/usr/bin/codesign --force --sign - --identifier "$BUNDLE_ID" "$TMP/$NAME.app" 2>/dev/null
/usr/bin/codesign --verify --strict "$TMP/$NAME.app"
[[ "$APP" == */"$NAME.app" ]] || { echo "error: refusing to replace $APP" >&2; exit 1; }
rm -rf "$APP"
mv "$TMP/$NAME.app" "$APP"
echo "built: $APP ($(du -sh "$APP" | cut -f1), version $VERSION)"
if (( RELEASE )); then
  # no bytes of the game in anything that goes out
  ( cd "$ROOT" && /usr/bin/python3 -I tools/port/check_release.py \
      --third-party '/Contents/Frameworks/[^/]+\.dylib$' --third-party '/modbuilder/python/' "$APP" ) ||
    { echo "error: check_release.py found game data in $APP: not packaged" >&2; exit 1; }
  # nor the folders (and user name) of the machine it was built on
  /usr/bin/python3 -I "$ROOT/tools/windows/check_paths.py" "$APP" "$ROOT" "$HOME" ||
    { echo "error: paths of this machine in $APP: not packaged" >&2; exit 1; }
  DMG="$OUT/fepor-macOS-arm64.dmg"
  STAGE="$(mktemp -d "$OUT/.por-dmg.XXXXXX")"
  ditto "$APP" "$STAGE/$NAME.app"
  ln -s /Applications "$STAGE/Applications"
  rm -f "$DMG"
  hdiutil create -quiet -volname "Path of Radiance" -srcfolder "$STAGE" -fs HFS+ -format UDZO -ov "$DMG"
  rm -rf "$STAGE"
  echo "dmg: $DMG ($(du -h "$DMG" | cut -f1))"
fi
echo "user data: ~/Library/Application Support/FE9Port (the first start asks for your disc)"
