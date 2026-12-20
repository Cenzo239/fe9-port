#!/usr/bin/env python3
"""Name DOL symbols from the external references of compiled objects.

For every compiled unit object, each relocation against an undefined symbol is
followed to the matching instruction in the original DOL to find the address it
targets. Auto-named symbols (fn_/lbl_) at that address are renamed in
symbols.txt.

usage: tools/resolve_externs.py [--apply]
"""
import collections
import json
import re
import struct
import sys

VERSION = "GFEE01"
SYMBOLS = f"config/{VERSION}/symbols.txt"
SPLITS = f"config/{VERSION}/splits.txt"
DOL = f"orig/{VERSION}/sys/main.dol"
R13 = 0x8036EDA0
R2 = 0x80370B60


def sext(v, bits):
    return v - (1 << bits) if v & (1 << (bits - 1)) else v


def read_dol(path):
    d = open(path, "rb").read()
    offs = struct.unpack(">18I", d[0:0x48])
    addrs = struct.unpack(">18I", d[0x48:0x90])
    sizes = struct.unpack(">18I", d[0x90:0xD8])
    words = {}
    for i in range(18):
        for o in range(0, sizes[i], 4):
            words[addrs[i] + o] = struct.unpack(">I", d[offs[i] + o : offs[i] + o + 4])[0]
    return words


def read_elf(path):
    d = open(path, "rb").read()
    shoff = struct.unpack(">I", d[0x20:0x24])[0]
    shentsize, shnum, shstrndx = struct.unpack(">HHH", d[0x2E:0x34])
    secs = [struct.unpack(">10I", d[shoff + i * shentsize : shoff + i * shentsize + 40]) for i in range(shnum)]

    def cstr(off):
        return d[off : d.index(b"\0", off)].decode("latin1")

    names = [cstr(secs[shstrndx][4] + s[0]) for s in secs]
    syms = []
    for s in secs:
        if s[1] == 2:
            strtab = secs[s[6]][4]
            for j in range(s[5] // 16):
                o = s[4] + j * 16
                nm, val, size, info, other, shndx = struct.unpack(">IIIBBH", d[o : o + 16])
                syms.append((cstr(strtab + nm), val, size, info, shndx))
    rels = collections.defaultdict(list)
    for s in secs:
        if s[1] == 4:
            for j in range(s[5] // 12):
                o = s[4] + j * 12
                off, info, add = struct.unpack(">IIi", d[o : o + 12])
                rels[s[7]].append((off, info >> 8, info & 0xFF, add))
    return names, syms, rels


def load_symbols():
    out = []
    for line in open(SYMBOLS):
        m = re.match(r"(\S+) = (\S+):0x([0-9A-F]+);", line)
        if m:
            out.append((m.group(1), m.group(2), int(m.group(3), 16)))
    return out


def load_text_splits():
    res = {}
    cur = None
    for line in open(SPLITS):
        m = re.match(r"^(\S+\.(?:c|cp|cpp|C|s)):", line)
        if m:
            cur = m.group(1).rsplit(".", 1)[0]
        m = re.match(r"\s+\.text\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", line)
        if m and cur:
            res[cur] = (int(m.group(1), 16), int(m.group(2), 16))
    return res


def main():
    apply = "--apply" in sys.argv
    words = read_dol(DOL)
    symbols = load_symbols()
    by_name = collections.defaultdict(list)
    by_addr = collections.defaultdict(list)
    for n, sec, a in symbols:
        by_name[n].append(a)
        by_addr[a].append(n)
    texts = load_text_splits()
    found = collections.defaultdict(collections.Counter)
    for unit, (lo, hi) in texts.items():
        path = f"build/{VERSION}/src/{unit}.o"
        try:
            names, syms, rels = read_elf(path)
        except FileNotFoundError:
            continue
        for ti, nm in enumerate(names):
            if nm != ".text":
                continue
            funcs = [(v, sz, n) for n, v, sz, info, sh in syms if sh == ti and (info & 0xF) == 2]
            place = {}
            for v, sz, n in funcs:
                cands = [a for a in by_name.get(n, []) if lo <= a < hi]
                if len(cands) == 1:
                    place[v] = (cands[0], sz)
            ha = {}
            for off, si, rt, add in sorted(rels.get(ti, [])):
                f = [(v, a) for v, (a, sz) in place.items() if v <= off < v + sz]
                if not f:
                    continue
                v, a = f[0]
                ia = a + ((off - v) & ~3)
                w = words.get(ia)
                if w is None:
                    continue
                sname, sval, ssz, sinfo, sshndx = syms[si]
                if sshndx != 0 or not sname:
                    continue
                key = (si, add)
                if rt in (10, 18):
                    tgt = ia + sext(w & 0x3FFFFFC, 26)
                elif rt == 109:
                    ra = (w >> 16) & 0x1F
                    tgt = (R13 if ra == 13 else R2 if ra == 2 else 0) + sext(w & 0xFFFF, 16)
                elif rt == 6:
                    ha[key] = w & 0xFFFF
                    continue
                elif rt == 4 and key in ha:
                    tgt = (ha[key] << 16) + sext(w & 0xFFFF, 16)
                else:
                    continue
                found[sname][tgt - add] += 1
    renames = {}
    for n, c in sorted(found.items()):
        (a, cnt), = c.most_common(1)
        if len(c) > 1:
            print(f"# ambiguous {n}: {dict((hex(k), v) for k, v in c.items())}")
        cur = by_addr.get(a, [])
        if n in cur:
            continue
        if n in by_name:
            print(f"# {n} already defined at {[hex(x) for x in by_name[n]]}, refs point to {a:08X}")
            continue
        auto = [x for x in cur if re.match(r"(fn|lbl)_[0-9A-F]{8}$", x)]
        if cur and not auto:
            print(f"# {a:08X} is named {cur}, refs call it {n}")
            continue
        renames[a] = (auto[0] if auto else None, n)
        print(f"{a:08X} {auto[0] if auto else '-'} -> {n}")
    if apply:
        lines = open(SYMBOLS).read().split("\n")
        idx = {}
        for i, l in enumerate(lines):
            m = re.match(r"(\S+) = (\S+):0x([0-9A-F]+);", l)
            if m:
                idx[m.group(1)] = i
        for a, (old, new) in renames.items():
            if old is None:
                continue
            i = idx[old]
            l = lines[i].replace(old + " = ", new + " = ", 1)
            if "scope:" not in l:
                l += " scope:global"
            lines[i] = l
        open(SYMBOLS, "w").write("\n".join(lines))


main()
