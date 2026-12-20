#!/usr/bin/env python3
# usage: set_status.py Matching|NonMatching unit [unit ...]
# Flip the status of the given unit paths (without extension): Object(...) in
# configure.py, or a line in config/GFEE01/game_objects.txt.
import os
import re
import sys

status, units = sys.argv[1], sys.argv[2:]
p = "configure.py"
g = "config/GFEE01/game_objects.txt"
c = open(p).read()
t = open(g).read() if os.path.exists(g) else ""
for u in units:
    c, n = re.subn(r'Object\((?:Matching|NonMatching|Equivalent), "' + re.escape(u) + r'\.(c|cpp)"', lambda m: f'Object({status}, "{u}.{m.group(1)}"', c)
    if not n:
        t, n = re.subn(r"^(?:Matching|NonMatching|Equivalent) " + re.escape(u) + r"\.(c|cpp)\b", lambda m: f"{status} {u}.{m.group(1)}", t, flags=re.M)
    if not n:
        print("not found:", u)
open(p, "w").write(c)
if t:
    open(g, "w").write(t)
