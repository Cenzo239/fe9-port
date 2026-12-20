#!/bin/sh
# tools/regress.sh SCANDIR unit...: re-check fepor units and compare the set of failing
# functions with an earlier scan (SCANDIR/<unit>.txt from check_func --fepor -d).
# Prints newly failing (REGRESSED) and newly matching (FIXED) functions and refreshes the scan.
cd "$(dirname "$0")/.."
d=$1; shift
for u in "$@"; do
  python3 tools/check_func.py src/fepor/auto/$u.c --fepor -d > $d/$u.new 2>&1
  grep -o "DIFF fn_[0-9A-F]*" $d/$u.txt | sort -u > $d/a.tmp
  grep -o "DIFF fn_[0-9A-F]*" $d/$u.new | sort -u > $d/b.tmp
  comm -13 $d/a.tmp $d/b.tmp | sed "s/^/REGRESSED $u /"
  comm -23 $d/a.tmp $d/b.tmp | sed "s/^/FIXED $u /"
  grep -q "COMPILE FAILED" $d/$u.new && echo "COMPILE FAILED $u"
  mv $d/$u.new $d/$u.txt
done
