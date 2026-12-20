#!/usr/bin/env python3
"""Write the force_active list in config.yml: every function inside the .text
range of a Matching game unit (fepor/, game/). The linker dead-strips
functions nothing references, but the original DOL kept them.

usage: tools/force_active.py
"""
import re

cfg = open("configure.py").read()
matching = set(re.findall(r'Object\(Matching, "((?:fepor|game)/[^"]+)\.(?:c|cpp)"', cfg))
try:
    matching |= set(re.findall(r"^Matching ((?:fepor|game)/\S+)\.(?:c|cpp)\s*$", open("config/GFEE01/game_objects.txt").read(), re.M))
except FileNotFoundError:
    pass
# Library units whose functions nothing references (stubs kept in the DOL).
matching |= {"TRK_MINNOW_DOLPHIN/targsupp"}
ranges = []
unit = None
for line in open("config/GFEE01/splits.txt"):
    m = re.match(r"(\S+):\s*$", line)
    if m:
        unit = m.group(1).rsplit(".", 1)[0]
        continue
    m = re.match(r"\s+\.text\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", line)
    if m and unit in matching:
        ranges.append((int(m.group(1), 16), int(m.group(2), 16)))
ranges.sort()
import bisect

starts = [r[0] for r in ranges]
names = []
for line in open("config/GFEE01/symbols.txt"):
    m = re.match(r"(\S+) = \.text:0x([0-9A-F]+); // type:function", line)
    if not m:
        continue
    a = int(m.group(2), 16)
    i = bisect.bisect_right(starts, a) - 1
    if i >= 0 and ranges[i][0] <= a < ranges[i][1]:
        names.append(m.group(1))
p = "config/GFEE01/config.yml"
y = open(p).read()
y = re.sub(r"\n# force_active \(tools/force_active.py\)\nforce_active:\n(?:- .*\n)*", "\n", y).rstrip("\n") + "\n"
if names:
    y += "\n# force_active (tools/force_active.py)\nforce_active:\n" + "".join(f"- {n}\n" for n in names)
open(p, "w").write(y)
print(len(names), "functions")
