#!/usr/bin/env python3
"""Side-by-side diff of one function: ours (compiled with the flags check_regs.py picks) | original.

Instructions are aligned by mnemonic (as draft_triage.py does); differing rows start with `*`.
Branch labels are printed relative to the function start (`.L+1C`) on both sides, so targets can
be compared directly.

Usage:
  tools/side_diff.py FILE fn [LO HI]   only rows whose original offset is in [LO, HI] (hex)
  tools/side_diff.py FILE fn --bt      only windows around branch_targets.py reports, plus for each
                                       report the number of aligned original instructions between
                                       the target ours maps to and the one the original wants
                                       (0-1 is usually layout noise, larger gaps are worth reading)
"""
import difflib
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_regs  # noqa: E402
import draft_triage as dt  # noqa: E402
import branch_targets as bt  # noqa: E402


def rel(s, base):
    return re.sub(r"\.L_([0-9A-F]+)", lambda m: ".L+%X" % (int(m.group(1), 16) - base), s)


def rows_of(a, b):
    na = [dt.norm(x)[0] for x in a]
    nb = [dt.norm(x)[0] for x in b]
    a0, b0 = a[0][0], b[0][0]
    sm = difflib.SequenceMatcher(None, na, nb, autojunk=False)
    rows, aligned = [], set()
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            aligned.update(range(j1, j2))
        for k in range(max(i2 - i1, j2 - j1)):
            i, j = i1 + k, j1 + k
            ao = a[i][0] - a0 if i < i2 else None
            bo = b[j][0] - b0 if j < j2 else None
            left = "%03X %-36s" % (ao, rel(a[i][1], a[0][0])[:36]) if ao is not None else " " * 40
            right = "%03X %s" % (bo, rel(b[j][1], b[0][0])) if bo is not None else ""
            rows.append((tag != "equal", ao, bo, left + " | " + right))
    return rows, aligned


def main():
    args = sys.argv[1:]
    if len(args) < 2:
        print(__doc__)
        sys.exit(1)
    src, fn = args[0], args[1]
    os.chdir(dt.ROOT)
    check_regs.ninja_flags("build.ninja")
    fns = dt.compile_fns(src)
    if fns is None or fn not in fns:
        print("%s: compile failed or %s not in it" % (src, fn))
        sys.exit(1)
    a, b = fns[fn], dt.asm_index()[fn]
    rows, aligned = rows_of(a, b)
    if "--bt" in args:
        b0 = b[0][0]
        off2j = {x[0] - b0: j for j, x in enumerate(b)}
        for pc, tgt, mn, tgt_o, want in bt.check(a, b):
            j1, j2 = sorted((off2j[tgt_o], off2j[want]))
            gap = sum(1 for j in range(j1, j2) if j in aligned)
            print("=== ours +%X %s -> +%X (orig +%X), original goes to +%X; %d aligned between"
                  % (pc, mn, tgt, tgt_o, want, gap))
            last = -2
            for n, (d, ao, bo, text) in enumerate(rows):
                near = (ao is not None and abs(ao - pc) <= 0x10) or \
                       (bo is not None and (abs(bo - want) <= 0x10 or abs(bo - tgt_o) <= 8))
                if near:
                    if n != last + 1:
                        print("   ...")
                    print(("* " if d else "  ") + text)
                    last = n
        return
    lo = int(args[2], 16) if len(args) > 2 else 0
    hi = int(args[3], 16) if len(args) > 3 else 1 << 30
    for d, ao, bo, text in rows:
        off = bo if bo is not None else (ao or 0)
        if lo <= off <= hi:
            print(("* " if d else "  ") + text)


if __name__ == "__main__":
    main()
