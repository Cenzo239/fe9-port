#!/usr/bin/env python3
"""Stack slots passed by address whose neighbours are separate locals (m2c drafts).

  tools/stack_vectors.py

m2c names stack slots by offset (sp24, sp28, sp2C) and declares each as its own scalar; a
call that fills a Vec / s16 pair / matrix through &sp24 then writes the neighbours only
because MWCC happens to lay them out contiguously. Lists, for every draft, `&spX` passed
somewhere while spX+size / spX+2*size are declared as separate scalars. Read the callee: a
vector/pair out-parameter is a real bug (port-prep round 11: fn_80083F08, fn_8025D328,
fn_8004B588 and fn_80125BB0 C_MTXLookAt vectors, fn_80181C40 / fn_801B1ED4 s16 pairs,
fn_8004CACC); separate out-pointers (fn_800072B0(&sp18, &sp1C, ...)) and 4-byte colours are
fine. Complements tools/m2c_frame.py --check, which only sees slots smaller than the gap.
"""
import os
os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import json, re, sys
sys.path.insert(0, "tools")
import eqperm
cov = json.load(open("build/c_coverage.json"))
for fn in cov["functions"]["draft"]:
    src = cov["files"][fn]
    try: t = open(src, errors="replace").read()
    except Exception: continue
    d = eqperm.find_def(t, fn)
    if not d: continue
    s = t[d[0]:d[1]]
    decl = {}
    for m in re.finditer(r"^\s*(f32|s32|u32|s16|u16|s8|u8|f64|void \*|u8 \*|s32 \*)\s+sp([0-9A-F]+)\s*;", s, re.M):
        decl[int(m.group(2), 16)] = m.group(1)
    for m in re.finditer(r"&sp([0-9A-F]+)\b(?!\[)", s):
        k = int(m.group(1), 16)
        if k not in decl: continue
        sz = {"f32": 4, "s32": 4, "u32": 4, "s16": 2, "u16": 2, "s8": 1, "u8": 1, "f64": 8}.get(decl[k], 4)
        nb = [k + sz * i for i in (1, 2)]
        hits = [n for n in nb if n in decl]
        if hits:
            # is the neighbour read without being assigned / passed by address?
            line = s[s.rfind("\n", 0, m.start()) + 1: s.find("\n", m.end())].strip()
            print("%s\t%s\tsp%X %s, neighbours %s\t%s" % (fn, src, k, decl[k], ",".join("sp%X" % n for n in hits), line[:110]))
