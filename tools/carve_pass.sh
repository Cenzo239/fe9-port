#!/bin/sh
# usage: tools/carve_pass.sh N [carve.py flags] -- unit...
# Carve the units (tools/carve.py --apply), build, and repair segments that
# don't compile: first without hoisted declarations, then with the source
# they were cut from. Logs and backups go to build/carve/*N.
cd "$(dirname "$0")/.."
L=build/carve
mkdir -p $L
failed() {
  grep "^FAILED" $1 | sed -n 's/.*src\/\(fepor\/auto\/[a-z_0-9A-F]*\)\.o.*/\1/p'
}

# carve_pass N flags... -- units...: carve, build, repair what doesn't compile
carve_pass() {
  n=$1; shift
  flags=""
  while [ "$1" != "--" ]; do flags="$flags $1"; shift; done
  shift
  [ $# -gt 0 ] || return 0
  rm -rf $L/orig$n $L/alt$n && mkdir -p $L/orig$n
  for u in "$@"; do cp src/fepor/auto/$u.c* $L/orig$n/; done
  python3 tools/carve.py --apply --alt $L/alt$n $flags "$@" > $L/carve$n.log 2>&1
  ./build.sh > /dev/null 2>&1 || true
  ninja -k 0 > $L/build$n.log 2>&1 || true
  for f in $(failed $L/build$n.log); do
    p=$(ls src/$f.c* | head -1)
    [ -f $L/alt$n/${p##*/} ] && cp $L/alt$n/${p##*/} $p
  done
  ninja -k 0 > $L/build$n.log 2>&1 || true
  for f in $(failed $L/build$n.log); do
    p=$(ls src/$f.c* | head -1); ext=${p##*.}
    u=$(head -1 $p | sed 's/.*of fepor unit \([a-z_0-9A-F]*\).*/\1/')
    { echo "// Segment of fepor unit $u: the cut-down source does not compile, so this is the whole source it was cut from."; cat $L/orig$n/$u.$ext; } > $p
  done
  ninja -k 0 > $L/build$n.log 2>&1 || true
}

carve_pass "$@"
