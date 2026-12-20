#!/usr/bin/env bash
# Puts the built game into a self-contained folder and, with --appimage, one AppImage file
# (docs/port/LINUX.md "Packaging"; the RD Linux port's package.sh).
#
#   tools/linux/package.sh [-o OUTPUT_DIR] [--appimage] [--mods DIR] [--icon PNG]
#
#   OUTPUT_DIR/Path of Radiance/       AppDir: AppRun, usr/bin/fe9_host, usr/lib (bundled libraries),
#                                      usr/share/path-of-radiance/mods, path-of-radiance.desktop +
#                                      icon; start it with ./AppRun
#   OUTPUT_DIR/Path_of_Radiance-x86_64.AppImage   with --appimage (appimagetool 1.9.0 is downloaded
#                                      once into build/tools)
#
# --mods DIR: every mod folder in DIR (with a mod.ini) is copied into the package, except the HD
#             texture pack (hd-textures, several GB), which belongs in the user's mods folder. A
#             folder of the same name in the user's mods folder replaces a bundled one.
# --icon PNG: the icon (default: tools/macos/make_icon.py draws one; no game artwork).
#
# The package holds fe9_host, whose data tables were generated from YOUR main.dol, and the bundled
# mods are made from your game files: it is for your own use only. Do not share it.
#
# Bundled: every library fe9_host needs except the base system (glibc, the GPU driver and Vulkan
# loader, X11/Wayland/ALSA/PulseAudio/PipeWire, which SDL loads from the system at run time). The
# package runs on distributions with this machine's glibc version or newer.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$ROOT"
OUT="$ROOT/dist"
APPIMAGE=0
MODS=""
ICON=""
while (( $# )); do
  case "$1" in
    -o) OUT="$(realpath -m "$2")"; shift ;;
    --appimage) APPIMAGE=1 ;;
    --mods) MODS="$(realpath -m "$2")"; shift ;;
    --icon) ICON="$(realpath -m "$2")"; shift ;;
    -h|--help) sed -n '2,24p' "$0"; exit 0 ;;
    *) echo "unknown argument $1" >&2; exit 2 ;;
  esac
  shift
done
EXE="$(realpath -m "${FE9_EXE:-$ROOT/build/port-gfx/fe9_host}")"
[[ -x "$EXE" ]] || { echo "error: $EXE missing: run tools/linux/build.sh first" >&2; exit 1; }
ldd "$EXE" | grep -q libSDL3 || { echo "error: $EXE is not the Aurora (window) build" >&2; exit 1; }

A="$OUT/Path of Radiance"
rm -rf "$A"
mkdir -p "$A/usr/bin" "$A/usr/lib" "$A/usr/share/path-of-radiance/mods" \
         "$A/usr/share/applications" "$A/usr/share/icons/hicolor/256x256/apps"
cp "$EXE" "$A/usr/bin/fe9_host"
cp "$ROOT/LICENSE" "$A/usr/share/path-of-radiance/LICENSE"
cp "$ROOT/tools/linux/THIRD_PARTY.txt" "$A/usr/share/path-of-radiance/THIRD_PARTY.txt"

# libraries: everything ldd resolves, minus the base system (AppImage "excludelist" idea)
EXCLUDE='^(linux-vdso|ld-linux|libc\.so|libm\.so|libdl\.so|libpthread\.so|librt\.so|libresolv\.so|libutil\.so|libmvec\.so|libGL|libEGL|libGLX|libGLdispatch|libOpenGL|libvulkan|libdrm|libgbm|libX|libxcb|libwayland|libxkbcommon|libasound|libpulse|libpipewire|libjack|libdbus|libudev|libsystemd|libgcc_s|libstdc\+\+)'
# (paths may contain spaces: take what lies between "=> " and " (0x")
ldd "$EXE" | sed -n 's/^[[:space:]]*\([^ ]*\) => \(\/.*\) (0x[0-9a-f]*)$/\1\t\2/p' | while IFS=$'\t' read -r name path; do
  name="$(basename "$name")"
  [[ "$name" =~ $EXCLUDE ]] && continue
  cp -L "$path" "$A/usr/lib/$name"
done
# libstdc++/libgcc_s: bundled too, but AppRun only uses them when the system's are older
mkdir -p "$A/usr/lib/compat"
for n in libstdc++.so.6 libgcc_s.so.1; do
  p="$(ldd "$EXE" | sed -n "s/^[[:space:]]*$n => \(\/.*\) (0x[0-9a-f]*)\$/\1/p")"
  [[ -n "$p" ]] && cp -L "$p" "$A/usr/lib/compat/$n"
done
echo "   bundled $(ls "$A/usr/lib" | grep -c '\.so') libraries"

# mods (all but the HD texture pack)
if [[ -n "$MODS" ]]; then
  for m in "$MODS"/*/; do
    [[ -f "$m/mod.ini" ]] || continue
    n="$(basename "$m")"
    [[ "$n" == hd-textures* ]] && { echo "   skipped $n (belongs in the user's mods folder)"; continue; }
    cp -a "$m" "$A/usr/share/path-of-radiance/mods/$n"
    echo "   bundled mod $n ($(du -sh "$m" | cut -f1))"
  done
fi

# icon + desktop entry
if [[ -z "$ICON" ]]; then
  ICON="$ROOT/build/linux_icon.png"
  [[ -f "$ICON" ]] || python3 -I tools/macos/make_icon.py "$ICON"
fi
python3 - "$ICON" "$A/usr/share/icons/hicolor/256x256/apps/path-of-radiance.png" <<'PY' 2>/dev/null || cp "$ICON" "$A/usr/share/icons/hicolor/256x256/apps/path-of-radiance.png"
import sys
from PIL import Image
Image.open(sys.argv[1]).convert('RGBA').resize((256, 256), Image.LANCZOS).save(sys.argv[2])
PY
cp "$A/usr/share/icons/hicolor/256x256/apps/path-of-radiance.png" "$A/path-of-radiance.png"
ln -s path-of-radiance.png "$A/.DirIcon"
cat > "$A/path-of-radiance.desktop" <<'DESKTOP'
[Desktop Entry]
Type=Application
Name=Path of Radiance
Comment=Fire Emblem: Path of Radiance, native port (needs your own game disc)
Exec=AppRun
Icon=path-of-radiance
Categories=Game;StrategyGame;
Terminal=false
StartupWMClass=fe9_host
DESKTOP
cp "$A/path-of-radiance.desktop" "$A/usr/share/applications/path-of-radiance.desktop"
cp "$ROOT/tools/linux/AppRun" "$A/AppRun"
chmod 755 "$A/AppRun" "$A/usr/bin/fe9_host"
echo "== folder: $A (start ./AppRun)"

if (( APPIMAGE )); then
  TOOL="${FE9_APPIMAGETOOL:-$ROOT/build/tools/appimagetool-x86_64.AppImage}"
  if [[ ! -x "$TOOL" ]]; then
    mkdir -p "$ROOT/build/tools"
    curl -fL -o "$TOOL.part" "https://github.com/AppImage/appimagetool/releases/download/1.9.0/appimagetool-x86_64.AppImage"
    chmod 755 "$TOOL.part"
    mv "$TOOL.part" "$TOOL"
  fi
  F="$OUT/Path_of_Radiance-x86_64.AppImage"
  rm -f "$F"
  ARCH=x86_64 APPIMAGE_EXTRACT_AND_RUN=1 "$TOOL" --no-appstream "$A" "$F" >"$OUT/appimagetool.log" 2>&1 ||
    { tail -20 "$OUT/appimagetool.log"; echo "error: appimagetool failed" >&2; exit 1; }
  echo "== AppImage: $F ($(du -h "$F" | cut -f1))"
fi
