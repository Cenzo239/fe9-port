#!/bin/sh
# P2: build fe9_host, the whole game linked natively (docs/port/P2_LINK.md).
#   tools/port/host_build.sh [--sanitize] [--aurora DIR] [--no-tu] [-j N]
# --aurora DIR: P4 graphics build with Aurora (docs/port/P4_GFX.md), build dir build/port-gfx.
# --no-tu: use the host TUs of build/port-host/tu as they are (no host_tu.py run; for a second
#          build next to a running one).
# Build dir: build/port-host (build/port-host-san with --sanitize). The compiler output
# (warnings, errors) goes to <build>/build.log. Needs the dtk asm split of the MWCC build
# (build/GFEE01/asm here or in ../decomp) and orig/GFEE01/sys/main.dol for the data
# generator, and build/c_coverage.json (here or ../decomp) for the selection ranks.
# Run: <build>/fe9_host [orig/GFEE01/files]
set -e
cd "$(dirname "$0")/../.."
BUILD=build/port-host
FLAGS=
JOBS=12
NOTU=
AURORA=
while [ $# -gt 0 ]; do
    case "$1" in
        --sanitize) BUILD=build/port-host-san; FLAGS=-DFE9_SANITIZE=ON ;;
        --aurora) BUILD=build/port-gfx; AURORA=$(cd "$2" && pwd); shift ;;
        --no-tu) NOTU=1 ;;
        -j) JOBS=$2; shift ;;
        -j*) JOBS=${1#-j} ;;
        *) echo "usage: $0 [--sanitize] [--aurora DIR] [--no-tu] [-j N]"; exit 2 ;;
    esac
    shift
done
[ -d build/GFEE01/asm ] || [ -d ../decomp/build/GFEE01/asm ] || [ -n "$FE9_ASM_DIR" ] || {
    echo "no dtk asm split (build/GFEE01/asm): run configure.py + ninja in the main checkout first"; exit 2; }
mkdir -p "$BUILD"
# host TUs with the host-only rewrites (tools/port/host_tu.py, build/port-host/tu/)
[ -n "$NOTU" ] || python3 -I tools/port/host_tu.py check -j "$JOBS" > "$BUILD/host_tu.log" 2>&1 || { echo "host_tu.py failed, see $BUILD/host_tu.log"; exit 1; }
configure() {
    python3 -I tools/port/host_sources.py --out "$BUILD/sources.cmake" -j "$JOBS"
    cmake -S port -B "$BUILD" -G Ninja -DFE9_HOST=ON -DFE9_HOST_SOURCES_FILE="$PWD/$BUILD/sources.cmake" $FLAGS ${AURORA:+"-DFE9_AURORA_DIR=$AURORA"} $FE9_CMAKE_ARGS > "$BUILD/cmake.log" 2>&1 || { tail -30 "$BUILD/cmake.log"; exit 1; }
}
configure
set +e
# 1. compile every game object, keep going on errors. Files that pass the syntax check but fail
#    to compile are added to <build>/compile_failed.txt and left out (host_sources.py), then
#    the build is configured again without them.
nice -n 10 ninja -C "$BUILD" -j "$JOBS" -k 0 fe9_game_all fe9_host_rt ${AURORA:+fe9_gfx} > "$BUILD/build.log" 2>&1
if grep -q '^FAILED: .*fe9_game_all' "$BUILD/build.log"; then
    grep '^FAILED: .*fe9_game_all' "$BUILD/build.log" | python3 -I -c '
import re, sys
out = set()
for l in sys.stdin:
    m = re.search(r"/(src/(?:game|fepor)/\S+?)\.o\b", l)
    if m:
        p = m.group(1)
        out.add(p[:-4] if p.endswith(".c.cpp") else p)
old = set(x.strip() for x in open(sys.argv[1])) if __import__("os").path.exists(sys.argv[1]) else set()
open(sys.argv[1], "w").write("".join(x + "\n" for x in sorted(old | out)))
print("host_build: %d file(s) failed to compile, left out (%s)" % (len(out), sys.argv[1]))
' "$BUILD/compile_failed.txt"
    set -e
    configure
    set +e
fi
# 2. link preparation (host_link.py) and link
nice -n 10 ninja -C "$BUILD" -j "$JOBS" fe9_host >> "$BUILD/build.log" 2>&1
rc=$?
set -e
grep -E "^(objects compiled|game functions|weakened|data:|stubs:|ctors:)" "$BUILD/build.log" || true
printf 'warnings: %s, errors: %s (details in %s)\n' \
    "$(grep -c ' warning: ' "$BUILD/build.log" || true)" "$(grep -c ' error: ' "$BUILD/build.log" || true)" "$BUILD/build.log"
[ $rc -eq 0 ] && echo "built $BUILD/fe9_host" || { tail -30 "$BUILD/build.log"; echo "BUILD FAILED"; }
exit $rc
