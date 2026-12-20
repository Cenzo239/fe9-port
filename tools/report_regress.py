#!/usr/bin/env python3
"""Print units (path without extension) in which a function that matched 100%
in the old report.json doesn't anymore in the new one.

usage: tools/report_regress.py old_report.json new_report.json
"""
import json
import sys


def load(p):
    out = {}
    for u in json.load(open(p))["units"]:
        for f in u.get("functions", []):
            out[(u["name"].split("/", 1)[1], f["name"])] = f.get("fuzzy_match_percent", 0)
    return out


old, new = load(sys.argv[1]), load(sys.argv[2])
bad = sorted({u for (u, f), p in old.items() if p == 100 and new.get((u, f), 0) != 100})
print("\n".join(bad))
