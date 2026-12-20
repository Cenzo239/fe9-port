#!/bin/sh
# Mark the listed units Matching, then build and drop units that break the
# DOL (linker errors or the first differing address of each segment) until it
# matches. usage: tools/link_units.sh unit...   (or: tools/link_units.sh $(cat list))
cd "$(dirname "$0")/.."
L=build/carve
mkdir -p $L
python3 tools/set_status.py Matching "$@"
python3 tools/force_active.py
for i in $(seq 1 ${LINK_MAX:-30}); do
  if ./build.sh > $L/link.log 2>&1; then echo "OK after $i builds"; exit 0; fi
  if grep -q "Linker Error" $L/link.log; then
    bad=$(python3 tools/link_blame.py $L/link.log "$@")
  else
    bad=$(python3 tools/dol_bad_units.py --first | awk '{print $1}' | while read b; do for u in "$@"; do [ "$u" = "$b" ] && echo $u; done; done | sort -u)
  fi
  [ -n "$bad" ] || bad=$(python3 tools/shift_blame.py "$@")
  [ -n "$bad" ] || { echo "cannot attribute failure; see $L/link.log"; exit 1; }
  echo "dropping" $bad
  python3 tools/set_status.py NonMatching $bad
  python3 tools/force_active.py
done
echo "still failing after ${LINK_MAX:-30} builds"
exit 1
