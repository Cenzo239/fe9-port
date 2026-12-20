#!/bin/sh
# For each unit given, mark it Matching and keep it only if the DOL still matches.
cd "$(dirname "$0")/.."
for u in "$@"; do
    python3 tools/set_status.py Matching "$u"
    if ./build.sh >/dev/null 2>&1; then
        echo "KEEP $u"
    else
        python3 tools/set_status.py NonMatching "$u"
        echo "DROP $u"
    fi
done
./build.sh >/dev/null 2>&1 && echo "final build OK"
