#!/bin/sh
# Link everything that can be linked, keeping main.dol byte-identical.
#
#   1. game function units (config/GFEE01/game_objects.txt) that match fully
#      and need no data of their own
#   2. game units held back only by float constants: name the constants after
#      the DOL's (tools/literal_fix.py), keep the change where nothing breaks
#   3. fepor units: tools/carve_all.sh (carve into segments, link those)
#
# Takes 20-30 minutes; logs go to build/carve/.
set -e
cd "$(dirname "$0")/.."
L=build/carve
mkdir -p $L
./build.sh > $L/la_build0.log 2>&1 || { echo "initial build failed"; exit 1; }

nonmatching_game() {
  awk '$1=="NonMatching"{print $2}' config/GFEE01/game_objects.txt | sed -E 's/\.(c|cpp)$//'
}

# 1
nonmatching_game > $L/la_nm.txt
python3 tools/carve_select.py $L/la_nm.txt > $L/la_link1.txt 2> $L/la_select1.log
[ -s $L/la_link1.txt ] && tools/link_units.sh $(cat $L/la_link1.txt) | grep -v "^not found"

# 2
sed -n 's|^# \(game/[^:]*\): data.*sdata2.*|\1|p' $L/la_select1.log > $L/la_sd2.txt
if [ -s $L/la_sd2.txt ]; then
  rm -rf $L/la_lit && mkdir -p $L/la_lit
  for u in $(cat $L/la_sd2.txt); do mkdir -p $L/la_lit/${u%/*}; cp src/$u.c* $L/la_lit/${u%/*}/; done
  python3 tools/literal_fix.py --apply $(cat $L/la_sd2.txt) > $L/la_literal.log 2>&1 || true
  ninja -k 0 > $L/la_build_lit.log 2>&1 || true
  # undo where the unit no longer compiles or no longer matches fully
  python3 tools/carve_select.py $L/la_sd2.txt > $L/la_link2.txt 2> $L/la_select2.log || true
  for u in $(sed -n 's|^# \(game/[^:]*\): not 100%.*|\1|p' $L/la_select2.log) \
           $(grep "^FAILED" $L/la_build_lit.log | sed -n 's/.*src\/\(game\/[^ ]*\)\.o.*/\1/p'); do
    cp $L/la_lit/$u.c* src/${u%/*}/
  done
  ninja -k 0 > $L/la_build_lit.log 2>&1 || true
  python3 tools/carve_select.py $L/la_sd2.txt > $L/la_link2.txt 2> $L/la_select2.log || true
  [ -s $L/la_link2.txt ] && tools/link_units.sh $(cat $L/la_link2.txt) | grep -v "^not found"
fi

# 3
tools/carve_all.sh
