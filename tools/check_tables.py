#!/usr/bin/env python3
"""Exact jump-table check for built units (objdiff ignores table contents).

For every unit in build/GFEE01/report.json that is not linked (`complete` false:
the DOL check does not cover its data), disassembles the built object and
compares each jump table of a function that objdiff counts as 100 % with the
original table entry by entry: since the code is byte-identical, every case
label must sit at the same offset from the function start as in the original.
Functions below 100 % are compared the same way only with --all (offsets then
differ legitimately; use check_switch.py on those).

Usage: tools/check_tables.py [--all] [--unit SUBSTR] [-v]
Exit 0 when no exact function has a wrong table.
"""
import argparse
import json
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_equiv as ce  # noqa: E402
import check_func as cf  # noqa: E402
import check_switch as cs  # noqa: E402


def disasm(obj):
    with tempfile.TemporaryDirectory(prefix="tables_") as tmp:
        out = os.path.join(tmp, "o.s")
        subprocess.run([ce.DTK, "elf", "disasm", obj, out], capture_output=True, text=True)
        return open(out).read() if os.path.exists(out) else ""


def check_unit(src, fnpct, otabs, index, all_fns):
    obj = os.path.join(cf.ROOT, "build/GFEE01", os.path.splitext(src)[0] + ".o")
    if src.startswith("src/"):
        obj = os.path.join(cf.ROOT, "build/GFEE01", os.path.splitext(src[4:])[0] + ".o")
        if not os.path.exists(obj):
            obj = os.path.join(cf.ROOT, "build/GFEE01", os.path.splitext(src)[0] + ".o")
    if not os.path.exists(obj):
        return [("?", f"no object {obj}")]
    text = disasm(obj)
    mytabs = cs.ours_tables(text)
    res = []
    for m in cs.FN_RE.finditer(text):
        name = m.group(1)
        if name not in index or name not in otabs_users(otabs, index):
            continue
        if not all_fns and fnpct.get(name, 0) < 100.0:
            continue
        mine = cs.parse_body(m.group(2))
        orig = cs.parse_body(index[name])
        if not mine or not orig:
            continue
        mbase = mine[0][0]
        o_refs = [t for t in cs.table_refs(orig) if t in otabs]
        m_refs = [t for t in cs.table_refs(mine) if t in mytabs]
        if len(o_refs) != len(m_refs):
            res.append((name, f"{len(o_refs)} tables in the original, {len(m_refs)} ours"))
            continue
        for ti, (ot, mt) in enumerate(zip(o_refs, m_refs)):
            oe = [off if fn == name else (fn, off) for fn, off in otabs[ot]]
            me = [int(lab[3:], 16) - mbase for lab in mytabs[mt]]
            if len(oe) != len(me):
                res.append((name, f"table {ti}: {len(oe)} cases vs {len(me)}"))
                continue
            bad = [i for i, (a, b) in enumerate(zip(oe, me)) if a != b]
            if bad:
                res.append((name, f"table {ti}: cases {bad[:16]}{'...' if len(bad) > 16 else ''} "
                                  f"(orig {[hex(oe[i]) if isinstance(oe[i], int) else oe[i] for i in bad[:6]]}"
                                  f" ours {[hex(me[i]) for i in bad[:6]]})"))
    return res


_USERS = None


def otabs_users(otabs, index):
    global _USERS
    if _USERS is None:
        _USERS = set()
        for fn, body in index.items():
            if "jumptable_" in body:
                _USERS.add(fn)
    return _USERS


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--linked", action="store_true", help="also check linked units")
    ap.add_argument("--unit", default=None)
    ap.add_argument("-v", "--verbose", action="store_true")
    a = ap.parse_args()
    rep = json.load(open(os.path.join(cf.ROOT, "build/GFEE01/report.json")))
    index = ce.asm_index()
    otabs = cs.orig_tables()
    users = otabs_users(otabs, index)
    jobs = []
    for u in rep["units"]:
        md = u.get("metadata", {})
        src = md.get("source_path")
        if not src or (md.get("complete") and not a.linked):
            continue
        if a.unit and a.unit not in src:
            continue
        fnpct = {f["name"]: f.get("fuzzy_match_percent", 0) for f in u.get("functions", [])}
        if not any(n in users for n in fnpct):
            continue
        jobs.append((src, fnpct))
    nbad = 0
    with ThreadPoolExecutor(8) as ex:
        for (src, _), res in zip(jobs, ex.map(lambda j: check_unit(j[0], j[1], otabs, index, a.all), jobs)):
            for name, msg in res:
                nbad += 1
                print(f"{src}\t{name}\t{msg}")
    print(f"{len(jobs)} units checked, {nbad} table problems", file=sys.stderr)
    return 1 if nbad else 0


if __name__ == "__main__":
    sys.exit(main())
