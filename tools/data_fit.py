#!/usr/bin/env python3
"""Give fully matching units the data ranges their objects define.

A unit whose object has data sections (.rodata, .data, .sdata, .sdata2, .bss,
.sbss) can only link when splits.txt hands it the matching DOL ranges. For
each data section of the object this tool works out where the original code
points to it: the unit's .text lines up with its split, so every relocation
from .text into the section gives one address (from the original lis/addi,
sda21 or lwz/stw instruction), and relocations from an already placed data
section give more (from the DOL words). When all agree on one base, the DOL
bytes there equal the object's (relocated words are checked against the
symbols they point to), the range is free in splits.txt and no symbol inside
it is used by another unit's asm, the range is added to the unit's split.

Sections the code never points to are reported as 'unplaced'; the linker
drops unreferenced data, so those units may link anyway.

Needs a current build. Without --apply it only prints the plan.

usage: tools/data_fit.py [--apply] unit...   (unit = fepor/auto/text_XXXXXXXX, gba/GBARead, ...)
"""
import collections
import glob
import re
import struct
import sys

exec(open("tools/resolve_externs.py").read().split("\ndef main")[0])
APPLY = "--apply" in sys.argv
units = [a for a in sys.argv[1:] if not a.startswith("--")]
DATA = (".rodata", ".data", ".sdata", ".sdata2", ".bss", ".sbss", ".sbss2")
ORDER = (".init", ".text", ".ctors", ".dtors", ".rodata", ".data", ".bss", ".sdata", ".sbss", ".sdata2", ".sbss2")
R_ADDR32, R_LO, R_HI, R_HA, R_SDA21 = 1, 4, 5, 6, 109


def elf_secs(path):
    d = open(path, "rb").read()
    shoff = struct.unpack(">I", d[0x20:0x24])[0]
    shentsize, shnum, shstrndx = struct.unpack(">HHH", d[0x2E:0x34])
    return d, [struct.unpack(">10I", d[shoff + i * shentsize : shoff + i * shentsize + 40]) for i in range(shnum)]


words = read_dol(DOL)
sym_addr = {}
by_sec = collections.defaultdict(list)
for line in open(SYMBOLS):
    m = re.match(r"(\S+) = (\S+):0x([0-9A-F]+);", line)
    if m:
        a = int(m.group(3), 16)
        sym_addr[m.group(1)] = a
        by_sec[m.group(2)].append((a, m.group(1)))

bounds = {}
for line in open(SYMBOLS):
    m = re.match(r"\S+ = (\S+):0x([0-9A-F]+);.*?size:0x([0-9A-F]+)", line)
    if m:
        a, z = int(m.group(2), 16), int(m.group(3), 16)
        lo, hi = bounds.get(m.group(1), (a, a + z))
        bounds[m.group(1)] = (min(lo, a), max(hi, a + z))
splits_txt = open(SPLITS).read()
split_of = {}  # unit -> {section: (start, end)}
cur = None
for line in splits_txt.splitlines():
    m = re.match(r"^(\S+)\.(?:c|cp|cpp|s):$", line)
    if m:
        cur = m.group(1)
        split_of[cur] = {}
        continue
    m = re.match(r"\s+(\S+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", line)
    if m and cur:
        split_of[cur][m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
taken = collections.defaultdict(list)
for u, ss in split_of.items():
    for s, r in ss.items():
        taken[s].append(r)

refs = collections.defaultdict(set)
DEF = re.compile(r"^\s*(\.obj|\.endobj|\.fn|\.endfn|\.sym|\.global|\.local|\.weak)\b|^\S+:\s*$")
for path in glob.glob(f"build/{VERSION}/asm/**/*.s", recursive=True):
    for line in open(path):
        if not DEF.match(line):
            for name in re.findall(r"\b(lbl_80[0-9A-F]{6}|@\d+|[A-Za-z_]\w*)\b", line.split("*/")[-1]):
                refs[name].add(path)


def byte(a):
    w = words.get(a & ~3)
    return None if w is None else (w >> (8 * (3 - (a & 3)))) & 0xFF


def fit(u):
    obj = f"build/{VERSION}/src/{u}.o"
    names, syms, rels = read_elf(obj)
    d, secs = elf_secs(obj)
    if ".text" not in names or ".text" not in split_of.get(u, {}):
        return None, "no text split"
    tstart = split_of[u][".text"][0]
    ti = names.index(".text")
    want = {i: names[i] for i, s in enumerate(secs) if names[i] in DATA and s[5] and names[i] not in split_of[u]}
    if not want:
        return {}, "nothing to place"
    cand = collections.defaultdict(set)
    hl = collections.defaultdict(lambda: [set(), set()])
    funcs = [(v, sz, re.sub(r"__F.*", "", n)) for n, v, sz, info, sh in syms if sh == ti and (info & 0xF) == 2]
    for off, si, rt, add in rels.get(ti, []):
        n, v, sz, info, sh = syms[si]
        if sh not in want:
            continue
        f = [(fv, fn) for fv, fsz, fn in funcs if fv <= off < fv + fsz]
        if not f or f[0][1] not in sym_addr:
            return None, "reloc outside a known function"
        w = words.get(sym_addr[f[0][1]] + ((off - f[0][0]) & ~3))
        if w is None:
            return None, "text outside DOL"
        if rt == R_SDA21:
            ra = (w >> 16) & 0x1F
            if ra not in (2, 13):
                return None, f"sda21 base r{ra}"
            cand[sh].add((R2 if ra == 2 else R13) + sext(w & 0xFFFF, 16) - (v + add))
        elif rt == R_LO:
            hl[(sh, v + add)][1].add(sext(w & 0xFFFF, 16))
        elif rt == R_HA:
            hl[(sh, v + add)][0].add(w & 0xFFFF)
        elif rt == R_HI:  # lis + ori: no carry from the low half
            hl[(sh, v + add)][0].add(("hi", w & 0xFFFF))
        else:
            return None, f"reloc type {rt}"
    for (sh, va), (his, los) in hl.items():
        if len(his) != 1 or len(los) != 1:
            return None, f"{names[sh]} ha/lo pairs {len(his)}/{len(los)}"
        hi, lo = his.pop(), los.pop()
        cand[sh].add(((hi[1] << 16) + (lo & 0xFFFF) if isinstance(hi, tuple) else (hi << 16) + lo) - va)
    base = {}
    for sh, c in cand.items():
        if len(c) != 1:
            return None, f"{names[sh]} bases {len(c)}"
        base[sh] = c.pop()
    # data sections pointed to only from other data sections
    changed = True
    while changed:
        changed = False
        for ds, b in list(base.items()):
            for off, si, rt, add in rels.get(ds, []):
                n, v, sz, info, sh = syms[si]
                if sh in want and sh not in base and rt == R_ADDR32 and words.get(b + off) is not None:
                    base[sh] = words[b + off] - (v + add)
                    changed = True
    out = {}
    for sh, sname in want.items():
        if sh not in base:
            continue
        b = base[sh]
        s = secs[sh]
        size, align = s[5], max(s[8], 1)
        if b % align:
            return None, f"{sname} base {b:08X} not aligned to {align}"
        if s[1] == 1:  # PROGBITS: compare bytes, relocated words against their targets
            data = bytearray(d[s[4] : s[4] + size])
            for off, si, rt, add in rels.get(sh, []):
                n, v, sz, info, tsh = syms[si]
                if rt != R_ADDR32:
                    return None, f"{sname} data reloc type {rt}"
                if tsh == 0:
                    if n not in sym_addr:
                        return None, f"{sname} points to unknown {n}"
                    t = sym_addr[n] + add
                elif tsh == ti:
                    f = [fn for fv, fsz, fn in funcs if fv <= v + add < fv + max(fsz, 1)]
                    if not f or f[0] not in sym_addr:
                        return None, f"{sname} points into text"
                    t = sym_addr[f[0]] + v + add - [fv for fv, fsz, fn in funcs if fn == f[0]][0]
                elif tsh in base:
                    t = base[tsh] + v + add
                else:
                    return None, f"{sname} points to unplaced {names[tsh]}"
                data[off : off + 4] = struct.pack(">I", t & 0xFFFFFFFF)
            for o in range(size):
                if byte(b + o) != data[o]:
                    return None, f"{sname} bytes differ at {b + o:08X}"
        e = b + size
        lo_s, hi_s = bounds.get(sname, (0, 0))
        if not (lo_s <= b and e <= hi_s):
            return None, f"{sname} range {b:08X}-{e:08X} outside the DOL section"
        if any(lo < e and b < hi for lo, hi in taken[sname]):
            return None, f"{sname} range {b:08X}-{e:08X} taken"
        own = f"build/{VERSION}/asm/{u}.s"
        inside = [n for a, n in by_sec[sname] if b <= a < e]
        ext = [n for n in inside if refs.get(n, set()) - {own}]
        if ext:
            return None, f"{sname} {ext[0]} used elsewhere"
        out[sname] = (b, e)
    left = sorted(set(want.values()) - set(out))
    return out, ("unplaced " + " ".join(left)) if left else "ok"


fits = {}
for u in units:
    try:
        out, why = fit(u)
    except (FileNotFoundError, ValueError) as ex:
        out, why = None, f"error {ex}"
    if out is None:
        print(f"{u}: no ({why})")
        continue
    print(f"{u}: {why} " + " ".join(f"{s} {b:08X}-{e:08X}" for s, (b, e) in out.items()))
    if out:
        fits[u] = out
        for s, r in out.items():
            taken[s].append(r)

if APPLY and fits:
    lines = splits_txt.split("\n")
    res, i = [], 0
    while i < len(lines):
        m = re.match(r"^(\S+)\.(?:c|cp|cpp|s):$", lines[i])
        if m and m.group(1) in fits:
            u = m.group(1)
            res.append(lines[i])
            i += 1
            ent = []
            while i < len(lines) and lines[i].startswith("\t"):
                ent.append(lines[i])
                i += 1
            for s, (b, e) in fits[u].items():
                ent.append(f"\t{s:<11s} start:0x{b:08X} end:0x{e:08X}")
            ent.sort(key=lambda l: ORDER.index(l.split()[0]) if l.split()[0] in ORDER else 99)
            res += ent
            continue
        res.append(lines[i])
        i += 1
    open(SPLITS, "w").write("\n".join(res))
print("fit:", " ".join(fits))
