#!/usr/bin/env python3
# Summarise per-unit match status from build/GFEE01/report.json.
import json
import sys

r = json.load(open("build/GFEE01/report.json"))
for u in r["units"]:
    n = u["name"].split("/", 1)[1]
    if "auto_" in n or (len(sys.argv) > 1 and sys.argv[1] not in n):
        continue
    m = u.get("measures", {})
    secs = {s["name"]: s.get("fuzzy_match_percent", 0) for s in u.get("sections", [])}
    bad = [f["name"] for f in u.get("functions", []) if f.get("fuzzy_match_percent", 0) < 100]
    linked = "L" if m.get("complete_code") or u.get("metadata", {}).get("complete") else " "
    print(f"{linked} {n:34s} {m.get('fuzzy_match_percent', 0):6.2f}% " + " ".join(f"{k}:{v:.0f}" for k, v in secs.items() if k != ".text") + ("  bad: " + " ".join(bad[:5]) if bad else ""))
