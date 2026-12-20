#!/bin/sh
# Carve the unlinked fepor units into segments and link every unit that can.
#
#   1. carve each fepor unit that doesn't match fully (tools/carve.py)
#   2. carve again the segments that match only partly now (functions can
#      match once their neighbours are gone), and cut segments whose functions
#      come out in another order into one unit per function
#   3. select every NonMatching fepor/game unit that can link
#      (tools/carve_select.py) and link them, dropping units that break the
#      DOL (tools/link_units.sh)
#
# Segments whose cut-down source doesn't compile are retried without hoisted
# declarations, then fall back to the source they were cut from.
# Takes 15-20 minutes; logs go to build/carve/.
set -e
cd "$(dirname "$0")/.."
L=build/carve
mkdir -p $L

./build.sh > $L/build0.log 2>&1 || { echo "initial build failed"; exit 1; }

# pass 1: every fepor unit that doesn't match fully
units=$(python3 tools/unit_status.py fepor | grep -v '^L' | grep -v '100.00%' | awk '{print $1}' | sed 's|fepor/auto/||')
tools/carve_pass.sh 1 -- $units

# name float literals after the DOL's constants (tools/literal_fix.py), so
# functions that only used float constants can be carved out in pass 2
grep -oE 'Object\(NonMatching, "fepor/[^"]+' configure.py | sed -E 's/.*"//; s/\.(c|cpp)$//' > $L/nonmatching.txt
rm -rf $L/lit_orig && mkdir -p $L/lit_orig
for u in $(cat $L/nonmatching.txt); do cp src/$u.c* $L/lit_orig/; done
cp build/GFEE01/report.json $L/report_before_lit.json
python3 tools/literal_fix.py --apply $(cat $L/nonmatching.txt) > $L/literal.log
ninja -k 0 > $L/build_lit.log 2>&1 || true
for f in $(grep "^FAILED" $L/build_lit.log | sed -n 's/.*src\/fepor\/auto\/\([a-z_0-9A-F]*\)\.o.*/\1/p'); do
  cp $L/lit_orig/$f.c* src/fepor/auto/
done
ninja -k 0 > $L/build_lit.log 2>&1 || true
# keep the change only where nothing that matched stops matching
for u in $(python3 tools/report_regress.py $L/report_before_lit.json build/GFEE01/report.json); do
  cp $L/lit_orig/${u##*/}.c* src/fepor/auto/ 2>/dev/null || true
done
ninja -k 0 > $L/build_lit.log 2>&1 || true

# pass 2: segments that match partly now
# (and fully matching units held back by data that some functions use)
units=$(python3 tools/unit_status.py fepor | grep -v '^L' | grep -v '100.00%' | grep -v ' 0.00%' | awk '{print $1}' | sed 's|fepor/auto/||')
grep -oE 'Object\(NonMatching, "fepor/[^"]+' configure.py | sed -E 's/.*"//; s/\.(c|cpp)$//' > $L/nonmatching.txt
python3 tools/carve_select.py $L/nonmatching.txt > /dev/null 2> $L/select2.log
units="$units $(sed -n 's|^# fepor/auto/\(text_[0-9A-F]*\): data.*|\1|p' $L/select2.log)"
tools/carve_pass.sh 2 -- $units

# pass 3: matching segments whose functions come out in another order
grep -oE 'Object\(NonMatching, "fepor/[^"]+' configure.py | sed -E 's/.*"//; s/\.(c|cpp)$//' > $L/nonmatching.txt
python3 tools/carve_select.py $L/nonmatching.txt > /dev/null 2> $L/select3.log
order=$(sed -n 's|^# fepor/auto/\(text_[0-9A-F]*\): order$|\1|p' $L/select3.log)
tools/carve_pass.sh 3 --single -- $order

# link every NonMatching fepor/game unit that can
{ grep -oE 'Object\(NonMatching, "fepor/[^"]+' configure.py | sed -E 's/.*"//; s/\.(c|cpp)$//'
  [ -f config/GFEE01/game_objects.txt ] && awk '$1=="NonMatching"{print $2}' config/GFEE01/game_objects.txt | sed -E 's/\.(c|cpp)$//'
} > $L/nonmatching.txt
python3 tools/carve_select.py $L/nonmatching.txt > $L/link.txt 2> $L/select.log
tools/link_units.sh $(cat $L/link.txt)
grep -c . $L/link.txt
