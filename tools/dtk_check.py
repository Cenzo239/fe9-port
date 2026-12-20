#!/usr/bin/env python3
"""Run dtk's split step on the current splits.txt and give units whose new data
ranges dtk refuses their old entries back (tools/place_data.py --restore), until
dtk accepts the configuration.

dtk refuses, for example, a symbol-less or too small gap between two splits that
it cannot turn into an auto split ("Unsplit data ... to next split"), and link
orders that contradict each other across sections ("Cyclic dependency").

usage: tools/dtk_check.py splits.before data_pool.before unit...   (the units placed by this run)
"""
import re
import subprocess
import sys

before_splits, before_pool, units = sys.argv[1], sys.argv[2], sys.argv[3:]
units = set(units)
dropped = []
for it in range(200):
    r = subprocess.run(["build/tools/dtk", "dol", "split", "config/GFEE01/config.yml", "build/carve/dtk_check"],
                       capture_output=True, text=True)
    out = r.stdout + r.stderr
    if r.returncode == 0:
        break
    bad = None
    m = re.search(r"Unsplit data in (\S+) from (\S+?)\.(?:c|cpp|s) \S+:0x([0-9A-F]+) to next split \S+:0x([0-9A-F]+)", out)
    if m:
        sec, prev, nxt = m.group(1), m.group(2), int(m.group(4), 16)
        owner = None
        cur = None
        for line in open("config/GFEE01/splits.txt"):
            mm = re.match(r"^(\S+)\.(?:c|cp|cpp|s):$", line)
            if mm:
                cur = mm.group(1)
            mm = re.match(r"\s+(\S+)\s+start:0x([0-9A-F]+)", line)
            if mm and mm.group(1) == sec and int(mm.group(2), 16) == nxt:
                owner = cur
        bad = owner if owner in units else (prev if prev in units else None)
    m = re.search(r"Invalid alignment for split: (\S+) \S+ \S+:0x([0-9A-F]+)", out)
    if m and not bad:
        name, at = re.sub(r"\.(c|cpp|s)$", "", m.group(1)), int(m.group(2), 16)
        if name in units:
            bad = name
        else:  # an auto split after a unit's new range
            cur = None
            for line in open("config/GFEE01/splits.txt"):
                mm = re.match(r"^(\S+)\.(?:c|cp|cpp|s):$", line)
                if mm:
                    cur = mm.group(1)
                mm = re.match(r"\s+\S+\s+start:0x[0-9A-F]+ end:0x([0-9A-F]+)", line)
                if mm and int(mm.group(1), 16) == at and cur in units:
                    bad = cur
    m = re.search(r"Cyclic dependency encountered while resolving link order: (.*)", out)
    if m and not bad:
        chain = [re.sub(r"\.(c|cpp|s)$", "", x.strip()) for x in m.group(1).split("->")]
        cands = [x for x in chain if x in units]
        bad = cands[-1] if cands else None
    if not bad:
        print(out[-2000:])
        sys.exit("dtk_check: cannot attribute the dtk error")
    print("dtk refuses", bad)
    dropped.append(bad)
    units.discard(bad)
    subprocess.run([sys.executable, "tools/place_data.py", "--restore", before_splits, before_pool, bad], check=True)
print(f"dtk_check: {len(dropped)} units given back their old entries")
open("build/carve/dtk_dropped.txt", "w").write("".join(u + "\n" for u in dropped))
