#!/usr/bin/env python3
"""Derive data section split ranges for units from their compiled objects.

Each unit needs a .text split and a compiled object in build/. Data symbols of
the object are located in the DOL either by following relocations from the
unit's functions to the original instructions, or by global name lookup in
symbols.txt. The covered range per section is printed as a splits.txt block.

usage: tools/derive_data_splits.py unit [unit ...]
       (unit = path without extension, e.g. dolphin/gx/GXFrameBuf)
"""
import collections
import re
import sys

APPLY_NAMES = "--apply-names" in sys.argv
sys.argv, units = sys.argv[:1], [a for a in sys.argv[1:] if not a.startswith("--")]
exec(open("tools/resolve_externs.py").read().split("\ndef main")[0])

DATA_SECS = [".rodata", ".data", ".bss", ".sdata", ".sbss", ".sdata2", ".sbss2"]
ALIGN = 4
SECBOUNDS = {}
NAMES = []


def locate(unit, lo, hi, words, by_name, sym_sizes):
    names, syms, rels = read_elf(f"build/{VERSION}/src/{unit}.o")
    secsize = elf_section_sizes(f"build/{VERSION}/src/{unit}.o")
    ti = names.index(".text")
    place = {}
    for n, v, sz, info, sh in syms:
        if sh == ti and (info & 0xF) == 2:
            c = [a for a in by_name.get(n, []) if lo <= a < hi]
            if len(c) == 1:
                place[v] = (c[0], sz)
    found = collections.defaultdict(collections.Counter)  # sym index -> addr votes
    whole = collections.defaultdict(set)
    ha = {}
    for off, si, rt, add in sorted(rels.get(ti, [])):
        f = [(v, a) for v, (a, sz) in place.items() if v <= off < v + sz]
        if not f:
            continue
        v, a = f[0]
        ia = a + ((off - v) & ~3)
        w = words.get(ia)
        sname, sval, ssz, sinfo, sh = syms[si]
        if w is None or sh == 0 or sh >= len(names) or names[sh] not in DATA_SECS:
            continue
        key = (si, add)
        if rt == 109:
            ra = (w >> 16) & 0x1F
            tgt = (R13 if ra == 13 else R2 if ra == 2 else 0) + sext(w & 0xFFFF, 16)
        elif rt == 6:
            ha[key] = w & 0xFFFF
            continue
        elif rt == 4 and key in ha:
            tgt = (ha[key] << 16) + sext(w & 0xFFFF, 16)
        else:
            continue
        b = SECBOUNDS.get(names[sh])
        if not b or not (b[0] <= tgt < b[1]):
            continue
        if (sinfo & 0xF) == 3 or sname.startswith("..."):
            # section symbol: the code addresses the whole section from here
            whole[names[sh]].add(tgt - (sval + add))
        found[(names[sh], sval + add)][tgt] += 1
    # section-relative offset -> DOL address, per section
    secmap = collections.defaultdict(dict)
    for (sec, off), c in found.items():
        secmap[sec][off] = c.most_common(1)[0][0]
    for n, v, sz, info, sh in syms:
        if 0 < sh < len(names) and names[sh] in DATA_SECS and n and (info >> 4) == 1:
            c = by_name.get(n, [])
            if len(c) == 1:
                secmap[names[sh]][v] = c[0]
    # follow pointers stored in mapped data (e.g. version string pointers in .sdata)
    for si_sec, lst in rels.items():
        src = names[si_sec]
        if src not in DATA_SECS or src not in secmap:
            continue
        for off, si, rt, add in lst:
            if rt != 1:
                continue
            # the object symbol holding the pointer must itself be mapped
            cont = [v for n, v, sz, info, sh in syms if 0 < sh < len(names) and names[sh] == src and n and v <= off < v + sz]
            if not cont or cont[0] not in secmap[src]:
                continue
            o = cont[0]
            w = words.get(secmap[src][o] + (off - o))
            sname, sval, ssz, sinfo, sh = syms[si]
            if w is None or not (0 < sh < len(names)) or names[sh] not in DATA_SECS:
                continue
            b = SECBOUNDS.get(names[sh])
            if b and b[0] <= w - add < b[1] + 0x1000:
                secmap[names[sh]].setdefault(sval + add, w)
    for n, v, sz, info, sh in syms:
        if 0 < sh < len(names) and names[sh] in DATA_SECS and n and not n.startswith(("@", "...")):
            a = secmap.get(names[sh], {}).get(v)
            if a is not None:
                NAMES.append((a, n, "local" if (info >> 4) == 0 else "global"))
    # extend each mapped offset to the size of the object symbol containing it
    ranges = {}
    for sec, m in secmap.items():
        lo_a, hi_a = None, None
        sec_size = secsize[sec]
        offs = sorted({v for n, v, sz, info, sh in syms if 0 < sh < len(names) and names[sh] == sec and n})
        sec_syms = []
        for n, v, sz, info, sh in syms:
            if 0 < sh < len(names) and names[sh] == sec and n:
                if not sz:  # e.g. @stringBase0: extends to the next symbol
                    sz = min([o for o in offs if o > v] + [sec_size]) - v
                if sz:
                    sec_syms.append((v, sz))
        sec_syms.sort()
        for off, addr in m.items():
            cont = [(v, sz) for v, sz in sec_syms if v <= off < v + sz]
            if cont:
                v, sz = cont[0]
                s, e = addr - (off - v), addr - (off - v) + sz
            else:
                s, e = addr, addr + 1
            lo_a = s if lo_a is None else min(lo_a, s)
            hi_a = e if hi_a is None else max(hi_a, e)
        for base in whole.get(sec, ()):
            lo_a = min(lo_a, base)
            hi_a = max(hi_a, base + sec_size)
        # include the rest of the DOL symbol that ends the range
        hi_a = max(hi_a, sym_end(sec, hi_a - 1, sym_sizes))
        ranges[sec] = (lo_a, hi_a)
    return ranges


def elf_section_sizes(path):
    d = open(path, "rb").read()
    shoff = struct.unpack(">I", d[0x20:0x24])[0]
    shentsize, shnum, shstrndx = struct.unpack(">HHH", d[0x2E:0x34])
    secs = [struct.unpack(">10I", d[shoff + i * shentsize : shoff + i * shentsize + 40]) for i in range(shnum)]
    out = {}
    for s in secs:
        o = secs[shstrndx][4] + s[0]
        out.setdefault(d[o : d.index(b"\0", o)].decode("latin1"), s[5])
    return out


def sym_end(sec, addr, sym_sizes):
    best = addr + 1
    for a, sz in sym_sizes.get(sec, []):
        if a <= addr < a + sz:
            best = a + sz
    return best


def main():
    words = read_dol(DOL)
    by_name = collections.defaultdict(list)
    sym_sizes = collections.defaultdict(list)
    for line in open(SYMBOLS):
        m = re.match(r"(\S+) = (\S+):0x([0-9A-F]+); // \S+ size:0x([0-9A-F]+)", line)
        if m:
            by_name[m.group(1)].append(int(m.group(3), 16))
            sym_sizes[m.group(2)].append((int(m.group(3), 16), int(m.group(4), 16)))
    for sec, lst in sym_sizes.items():
        SECBOUNDS[sec] = (min(a for a, sz in lst), max(a + sz for a, sz in lst))
    texts = load_text_splits()
    for unit in units:
        lo, hi = texts[unit]
        r = locate(unit, lo, hi, words, by_name, sym_sizes)
        print(f"{unit}:")
        print(f"\t.text       start:0x{lo:08X} end:0x{hi:08X}")
        for sec in DATA_SECS:
            if sec in r:
                s, e = r[sec]
                e = (e + ALIGN - 1) & ~(ALIGN - 1)
                print(f"\t{sec:<11} start:0x{s:08X} end:0x{e:08X}")
    if APPLY_NAMES:
        lines = open(SYMBOLS).read().split("\n")
        at = {}
        for i, l in enumerate(lines):
            m = re.match(r"(lbl_[0-9A-F]{8}) = \S+:0x([0-9A-F]+);", l)
            if m:
                at[int(m.group(2), 16)] = i
        taken = set(re.findall(r"^(\S+) = ", "\n".join(lines), re.M))
        for a, n, scope in NAMES:
            i = at.get(a)
            if i is None or (scope == "global" and n in taken):
                continue
            l = re.sub(r"^\S+ = ", n + " = ", lines[i])
            l = re.sub(r" scope:\w+", "", l) + f" scope:{scope}"
            lines[i] = l
            taken.add(n)
            print(f"# renamed {a:08X} -> {n}", file=sys.stderr)
        open(SYMBOLS, "w").write("\n".join(lines))


main()
