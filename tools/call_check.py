#!/usr/bin/env python3
"""Compare what a draft calls with what the original calls.

For every listed function: compile its file (compiler/flags as check_regs.py picks them),
then compare with the original assembly
  calls   the multiset of direct `bl`/`b` targets (callees missing or extra; _savegpr/_restgpr
          differences mean the original uses stmw/lmw: try `#pragma use_lmw_stmw on`)
  vslots  the sequence of vtable offsets of indirect calls (`lwz rX, off(rY); mtctr rX;
          bctrl`); a constant shift between ours and the original means the local class
          view has too many/few leading virtual methods, a single difference a wrong slot.

Usage: tools/call_check.py LIST  (lines "fn file", e.g. `tools/c_coverage.py --list draft`)
       tools/call_check.py --only fn,fn FILE...
"""
import argparse
import collections
import concurrent.futures
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_regs  # noqa: E402
import draft_triage as dt  # noqa: E402


def calls(ins):
    c = collections.Counter()
    for _, s in ins:
        m = re.match(r"(bl|b)\s+(\S+)$", s)
        if m and not m.group(2).startswith(".L"):
            c[m.group(2)] += 1
    return c


def vslots(ins):
    out = []
    for k, (_, s) in enumerate(ins):
        m0 = re.match(r"mtctr (r\d+)$", s)
        if m0 and any(x[1].startswith("bctrl") for x in ins[k + 1:k + 4]):
            r = m0.group(1)
            for j in range(k - 1, max(0, k - 20), -1):
                m = re.match(r"lwz " + r + r", (-?0x[0-9a-f]+|0)\((r\d+)\)", ins[j][1])
                if m:
                    out.append(int(m.group(1), 16))
                    break
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("files", nargs="+")
    ap.add_argument("--only")
    ap.add_argument("-j", type=int, default=8)
    a = ap.parse_args()
    os.chdir(dt.ROOT)
    check_regs.ninja_flags("build.ninja")
    idx = dt.asm_index()
    byfile = collections.defaultdict(set)
    if a.only:
        for f in a.files:
            byfile[f] |= set(a.only.split(","))
    else:
        for line in open(a.files[0]):
            p = line.split()
            if len(p) >= 2:
                byfile[p[1]].add(p[0])

    def run(f):
        fns = dt.compile_fns(f)
        if fns is None:
            return [(None, f, "COMPILE FAILED", "")]
        out = []
        for fn in sorted(byfile[f]):
            if fn not in fns or fn not in idx:
                continue
            ca, cb = calls(fns[fn]), calls(idx[fn])
            if ca != cb:
                out.append((fn, f, "calls", "extra %s missing %s" % (dict(ca - cb), dict(cb - ca))))
            va, vb = vslots(fns[fn]), vslots(idx[fn])
            if va and vb and va != vb:
                note = ""
                if len(va) == len(vb) and len({x - y for x, y in zip(va, vb)}) == 1:
                    note = " (all shifted by %+d)" % (va[0] - vb[0])
                out.append((fn, f, "vslots", "ours %s orig %s%s" % (
                    [hex(x) for x in va], [hex(x) for x in vb], note)))
        return out

    with concurrent.futures.ThreadPoolExecutor(a.j) as ex:
        for res in ex.map(run, sorted(byfile)):
            for r in res:
                print("\t".join(str(x) for x in r))


if __name__ == "__main__":
    main()
