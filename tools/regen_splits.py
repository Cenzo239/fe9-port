#!/usr/bin/env python3
# Rewrite the per-unit blocks of splits.txt from tools/derive_data_splits.py output.
# usage: tools/regen_splits.py derived.txt
import collections
import re
import sys

SPLITS = "config/GFEE01/splits.txt"
units = collections.OrderedDict()
cur = None
for l in open(sys.argv[1]):
    if l.endswith(":\n"):
        cur = l[:-2]
        units[cur] = {}
    else:
        m = re.match(r"\s+(\S+)\s+start:0x(\w+) end:0x(\w+)", l)
        units[cur][m.group(1)] = [int(m.group(2), 16), int(m.group(3), 16)]
textorder = {u: s[".text"][0] for u, s in units.items()}
bysec = collections.defaultdict(list)
for u, secs in units.items():
    for s, r in secs.items():
        bysec[s].append((r[0], u))
for s, rows in bysec.items():
    rows.sort()
    for i in range(len(rows) - 1):
        a = units[rows[i][1]][s]
        b = units[rows[i + 1][1]][s]
        if a[1] > b[0]:
            print("OVERLAP", s, rows[i][1], rows[i + 1][1])
        elif 0 < b[0] - a[1] < 8 and s != ".text":
            a[1] = b[0]
    order = [textorder[u] for _, u in rows]
    if order != sorted(order):
        print("ORDER", s)
text = open(SPLITS).read()
head = text[: re.search(r"\n\S+\.(?:c|cp|cpp|C|s):", text).start()]
rest = re.findall(r"\n(\S+\.(?:c|cp|cpp|C|s)):[^\n]*\n((?:\t[^\n]*\n)*)", text)
out = head
for name, body in rest:
    u = name.rsplit(".", 1)[0]
    if u in units:
        # keep existing ranges (already verified by linking), only add new sections
        have = dict(re.findall(r"\t(\S+)\s+(start:0x\w+ end:0x\w+[^\n]*)\n", body))
        for s, r in units[u].items():
            if s not in have and r[1] - r[0] < 0x10000:
                have[s] = f"start:0x{r[0]:08X} end:0x{r[1]:08X}"
        body = "".join(f"\t{s:<11} {v}\n" for s, v in have.items())
    out += f"\n{name}:\n{body}"
open(SPLITS, "w").write(out)
