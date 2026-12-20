#!/bin/sh
# Link the fepor/game units that match fully but aren't linked yet, giving
# them their data ranges first (tools/data_fit.py). Quicker than
# tools/link_all.sh (no carving); run it after new matches land.
#
#   1. build, list unlinked units whose functions all match
#   2. carve_select.py: keep those whose only problem is data
#   3. data_fit.py --apply: add their data ranges to splits.txt
#   4. link_units.sh: link them, dropping what breaks the DOL
#
# Logs go to build/carve/.
set -e
cd "$(dirname "$0")/.."
L=build/carve
mkdir -p $L
./build.sh > $L/lm_build.log 2>&1 || { echo "initial build failed"; exit 1; }
python3 - > $L/lm_full.txt <<'EOF'
import json
r = json.load(open("build/GFEE01/report.json"))
for u in r["units"]:
    n = u["name"].split("/", 1)[1]
    fs = u.get("functions", [])
    if u.get("metadata", {}).get("complete") or not n.startswith(("fepor/", "game/")):
        continue
    if fs and all(f.get("fuzzy_match_percent", 0) == 100 for f in fs):
        print(n)
EOF
python3 tools/carve_select.py $L/lm_full.txt > $L/lm_ok.txt 2> $L/lm_why.txt || true
sed -n 's/^# \([^:]*\): data.*/\1/p' $L/lm_why.txt > $L/lm_data.txt
python3 tools/data_fit.py --apply $(cat $L/lm_data.txt) > $L/lm_fit.log
sed -nE 's/^([^:]*): (ok|unplaced|nothing to place).*/\1/p' $L/lm_fit.log > $L/lm_fit.txt
cat $L/lm_ok.txt $L/lm_fit.txt > $L/lm_link.txt
echo "$(wc -l < $L/lm_ok.txt) without data, $(wc -l < $L/lm_fit.txt) with data ranges"
[ -s $L/lm_link.txt ] && tools/link_units.sh $(cat $L/lm_link.txt) | grep -v "functions$"
