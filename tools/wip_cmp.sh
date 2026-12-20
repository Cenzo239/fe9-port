#!/bin/sh
# tools/wip_cmp.sh [REV]: for every wip/ draft changed against REV (default HEAD), compile the
# REV version and the working copy with check_func.py and print both per-function results.
# Flags COMPILE FAILED in the new version and functions whose differing-word count grew.
cd "$(dirname "$0")/.."
rev=${1:-HEAD}
for f in $(git diff --name-only "$rev" -- 'src/*/wip/*' 'src/**/wip/*'; git ls-files --others --exclude-standard -- 'src/*/wip/*'); do
  [ -f "$f" ] || continue
  d=$(dirname "$f"); b=$(basename "$f")
  tmp="$d/.wipcmp_$b"
  git show "$rev:$f" > "$tmp" 2>/dev/null || : > "$tmp"
  old=$(python3 tools/check_func.py "$tmp" 2>&1 | grep -E "^\s*(DIFF|OK|MATCH)|COMPILE FAILED" | sed 's/^ *//' | sort)
  new=$(python3 tools/check_func.py "$f" 2>&1 | grep -E "^\s*(DIFF|OK|MATCH)|COMPILE FAILED" | sed 's/^ *//' | sort)
  rm -f "$tmp"
  st=same
  [ "$old" != "$new" ] && st=CHANGED
  echo "$new" | grep -q "COMPILE FAILED" && st="COMPILE FAILED"
  echo "$st $f"
  if [ "$st" != same ]; then
    echo "  old: $old" | head -5
    echo "  new: $new" | head -5
  fi
done
