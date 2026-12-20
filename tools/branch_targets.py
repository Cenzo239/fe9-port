#!/usr/bin/env python3
"""Find branches that jump to a different place than the original's.

draft_triage.py and check_regs.py normalise branch targets to "L+"/"L-", so a draft whose
`if` closes one statement too early (a block the original skips but ours runs) can look like
a register-only difference. This tool aligns our instructions with the original's by mnemonic
(as draft_triage does), maps every aligned branch's target through the alignment and reports
branches whose target lands on a different original instruction. Targets inside unaligned
regions (on either side) are skipped, so a report is a strong sign of a control-flow bug.

Usage: tools/branch_targets.py FILE... [--only fn,fn] [-j N] [--loose]
"""
import argparse
import concurrent.futures
import difflib
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_regs  # noqa: E402
import draft_triage as dt  # noqa: E402

TGT = re.compile(r"\.L_([0-9A-F]+)$")


def targets(ins):
    pcs = {pc: i for i, (pc, _) in enumerate(ins)}
    out = {}
    for i, (pc, s) in enumerate(ins):
        mn = s.split(" ", 1)[0]
        m = TGT.search(s)
        if m and mn.startswith("b") and mn != "bl":
            t = int(m.group(1), 16)
            if t in pcs:
                out[i] = pcs[t]
    return out


LOOSE = False


def check(ours, theirs):
    a = [dt.norm(x) for x in ours]
    b = [dt.norm(x) for x in theirs]
    sm = difflib.SequenceMatcher(None, [x[0] for x in a], [x[0] for x in b], autojunk=False)
    amap = {}
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            for k in range(i2 - i1):
                amap[i1 + k] = j1 + k
    bmap = {v: k for k, v in amap.items()}
    ta, tb = targets(ours), targets(theirs)
    bad = []
    for i, t in ta.items():
        j = amap.get(i)
        if LOOSE and j is not None and j in tb and (t in amap) != (tb[j] in bmap):
            # One target is aligned, the other is not: report when the instructions at the
            # two targets differ (fn_801E4540: the draft's `if` also skipped the final call).
            o0, t0 = ours[0][0], theirs[0][0]
            if a[t][0] != b[tb[j]][0]:
                bad.append((ours[i][0] - o0, ours[t][0] - o0, ours[i][1].split(" ")[0] + " (loose)",
                            theirs[amap[t]][0] - t0 if t in amap else -1, theirs[tb[j]][0] - t0))
            continue
        if j is None or j not in tb or t not in amap or tb[j] not in bmap:
            continue
        if amap[t] != tb[j]:
            o0, t0 = ours[0][0], theirs[0][0]
            bad.append((ours[i][0] - o0, ours[t][0] - o0, ours[i][1].split(" ")[0],
                        theirs[amap[t]][0] - t0, theirs[tb[j]][0] - t0))
    return bad


def run(src, only):
    fns = dt.compile_fns(src)
    if fns is None:
        return src, None
    idx = dt.asm_index()
    res = {}
    for name, ins in fns.items():
        if (only and name not in only) or name not in idx:
            continue
        bad = check(ins, idx[name])
        if bad:
            res[name] = bad
    return src, res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("files", nargs="+")
    ap.add_argument("--only")
    ap.add_argument("-j", type=int, default=8)
    ap.add_argument("--loose", action="store_true",
                    help="also report branches where only one side's target is aligned and the "
                         "target instructions differ (more noise, finds skipped tails)")
    a = ap.parse_args()
    global LOOSE
    LOOSE = a.loose
    only = set(a.only.split(",")) if a.only else None
    os.chdir(dt.ROOT)
    check_regs.ninja_flags("build.ninja")
    dt.asm_index()
    with concurrent.futures.ThreadPoolExecutor(a.j) as ex:
        for src, res in ex.map(lambda f: run(f, only), a.files):
            if res is None:
                print(f"{src}: COMPILE FAILED")
                continue
            for name, bad in sorted(res.items()):
                print(f"{name}\t{len(bad)} branch(es)\t{src}")
                for pc, tgt, mn, tgt_o, want in bad:
                    print(f"    +0x{pc:03X} {mn} to +0x{tgt:03X} (aligned with orig +0x{tgt_o:03X}); "
                          f"the original goes to +0x{want:03X}")


if __name__ == "__main__":
    main()
