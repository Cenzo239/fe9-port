#!/usr/bin/env bash
# Builds Fire Emblem: Path of Radiance natively for Linux x86-64 (docs/port/LINUX.md).
#
#   tools/linux/build.sh [-o OUTPUT_DIR] [-j N] DISC
#
# DISC: your own Fire Emblem: Path of Radiance disc (GameCube, US, GFEE01): a disc image
# (.iso / .gcm, NKit .iso too) or an extracted disc folder (with files/ and sys/).
# Steps:
#   1. orig/GFEE01      the extracted disc (image: dtk disc extract; folder: a symlink)
#   2. the decomp build (configure.py + ninja: DOL split, MWCC objects, objdiff report) and
#      build/c_coverage.json, which tell the host link which C to take for each function
#   3. deps/aurora      Aurora at the pinned commit with port/aurora/patches applied
#   4. build/port-gfx   fe9_host, the game (tools/port/host_build.sh --aurora)
#   5. OUTPUT_DIR       dist/Path of Radiance/: fe9_host, its libraries and a start script
#                       (tools/linux/package.sh; --appimage there makes the AppImage)
# Needs: clang + lld (the build is clang-only), ninja, python3, git, curl, pkg-config, the SDL3
# development files and a Vulkan driver; an AVX CPU (2011 on). If cmake is missing, it is
# installed into build/venv with pip (no root needed).
# Network: step 2 downloads decomp-toolkit, the MWCC compilers and wibo, step 3 clones Aurora,
# and Aurora's first CMake configure downloads its dependencies (Dawn prebuilt, imgui, Zydis, ...).
# Extra CMake arguments for step 4 can be passed in FE9_CMAKE_ARGS.
set -euo pipefail

AURORA_URL="https://github.com/encounter/aurora.git"
AURORA_COMMIT="f77492f74b0a81895511220bafa6bdc7e8bb9734"
DOL_SHA1="9d00d7d407750b82cb1cfccc56f8aa8a89cc8851"

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$ROOT"
SRC=""
OUT="$ROOT/dist"
JOBS="$(nproc 2>/dev/null || echo 8)"
while (( $# )); do
  case "$1" in
    -o) OUT="$(realpath -m "$2")"; shift ;;
    -j) JOBS="$2"; shift ;;
    -h|--help) sed -n '2,24p' "$0"; exit 0 ;;
    -*) echo "unknown option $1" >&2; exit 2 ;;
    *) SRC="$(realpath -m "$1")" ;;
  esac
  shift
done

need() { command -v "$1" >/dev/null 2>&1 || { echo "error: $1 not found. Install it first: $2" >&2; exit 1; }; }
need python3 "your distribution's python3 package"
need ninja "ninja (Arch: ninja, Debian/Ubuntu: ninja-build, Fedora: ninja-build)"
need git "git"
need clang "clang (Arch: clang, Debian/Ubuntu: clang, Fedora: clang)"
need ld.lld "lld (Arch: lld, Debian/Ubuntu: lld, Fedora: lld)"
need llvm-objcopy "llvm (Arch: llvm, Debian/Ubuntu: llvm, Fedora: llvm)"
need pkg-config "pkg-config / pkgconf"
grep -qw avx /proc/cpuinfo || { echo "error: this CPU has no AVX (the game code is built with -mavx)" >&2; exit 1; }
pkg-config --exists sdl3 2>/dev/null || { echo "error: SDL3 development files missing (Arch: sdl3, Debian/Ubuntu 25.04+: libsdl3-dev, Fedora: SDL3-devel)" >&2; exit 1; }

# cmake: the system one, else a private copy from PyPI in build/venv
if ! command -v cmake >/dev/null 2>&1; then
  if [[ ! -x build/venv/bin/cmake ]]; then
    echo "== cmake not found: installing it into build/venv (pip)"
    mkdir -p build
    python3 -m venv build/venv
    build/venv/bin/pip -q install cmake
  fi
  export PATH="$ROOT/build/venv/bin:$PATH"
fi
export CC=clang CXX=clang++

# --- 1. game files ----------------------------------------------------------------------------
if [[ ! -f orig/GFEE01/sys/main.dol ]]; then
  [[ -n "$SRC" ]] || { echo "error: pass your disc image or extracted disc folder" >&2; exit 2; }
  mkdir -p orig
  if [[ -d "$SRC" ]]; then
    root="$SRC"
    for c in "$SRC" "$SRC/DATA" "$(dirname "$SRC")"; do
      [[ -f "$c/sys/main.dol" && -d "$c/files" ]] && { root="$c"; break; }
    done
    [[ -f "$root/sys/main.dol" ]] || { echo "error: $SRC has no sys/main.dol" >&2; exit 1; }
    echo "== 1. orig/GFEE01 -> $root"
    rm -rf orig/GFEE01
    ln -sfn "$root" orig/GFEE01
  else
    echo "== 1. extracting $SRC to orig/GFEE01 (about 1.3 GB)"
    if [[ ! -x build/tools/dtk ]]; then
      DTK_TAG="$(sed -n 's/^config.dtk_tag = "\(.*\)"/\1/p' configure.py)"
      mkdir -p build/tools
      python3 tools/download_tool.py dtk build/tools/dtk --tag "$DTK_TAG"
    fi
    info="$(build/tools/dtk disc info "$SRC" 2>/dev/null || true)"
    [[ "$info" == *"Game ID: GFEE01"* ]] || { echo "error: $SRC is not the US version of Fire Emblem: Path of Radiance (GFEE01)" >&2; exit 1; }
    rm -rf orig/GFEE01.partial
    build/tools/dtk disc extract -q "$SRC" orig/GFEE01.partial
    rm -rf orig/GFEE01
    mv orig/GFEE01.partial orig/GFEE01
  fi
fi
sum="$(sha1sum orig/GFEE01/sys/main.dol | cut -d' ' -f1)"
if [[ "$sum" != "$DOL_SHA1" ]]; then
  echo "error: orig/GFEE01/sys/main.dol is not the US executable (SHA-1 $sum)." >&2
  exit 1
fi
echo "== 1. game files: orig/GFEE01 (main.dol = US release)"

# --- 2. decomp build + function coverage ------------------------------------------------------
if [[ ! -f build/c_coverage.json || ! -d build/GFEE01/asm ]]; then
  echo "== 2. decomp build (DOL split, MWCC objects, report; a few minutes)"
  python3 configure.py
  ninja
  ninja build/GFEE01/report.json
  python3 tools/c_coverage.py
fi
[[ -d build/GFEE01/asm && -f build/c_coverage.json ]] || { echo "error: the decomp build did not produce build/GFEE01/asm and build/c_coverage.json" >&2; exit 1; }
echo "== 2. decomp: build/GFEE01/asm, build/c_coverage.json"

# --- 3. Aurora ----------------------------------------------------------------------------------
A="deps/aurora"
aurora_ok() {
  [[ -d "$A/.git" ]] || return 1
  [[ "$(git -C "$A" rev-parse HEAD 2>/dev/null)" == "$AURORA_COMMIT" ]] || return 1
  # the files must equal the pinned commit + all patches in order (a later patch may change
  # lines next to an earlier one, so the patches cannot be checked one by one)
  local p idx rc=0
  idx="$(mktemp -d)"
  export GIT_INDEX_FILE="$idx/index"
  git -C "$A" read-tree HEAD || rc=1
  for p in port/aurora/patches/*.patch; do
    git -C "$A" apply --cached "$ROOT/$p" >/dev/null 2>&1 || { echo "   $(basename "$p") does not apply"; rc=1; break; }
  done
  if [[ $rc == 0 ]] && ! git -C "$A" diff --quiet --ignore-submodules; then echo "   the patches are not applied"; rc=1; fi
  unset GIT_INDEX_FILE
  rm -rf "$idx"
  return $rc
}
if ! aurora_ok; then
  echo "== 3. Aurora $AURORA_COMMIT + patches"
  if [[ ! -d "$A/.git" ]]; then
    mkdir -p deps
    git init -q "$A"
    git -C "$A" remote add origin "${FE9_AURORA_URL:-$AURORA_URL}"
  fi
  git -C "$A" cat-file -e "$AURORA_COMMIT^{commit}" 2>/dev/null || git -C "$A" fetch -q --depth 1 origin "$AURORA_COMMIT"
  git -C "$A" checkout -q --force "$AURORA_COMMIT"
  git -C "$A" reset -q --hard
  git -C "$A" clean -q -fd
  git -C "$A" submodule update -q --init --recursive 2>/dev/null || true
  for p in port/aurora/patches/*.patch; do
    git -C "$A" apply "$ROOT/$p"
    echo "   applied $(basename "$p")"
  done
  aurora_ok || { echo "error: Aurora patches could not be applied" >&2; exit 1; }
fi
echo "== 3. Aurora: $A"

# --- 4. the game ----------------------------------------------------------------------------------
echo "== 4. building the game (several minutes on the first run)"
FE9_CMAKE_ARGS="${FE9_CMAKE_ARGS:-}" tools/port/host_build.sh --aurora "$A" -j "$JOBS"

# --- 5. the package --------------------------------------------------------------------------------
echo "== 5. dist folder"
tools/linux/package.sh -o "$OUT"
echo
echo "Done. Start \"$OUT/Path of Radiance/AppRun\" (or tools/linux/package.sh --appimage for one file),"
echo "and add the menu entry with tools/linux/install_desktop.sh"
