#!/usr/bin/env python3
"""tools/unm.py [unit-filter]: unmatched functions (address, name, size, fuzzy %, unit) from report.json."""
import json, sys, os
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
r = json.load(open(os.path.join(ROOT, "build/GFEE01/report.json")))
flt = sys.argv[1] if len(sys.argv) > 1 else ""
rows = []
for u in r["units"]:
    if flt not in u["name"]:
        continue
    for f in u.get("functions", []):
        p = f.get("fuzzy_match_percent", 0)
        if p < 100:
            rows.append((int(f.get("metadata", {}).get("virtual_address", "0")), f["name"], int(f["size"]), p, u["name"]))
for a, n, s, p, u in sorted(rows):
    print("%08X %-24s %5d %5.1f %s" % (a, n, s, p, u))
