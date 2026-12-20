#!/usr/bin/env python3
"""Name auto-named DOL functions inside a unit's .text split.

For each unit with a compiled object, functions of the object that have no
symbol of the same name in the unit's address range are compared (with
relocated fields masked) against the fn_ symbols in that range. A unique,
equally sized match is renamed in symbols.txt.

usage: tools/name_in_units.py [unit-substring]
"""
import collections
import re
import struct
import sys

flt = sys.argv[1] if len(sys.argv) > 1 else ""
sys.argv = sys.argv[:1]
exec(open("tools/resolve_externs.py").read().split("\ndef main")[0])


def mask_for(rtype):
    if rtype in (10, 18):
        return 0xFC000003
    if rtype in (11, 14, 15, 16):
        return 0xFFFF0003
    if rtype == 109:
        return 0xFFE00000
    if rtype == 1:
        return 0
    return 0xFFFF0000


def main():
    words = read_dol(DOL)
    lines = open(SYMBOLS).read().split("\n")
    funcs = []
    for i, l in enumerate(lines):
        m = re.match(r"(\S+) = \.text:0x([0-9A-F]+); // type:function size:0x([0-9A-F]+)", l)
        if m:
            funcs.append((int(m.group(2), 16), int(m.group(3), 16), m.group(1), i))
    addr_of = collections.defaultdict(set)
    for l in lines:
        m = re.match(r"(\S+) = \S+:0x([0-9A-F]+);", l)
        if m:
            addr_of[m.group(1)].add(int(m.group(2), 16))
    renamed = 0
    for unit, (lo, hi) in load_text_splits().items():
        if flt not in unit:
            continue
        path = f"build/{VERSION}/src/{unit}.o"
        try:
            d = open(path, "rb").read()
            names, syms, rels = read_elf(path)
        except FileNotFoundError:
            continue
        shoff = struct.unpack(">I", d[0x20:0x24])[0]
        shentsize = struct.unpack(">H", d[0x2E:0x30])[0]
        ti = names.index(".text")
        sec = struct.unpack(">10I", d[shoff + ti * shentsize : shoff + ti * shentsize + 40])
        tdata = d[sec[4] : sec[4] + sec[5]]
        masks = {off & ~3: mask_for(rt) for off, si, rt, add in rels.get(ti, [])}
        in_range = [f for f in funcs if lo <= f[0] < hi]
        have = {f[2] for f in in_range}
        for n, v, sz, info, sh in syms:
            if sh != ti or (info & 0xF) != 2 or not sz or n in have:
                continue
            pat = []
            for o in range(v, v + sz, 4):
                w = struct.unpack(">I", tdata[o : o + 4])[0]
                m = masks.get(o, 0xFFFFFFFF)
                pat.append((w & m, m))
            frels = [(off - v, si, rt) for off, si, rt, add in rels.get(ti, []) if v <= off < v + sz and add == 0]

            def targets_agree(a):
                # relocations to symbols already named in the DOL must hit them
                for o, si, rt in frels:
                    tn = syms[si][0]
                    if tn not in addr_of:
                        continue
                    w = words[a + (o & ~3)]
                    if rt in (10, 18):
                        t = a + (o & ~3) + sext(w & 0x3FFFFFC, 26)
                    elif rt == 109:
                        ra = (w >> 16) & 0x1F
                        t = (R13 if ra == 13 else R2 if ra == 2 else 0) + sext(w & 0xFFFF, 16)
                    else:
                        continue
                    if t not in addr_of[tn]:
                        return False
                return True

            cands = [
                f
                for f in in_range
                if f[1] == sz
                and f[2].startswith("fn_")
                and all((words[f[0] + 4 * k] & m) == w for k, (w, m) in enumerate(pat))
                and targets_agree(f[0])
            ]
            if len(cands) == 1:
                a, s, old, i = cands[0]
                scope = "local" if (info >> 4) == 0 else "global"
                lines[i] = re.sub(r"^\S+ = ", n + " = ", lines[i])
                if "scope:" not in lines[i]:
                    lines[i] += f" scope:{scope}"
                in_range.remove(cands[0])
                print(f"{unit}: {old} -> {n}")
                renamed += 1
    open(SYMBOLS, "w").write("\n".join(lines))
    print("renamed", renamed)


main()
