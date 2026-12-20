#!/usr/bin/env python3
"""tools/cc.py file.c|.cpp [fn]: compile a snippet with the game flags and print its
disassembly (all functions, or one). For compiler experiments."""
import sys, os, re
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "perm"))
import lib, shutil, tempfile
f = sys.argv[1]
tmp = tempfile.mkdtemp(dir=lib.ROOT + "/build/tmp") if os.path.isdir(lib.ROOT + "/build/tmp") else None
s, e = lib.compile_text(open(f).read(), tmp, os.path.splitext(f)[1])
if s is None:
    print(e); sys.exit(1)
for m in re.finditer(r"\.fn (\S+), .*?\n(.*?)\.endfn", s, re.S):
    if len(sys.argv) > 2 and m.group(1) != sys.argv[2]:
        continue
    print(m.group(1) + ":")
    for l in lib.parse(m.group(2)):
        print("  " + l)
if tmp: shutil.rmtree(tmp, ignore_errors=True)
