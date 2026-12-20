#!/usr/bin/env python3
"""Find likely logic bugs in drafts: memory accesses whose width or signedness differs.

For every non-exact function in the given files, collect (kind, displacement)
of each load/store with an immediate displacement (stw 0x8(rX), lbz 0x1c(rX),
lfs ...), ours and original. A displacement that the original accesses only
with one width (say `stb ... 0x0`) while ours accesses it only with another
(`stw ... 0x0`) usually means a wrong field type in the draft (m2c's
`M2C_FIELD(p, s32 *, 0) = (u8)x` for a byte store), which compiles but does
something else. Register-relative stack accesses (r1) are ignored.

Usage: tools/width_check.py FILE... [--only fn,fn] [-j N]
"""
import argparse
import collections
import concurrent.futures
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import draft_triage as dt  # noqa: E402

MEM = re.compile(r"^(l|st)(b|h|w|fs|fd|ha|wu|bu|hu|hau|fsu|fdu)z?u?\s+[rf]\d+,\s*(-?0x[0-9a-fA-F]+|\d+)\((r\d+)\)")
WIDTH = {"b": "1", "bu": "1", "h": "2", "hu": "2", "ha": "2s", "hau": "2s", "w": "4", "wu": "4",
         "fs": "f4", "fsu": "f4", "fd": "f8", "fdu": "f8"}


def accesses(ins):
    out = collections.defaultdict(set)
    for _pc, s in ins:
        m = re.match(r"^(lbz|lbzu|lhz|lhzu|lha|lhau|lwz|lwzu|lfs|lfsu|lfd|lfdu|stb|stbu|sth|sthu|stw|stwu|stfs|stfsu|stfd|stfdu)\s+[rf]\d+,\s*(-?0x[0-9a-fA-F]+|-?\d+)\((r\d+)\)", s)
        if not m or m.group(3) == "r1":
            continue
        op = m.group(1)
        kind = "st" if op.startswith("st") else "ld"
        w = {"lbz": "1", "lbzu": "1", "stb": "1", "stbu": "1", "lhz": "2", "lhzu": "2", "sth": "2",
             "sthu": "2", "lha": "2s", "lhau": "2s", "lwz": "4", "lwzu": "4", "stw": "4", "stwu": "4",
             "lfs": "f4", "lfsu": "f4", "stfs": "f4", "stfsu": "f4", "lfd": "f8", "lfdu": "f8",
             "stfd": "f8", "stfdu": "f8"}[op]
        out[(kind, int(m.group(2), 0))].add(w)
    return out


def check(src, only):
    fns = dt.compile_fns(src)
    if fns is None:
        return src, None
    idx = dt.asm_index()
    res = []
    for name, ins in fns.items():
        if (only and name not in only) or name not in idx:
            continue
        a, b = accesses(ins), accesses(idx[name])
        for key in sorted(set(a) & set(b)):
            wa, wb = a[key], b[key]
            # strip the signed/unsigned halfword distinction for stores (sth has none)
            if wa != wb and not (wa & wb):
                res.append((name, key[0], key[1], ",".join(sorted(wa)), ",".join(sorted(wb))))
    return src, res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("files", nargs="+")
    ap.add_argument("--only")
    ap.add_argument("-j", type=int, default=6)
    args = ap.parse_args()
    only = set(args.only.split(",")) if args.only else None
    dt.asm_index()
    with concurrent.futures.ThreadPoolExecutor(args.j) as ex:
        for src, res in ex.map(lambda f: check(f, only), args.files):
            if res is None:
                print(f"{src}: COMPILE FAILED", file=sys.stderr)
                continue
            for name, kind, off, ours, orig in res:
                print(f"{name}\t{kind}\t0x{off:x}\tours {ours}\torig {orig}\t{src}")


if __name__ == "__main__":
    main()
