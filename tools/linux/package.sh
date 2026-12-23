#!/usr/bin/env bash
# Puts the built game into a self-contained folder and, with --appimage, one AppImage file
# (docs/port/LINUX.md "Packaging"; the RD Linux port's package.sh).
#
#   tools/linux/package.sh [-o OUTPUT_DIR] [--appimage] [--mods DIR] [--icon PNG]
#   tools/linux/package.sh --release [-o OUTPUT_DIR]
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
# --release (docs/port/RELEASE.md, like tools/macos/make_app.sh -r): a package without game data
#   that can be shared. Refuses a build with embedded data (hostgen/data_mode.txt, fe9_dol_ops),
#   --mods and --icon; bundles the mod builder under usr/share/fe9/modbuilder (python-build-
#   standalone CPython 3.11 + Pillow + numpy, the builder scripts, prebuilt liblz10 / libxxh64,
#   pre-rendered button glyphs with Kenney's CC0 license, the vector fonts for the sharp font with
#   their licenses), runs tools/port/check_release.py over the AppDir and writes
#   OUTPUT_DIR/fepor-linux-x86_64.AppImage (implies --appimage). Inputs (environment):
#     FE9_RELEASE_PYTHON  python-build-standalone "install_only" CPython 3.11 x86_64-unknown-linux-
#                         gnu: unpacked folder or .tar.gz; unset: PBS_URL below, SHA-256 checked
#     FE9_RELEASE_SITE    site-packages with Pillow and numpy for it; unset: pip installs PIP_PKGS
#     FE9_RELEASE_GLYPHS  pre-rendered glyphs (tools/mods/button_icons/prerender_glyphs.py), or
#     FE9_RELEASE_KENNEY  the unpacked Kenney Input Prompts folder (or its .zip) to render
#     FE9_RELEASE_FONTS   folder with latin.otf, jp.otf and their licenses; unset: the pinned
#                         fonts below are downloaded and checked (TeX Gyre Pagella, Noto Sans JP)
#     FE9_DOL             main.dol for check_release.py (default orig/GFEE01 or ../decomp/orig/GFEE01)
#
# Bundled: every library fe9_host needs except the base system (glibc, the GPU driver and Vulkan
# loader, X11/Wayland/ALSA/PulseAudio/PipeWire, which SDL loads from the system at run time). The
# package runs on distributions with this machine's glibc version or newer.
set -euo pipefail
# pinned mod-builder Python and packages (same versions as the macOS release)
PBS_URL="https://github.com/astral-sh/python-build-standalone/releases/download/20260901/cpython-3.11.16+20260901-x86_64-unknown-linux-gnu-install_only.tar.gz"
PBS_SHA256="${PBS_SHA256:-faa0758583a63f14c5eee516af82738403b59c13edda6fc0a21d953febd89eed}"   # SHA256SUMS of release 20260901
PIP_PKGS=(pillow==13.0.0 numpy==2.4.6)
# pinned fonts for the sharp font: URL SHA-256 (fonts/ name)
FONT_FILES=(
  "https://www.gust.org.pl/projects/e-foundry/tex-gyre/pagella/qpl2_501otf.zip e16078d19860d68a54bcaedc00e35c2a81b396cdc36842700f1d556f89cf8ef2 pagella.zip"
  "https://www.gust.org.pl/projects/e-foundry/licenses/GUST-FONT-LICENSE.txt 5eb61bb836bb1845ef668717cb15b382e997748ce2629e4388cc5e4c3fa4e433 latin-LICENSE.txt"
  "https://raw.githubusercontent.com/notofonts/noto-cjk/Sans2.004/Sans/SubsetOTF/JP/NotoSansJP-Regular.otf dff723ba59d57d136764a04b9b2d03205544f7cd785a711442d6d2d085ac5073 jp.otf"
  "https://raw.githubusercontent.com/notofonts/noto-cjk/Sans2.004/LICENSE 6a73f9541c2de74158c0e7cf6b0a58ef774f5a780bf191f2d7ec9cc53efe2bf2 jp-LICENSE.txt"
)
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$ROOT"
OUT="$ROOT/dist"
APPIMAGE=0
RELEASE=0
MODS=""
ICON=""
while (( $# )); do
  case "$1" in
    -o) OUT="$(realpath -m "$2")"; shift ;;
    --appimage) APPIMAGE=1 ;;
    --release) RELEASE=1; APPIMAGE=1 ;;
    --mods) MODS="$(realpath -m "$2")"; shift ;;
    --icon) ICON="$(realpath -m "$2")"; shift ;;
    -h|--help) sed -n '2,44p' "$0"; exit 0 ;;
    *) echo "unknown argument $1" >&2; exit 2 ;;
  esac
  shift
done
EXE="$(realpath -m "${FE9_EXE:-$ROOT/build/port-gfx/fe9_host}")"
[[ -x "$EXE" ]] || { echo "error: $EXE missing: run tools/linux/build.sh first" >&2; exit 1; }
ldd "$EXE" | grep -q libSDL3 || { echo "error: $EXE is not the Aurora (window) build" >&2; exit 1; }
if (( RELEASE )); then
  # a release holds no game data: the build must read it from the player's disc
  STAMP="$(dirname "$EXE")/hostgen/data_mode.txt"
  [[ -f "$STAMP" && "$(cat "$STAMP")" == disc ]] || {
    echo "error: $EXE is not a data-from-disc build ($STAMP; build without FE9_DATA_EMBED)" >&2; exit 1; }
  [[ -n "$(nm "$EXE" | grep -E ' [RD] fe9_dol_ops$')" ]] || { echo "error: $EXE has no data-from-disc ops" >&2; exit 1; }
  [[ -z "$MODS" ]] || { echo "error: --mods: mods are made from the game, not for a release" >&2; exit 1; }
  [[ -z "$ICON" ]] || { echo "error: --icon is for local builds only (a release has the drawn icon)" >&2; exit 1; }
  DOL="${FE9_DOL:-}"
  for c in orig/GFEE01/sys/main.dol ../decomp/orig/GFEE01/sys/main.dol; do
    [[ -z "$DOL" && -f "$c" ]] && DOL="$c"
  done
  [[ -f "$DOL" ]] || { echo "error: no main.dol for check_release.py (FE9_DOL)" >&2; exit 1; }
  RTMP="$(mktemp -d "${TMPDIR:-/tmp}/fe9-release.XXXXXX")"
  trap 'rm -rf "$RTMP"' EXIT
fi

A="$OUT/Path of Radiance"
rm -rf "$A"
mkdir -p "$A/usr/bin" "$A/usr/lib" "$A/usr/share/path-of-radiance/mods" \
         "$A/usr/share/applications" "$A/usr/share/icons/hicolor/256x256/apps"
cp "$EXE" "$A/usr/bin/fe9_host"
# release: no debug info (it holds the build machine's source paths); the symbol table stays for
# the function names in crash reports
if [ $RELEASE = 1 ]; then strip --strip-debug "$A/usr/bin/fe9_host"; fi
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

# --- release: the mod builder (docs/port/RELEASE.md) ------------------------------------------
fetch() {   # URL SHA256 OUT
  curl -fsSL --retry 3 -o "$3" "$1"
  [[ "$(sha256sum "$3" | cut -d' ' -f1)" == "$2" ]] || { echo "error: SHA-256 of $1 differs" >&2; exit 1; }
}
if (( RELEASE )); then
  MB="$A/usr/share/fe9/modbuilder"
  mkdir -p "$MB/tools/mods/battle_models" "$MB/tools/mods/button_icons/glyphs" "$MB/tools/formats" "$MB/fonts"
  # Python
  PYSRC="${FE9_RELEASE_PYTHON:-}"
  if [[ -z "$PYSRC" ]]; then
    PYSRC="$RTMP/python.tar.gz"
    fetch "$PBS_URL" "$PBS_SHA256" "$PYSRC"
  fi
  if [[ -f "$PYSRC" ]]; then
    tar -xzf "$PYSRC" -C "$MB"          # install_only: python/
  else
    cp -a "$PYSRC" "$MB/python"
  fi
  PYB="$MB/python/bin/python3"
  [[ -x "$PYB" ]] && "$PYB" -c 'import sys; assert sys.version_info[:2] == (3, 11)' ||
    { echo "error: no CPython 3.11 at $PYB" >&2; exit 1; }
  rm -rf "$MB/python/include" "$MB/python/share" "$MB/python/lib/pkgconfig" "$MB/python/lib"/itcl* \
         "$MB/python/lib"/tcl* "$MB/python/lib"/tk* "$MB/python/lib"/lib{tcl,tk}*.so* "$MB/python/lib"/libtcl9tk*.so*
  PYLIB="$MB/python/lib/python3.11"
  rm -rf "$PYLIB/test" "$PYLIB/idlelib" "$PYLIB/tkinter" "$PYLIB/turtledemo" "$PYLIB/lib2to3" "$PYLIB/ensurepip" \
         "$PYLIB"/lib-dynload/_tkinter* "$PYLIB"/config-3.11-x86_64-linux-gnu
  SITE="$PYLIB/site-packages"
  if [[ -n "${FE9_RELEASE_SITE:-}" ]]; then
    for f in "$FE9_RELEASE_SITE"/{PIL,pillow.libs,numpy,numpy.libs,pillow-*.dist-info,numpy-*.dist-info}; do
      [[ -e "$f" ]] && cp -a "$f" "$SITE/"
    done
  else
    PYTHONNOUSERSITE=1 "$PYB" -m pip install -q --disable-pip-version-check --no-cache-dir --only-binary=:all: \
      --target "$SITE" "${PIP_PKGS[@]}"
  fi
  rm -rf "$SITE/bin"   # numpy's command-line scripts: unused, their first line names the build folder
  rm -rf "$SITE"/pip "$SITE"/pip-*.dist-info "$MB/python/bin"/pip* "$MB/python/bin"/idle* "$MB/python/bin"/pydoc* "$MB/python/bin"/2to3*
  find "$MB/python" -name __pycache__ -type d -prune -exec rm -rf {} +
  PYTHONDONTWRITEBYTECODE=1 "$PYB" -I -c 'import PIL.Image, PIL.ImageFont, numpy; print("   mod builder Python:", __import__("sys").version.split()[0], "Pillow", PIL.__version__, "numpy", numpy.__version__)'
  # scripts (only what tools/mods/build_all.py runs) and the updater (docs/port/UPDATE.md)
  cp "$ROOT"/tools/mods/{build_all,gcdisc,font_build,font_trace,pack_replace,texkeys,decode_tpls,app_update}.py "$MB/tools/mods/"
  cp "$ROOT/tools/mods/mod_versions.tsv" "$MB/tools/mods/"
  cp "$ROOT"/tools/mods/battle_models/*.py "$MB/tools/mods/battle_models/"
  cp "$ROOT"/tools/mods/button_icons/{build_button_icons.py,mapping.tsv,styles.tsv,LICENSE.txt} "$MB/tools/mods/button_icons/"
  cp "$ROOT"/tools/mods/button_icons/glyphs/*.svg "$MB/tools/mods/button_icons/glyphs/"
  cp "$ROOT"/tools/formats/*.py "$ROOT/tools/formats/lz10_fast.c" "$MB/tools/formats/"
  # prebuilt helpers (the player needs no compiler)
  cc -O2 -shared -fPIC -o "$MB/tools/formats/liblz10.so" "$ROOT/tools/formats/lz10_fast.c"
  XXH="$(find "$(dirname "$EXE")/_deps" -maxdepth 2 -name xxhash.h 2>/dev/null | head -1)"
  [[ -n "$XXH" ]] || XXH="$(find "$ROOT/deps/aurora/" -name xxhash.h 2>/dev/null | head -1)"
  if [[ -n "$XXH" ]]; then
    printf '#define XXH_INLINE_ALL\n#include "xxhash.h"\nunsigned long long fe9_xxh64(const void* p, unsigned long n) { return XXH64(p, n, 0); }\n' > "$RTMP/xxh64.c"
    cc -O2 -shared -fPIC -I "$(dirname "$XXH")" -o "$MB/tools/mods/libxxh64.so" "$RTMP/xxh64.c"
  else
    echo "   note: no xxhash.h found, the mod builder hashes textures in pure Python"
  fi
  # pre-rendered button glyphs (Kenney Input Prompts, CC0)
  if [[ -n "${FE9_RELEASE_GLYPHS:-}" ]]; then
    cp -a "$FE9_RELEASE_GLYPHS" "$MB/glyphs"
  elif [[ -n "${FE9_RELEASE_KENNEY:-}" ]]; then
    K="$FE9_RELEASE_KENNEY"
    if [[ -f "$K" ]]; then
      mkdir -p "$RTMP/kenney"
      "$PYB" -I -m zipfile -e "$K" "$RTMP/kenney"
      K="$(dirname "$(find "$RTMP/kenney" -maxdepth 3 -type d -name 'Xbox Series' | head -1)")"
    fi
    PYTHONDONTWRITEBYTECODE=1 "$PYB" -I "$ROOT/tools/mods/button_icons/prerender_glyphs.py" --kenney "$K" --out "$MB/glyphs"
  else
    echo "error: set FE9_RELEASE_GLYPHS or FE9_RELEASE_KENNEY" >&2; exit 1
  fi
  [[ -f "$MB/glyphs/LICENSE.txt" ]] || { echo "error: no Kenney license in the glyphs" >&2; exit 1; }
  # vector fonts for the sharp font
  if [[ -n "${FE9_RELEASE_FONTS:-}" ]]; then
    cp "$FE9_RELEASE_FONTS"/{latin.otf,latin-LICENSE.txt,jp.otf,jp-LICENSE.txt} "$MB/fonts/"
  else
    for e in "${FONT_FILES[@]}"; do
      read -r u h n <<<"$e"
      fetch "$u" "$h" "$RTMP/$n"
    done
    "$PYB" -I -c 'import sys, zipfile; open(sys.argv[2], "wb").write(zipfile.ZipFile(sys.argv[1]).read("qpl2_501otf/texgyrepagella-regular.otf"))' \
      "$RTMP/pagella.zip" "$MB/fonts/latin.otf"
    cp "$RTMP"/{latin-LICENSE.txt,jp.otf,jp-LICENSE.txt} "$MB/fonts/"
  fi
  cat > "$MB/fonts/README.txt" <<'TXT'
Fonts for the "Sharp font" mod the game builds from your disc:
  latin.otf  TeX Gyre Pagella Regular 2.501 (GUST e-foundry), GUST Font License: latin-LICENSE.txt
  jp.otf     Noto Sans JP Regular (Noto CJK Sans 2.004, Adobe/Google), SIL Open Font License 1.1: jp-LICENSE.txt
TXT
  find "$MB" -name __pycache__ -type d -prune -exec rm -rf {} +
  echo "   mod builder: $(du -sh "$MB" | cut -f1)"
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
  if (( RELEASE )); then
    # no bytes of the game in anything that goes out
    python3 -I "$ROOT/tools/port/check_release.py" --dol "$DOL" \
        --third-party '/usr/lib/(compat/)?[^/]+\.so[.0-9]*$' --third-party '/modbuilder/python/' "$A" ||
      { echo "error: check_release.py found game data in $A: not packaged" >&2; exit 1; }
    # nor the folders (and user name) of the machine it was built on
    python3 -I "$ROOT/tools/windows/check_paths.py" "$A" "$ROOT" "$HOME" ||
      { echo "error: paths of this machine in $A: not packaged" >&2; exit 1; }
    F="$OUT/fepor-linux-x86_64.AppImage"
  else
    F="$OUT/Path_of_Radiance-x86_64.AppImage"
  fi
  rm -f "$F"
  ARCH=x86_64 APPIMAGE_EXTRACT_AND_RUN=1 "$TOOL" --no-appstream "$A" "$F" >"$OUT/appimagetool.log" 2>&1 ||
    { tail -20 "$OUT/appimagetool.log"; echo "error: appimagetool failed" >&2; exit 1; }
  echo "== AppImage: $F ($(du -h "$F" | cut -f1))"
fi
