#!/usr/bin/env python3
# Print units whose code and data all fuzzy-match 100% in build/GFEE01/report.json.
import json
import sys

r = json.load(open(sys.argv[1] if len(sys.argv) > 1 else "build/GFEE01/report.json"))
for u in r["units"]:
    if "auto_" in u["name"]:
        continue
    secs = u.get("sections", [])
    if not secs:
        continue
    if all(s.get("fuzzy_match_percent", 0) == 100 for s in secs) and u.get("measures", {}).get("fuzzy_match_percent", 0) == 100:
        print(u["name"].split("/", 1)[1])
