#!/bin/sh
# Link the game units whose functions all match but which own data, placing
# their data first (tools/place_data.py, literal pools via tools/elf_pool.py).
#
#   1. build, list unlinked fepor/game units whose functions all match
#   2. carve_select.py: those without data can link as they are
#   3. place_data.py --apply: data ranges (splits.txt) and literal pool
#      imports/exports (data_pool.txt) for the others
#      tools/dtk_check.py: drop what dtk's split step refuses
#   4. link_units.sh: link them all, dropping what breaks the DOL
#   5. dropped units get their old splits.txt/data_pool.txt entries back
#
# Logs go to build/carve/ (ld_*). Run it again after new matches land.
set -e
cd "$(dirname "$0")/.."
L=build/carve
mkdir -p $L
./build.sh > $L/ld_build.log 2>&1 || { echo "initial build failed"; exit 1; }
python3 - > $L/ld_full.txt <<'PY'
import json
r = json.load(open("build/GFEE01/report.json"))
for u in r["units"]:
    n = u["name"].split("/", 1)[1]
    fs = u.get("functions", [])
    if u.get("metadata", {}).get("complete") or not n.startswith(("fepor/", "game/")):
        continue
    if fs and all(f.get("fuzzy_match_percent", 0) == 100 for f in fs):
        print(n)
PY
python3 tools/carve_select.py $L/ld_full.txt > $L/ld_ok.txt 2> $L/ld_why.txt || true
sed -n 's/^# \([^:]*\): data.*/\1/p' $L/ld_why.txt > $L/ld_data.txt
cp config/GFEE01/splits.txt $L/ld_splits.before
cp config/GFEE01/data_pool.txt $L/ld_pool.before 2>/dev/null || : > $L/ld_pool.before
python3 tools/place_data.py --apply ${PLACE_ARGS} $(cat $L/ld_data.txt) > $L/ld_place.log
sed -nE 's/^([^:]*): (ok|unplaced).*/\1/p' $L/ld_place.log > $L/ld_fit.txt
python3 tools/dtk_check.py $L/ld_splits.before $L/ld_pool.before $(cat $L/ld_fit.txt) > $L/ld_dtk.log
grep -vxF -f build/carve/dtk_dropped.txt $L/ld_fit.txt > $L/ld_fit2.txt || true
mv $L/ld_fit2.txt $L/ld_fit.txt
cat $L/ld_ok.txt $L/ld_fit.txt > $L/ld_link.txt
echo "$(wc -l < $L/ld_ok.txt) without data, $(wc -l < $L/ld_fit.txt) with data placed"
[ -s $L/ld_link.txt ] || exit 0
tools/link_units.sh $(cat $L/ld_link.txt) | grep -v "functions$" || true
python3 tools/place_data.py --restore $L/ld_splits.before $L/ld_pool.before $(cat $L/ld_fit.txt)
./build.sh > $L/ld_build2.log 2>&1 && grep "main.dol" $L/ld_build2.log
