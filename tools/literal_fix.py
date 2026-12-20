#!/usr/bin/env python3
"""Replace float literals with the DOL's named constants.

A function that uses a float literal gets a compiler-generated constant in its
unit's .sdata2, which keeps a carved unit from linking (the constant belongs
to the original translation unit's pool). This tool finds, for each .sdata2
constant a unit's object uses, the address the original instruction loads
from, and replaces the matching literal in the source with the symbols.txt
name of that address (declared `extern const f32/f64`). The int-to-float
conversion constant (0x4330000080000000) has no literal and is left alone.

Needs a current build. Prints what it changed; check the result with a build.

usage: tools/literal_fix.py [--apply] unit...   (unit = fepor/auto/text_XXXXXXXX)
"""
import os
import re
import struct
import sys

exec(open("tools/resolve_externs.py").read().split("\ndef main")[0])
APPLY = "--apply" in sys.argv
units = [a for a in sys.argv[1:] if not a.startswith("--")]
MAGIC = (bytes.fromhex("4330000080000000"), bytes.fromhex("4330000000000000"))


def elf_secs(path):
    d = open(path, "rb").read()
    shoff = struct.unpack(">I", d[0x20:0x24])[0]
    shentsize, shnum, shstrndx = struct.unpack(">HHH", d[0x2E:0x34])
    return d, [struct.unpack(">10I", d[shoff + i * shentsize : shoff + i * shentsize + 40]) for i in range(shnum)]


words = read_dol(DOL)
text_addr = {}
sd2_name = {}
for line in open(SYMBOLS):
    m = re.match(r"(\S+) = (\S+):0x([0-9A-F]+);", line)
    if not m:
        continue
    a = int(m.group(3), 16)
    if m.group(2) == ".text":
        text_addr[m.group(1)] = a
    elif m.group(2) in (".sdata2", ".sdata", ".rodata", ".data"):
        sd2_name[a] = m.group(1)

LIT = re.compile(r"(?<![\w.])(-\s*)?(\d+\.\d*(?:[eE][-+]?\d+)?|\.\d+(?:[eE][-+]?\d+)?|\d+[eE][-+]?\d+)([fF]?)(?![\w.])")


def f32(v):
    return struct.pack(">f", v)


def f64(v):
    return struct.pack(">d", v)


for u in units:
    obj = f"build/{VERSION}/src/{u}.o"
    names, syms, rels = read_elf(obj)
    if ".sdata2" not in names:
        continue
    d, secs = elf_secs(obj)
    si2 = names.index(".sdata2")
    sdata = d[secs[si2][4] : secs[si2][4] + secs[si2][5]]
    ti = names.index(".text")
    funcs = [(v, sz, re.sub(r"__F.*", "", n)) for n, v, sz, info, sh in syms if sh == ti and (info & 0xF) == 2]
    consts = {}  # bytes -> name
    bad = None
    for off, si, rt, add in rels.get(ti, []):
        n, v, sz, info, sh = syms[si]
        if sh != si2:
            continue
        o = v + add
        f = [(fv, fn) for fv, fsz, fn in funcs if fv <= off < fv + fsz]
        if not f or f[0][1] not in text_addr or rt != 109:
            bad = "unknown reference"
            break
        w = words.get(text_addr[f[0][1]] + ((off - f[0][0]) & ~3))
        if w is None or (w >> 16) & 0x1F != 2:
            bad = "not r2-relative in the DOL"
            break
        tgt = R2 + sext(w & 0xFFFF, 16)
        nm = sd2_name.get(tgt)
        size = sz or (8 if sdata[o : o + 8] in MAGIC else 4)
        val = sdata[o : o + size]
        if val in MAGIC:
            continue
        if nm is None:
            bad = f"no name at {tgt:08X}"
            break
        if struct.pack(">I", words.get(tgt, 0)) != val[:4]:
            bad = f"value differs at {tgt:08X}"
            break
        if consts.get(val, nm) != nm:
            bad = "one value, two names"
            break
        consts[val] = nm
    if bad or not consts:
        print(f"{u}: skipped ({bad or 'no literal constants'})")
        continue
    path = [p for p in (f"src/{u}.c", f"src/{u}.cpp") if os.path.exists(p)][0]
    src = open(path, encoding="latin1").read()
    used = {}

    cur = [""]

    def repl(m):
        neg, num, suf = m.group(1), m.group(2), m.group(3)
        if neg:
            before = cur[0][: m.start()].rstrip()
            if not (before == "" or before[-1] in "(=,?:[{;" or re.search(r"\breturn$", before)):
                # binary minus: leave it and only replace the number
                lit = LIT.match(cur[0], m.start() + len(neg))
                r = repl(lit)
                return neg + r
        v = float(num)
        sign = -1.0 if neg else 1.0
        for cand in ([f32(sign * v)] if suf else [f32(sign * v), f64(sign * v)]):
            if cand in consts:
                used[consts[cand]] = len(cand)
                return consts[cand]
        if neg:  # maybe the constant is the positive value
            for cand in ([f32(v)] if suf else [f32(v), f64(v)]):
                if cand in consts:
                    used[consts[cand]] = len(cand)
                    return m.group(1) + consts[cand]
        return m.group(0)

    # only touch code inside function bodies (not #pragma lines or comments)
    out = []
    for line in src.split("\n"):
        if line.lstrip().startswith("#") or line.lstrip().startswith("//"):
            out.append(line)
        else:
            cur[0] = line
            out.append(LIT.sub(repl, line))
    new = "\n".join(out)
    if not used:
        print(f"{u}: no literal found for {sorted(consts.values())}")
        continue
    decls = "".join(
        f"extern const {'f32' if sz == 4 else 'f64'} {nm};\n" for nm, sz in sorted(used.items()) if not re.search(rf"\b{nm}\b", src)
    )
    # declarations go after the first #include line
    m = re.search(r"^#include[^\n]*\n", new, re.M)
    pos = m.end() if m else 0
    new = new[:pos] + decls + new[pos:]
    print(f"{u}: {len(used)} constants named ({', '.join(sorted(used))})")
    if APPLY:
        open(path, "w", encoding="latin1").write(new)
