#!/usr/bin/env python3
"""Give carved units their .sdata2 range when their constants line up.

For each unit whose compiled object has a .sdata2 section, find where its
functions' original instructions point into .sdata2. If all references agree
on one base address, the DOL holds exactly the object's .sdata2 bytes there,
and no other unit's asm references a symbol inside that range, the range is
added to the unit's split in splits.txt. Prints the units that fit.

usage: tools/sdata2_fit.py [--apply] unit...   (unit = fepor/auto/text_XXXXXXXX)
"""
import glob
import re
import struct
import sys

exec(open("tools/resolve_externs.py").read().split("\ndef main")[0])
APPLY = "--apply" in sys.argv
units = [a for a in sys.argv[1:] if not a.startswith("--")]


def elf_secs(path):
    d = open(path, "rb").read()
    shoff = struct.unpack(">I", d[0x20:0x24])[0]
    shentsize, shnum, shstrndx = struct.unpack(">HHH", d[0x2E:0x34])
    secs = [struct.unpack(">10I", d[shoff + i * shentsize : shoff + i * shentsize + 40]) for i in range(shnum)]
    return d, secs


words = read_dol(DOL)
addr = {}
sdata2_syms = []
for line in open(SYMBOLS):
    m = re.match(r"(\S+) = (\S+):0x([0-9A-F]+);(.*)", line)
    if not m:
        continue
    a = int(m.group(3), 16)
    if m.group(2) == ".text":
        addr[m.group(1)] = a
    elif m.group(2) == ".sdata2":
        sdata2_syms.append((a, m.group(1)))

# which asm files reference which symbols
refs = {}
for path in glob.glob(f"build/{VERSION}/asm/**/*.s", recursive=True):
    for name in set(re.findall(r"\b(lbl_8036[0-9A-F]{4}|@\d+)\b", open(path).read())):
        refs.setdefault(name, set()).add(path)

splits = open(SPLITS).read()
taken = [(int(a, 16), int(b, 16)) for a, b in re.findall(r"\.sdata2\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", splits)]
fits = []
for u in units:
    obj = f"build/{VERSION}/src/{u}.o"
    names, syms, rels = read_elf(obj)
    if ".sdata2" not in names:
        continue
    d, secs = elf_secs(obj)
    si2 = names.index(".sdata2")
    sec = secs[si2]
    data = d[sec[4] : sec[4] + sec[5]]
    align = max(sec[8], 1)
    ti = names.index(".text")
    funcs = [(v, sz, re.sub(r"__F.*", "", n)) for n, v, sz, info, sh in syms if sh == ti and (info & 0xF) == 2]
    base = set()
    bad = None
    for off, si, rt, add in rels.get(ti, []):
        n, v, sz, info, sh = syms[si]
        if sh != si2:
            continue
        f = [(fv, fn) for fv, fsz, fn in funcs if fv <= off < fv + fsz]
        if not f or f[0][1] not in addr:
            bad = "no function"
            break
        ia = addr[f[0][1]] + ((off - f[0][0]) & ~3)
        w = words.get(ia)
        if rt != 109 or w is None or (w >> 16) & 0x1F != 2:
            bad = f"reloc type {rt}"
            break
        tgt = R2 + sext(w & 0xFFFF, 16)
        base.add(tgt - (v + add))
    if bad or len(base) != 1:
        print(f"{u}: no ({bad or 'bases ' + str(len(base))})")
        continue
    b = base.pop()
    if b % align:
        print(f"{u}: no (base {b:08X} not aligned to {align})")
        continue
    if any(bytes(struct.pack(">I", words.get(b + o, 0xFFFFFFFF))) != data[o : o + 4] for o in range(0, len(data), 4)):
        print(f"{u}: no (bytes differ at {b:08X})")
        continue
    e = b + len(data)
    if any(lo < e and b < hi for lo, hi in taken):
        print(f"{u}: no (range taken)")
        continue
    own = f"build/{VERSION}/asm/{u}.s"
    inside = [n for a, n in sdata2_syms if b <= a < e]
    ext = [n for n in inside if refs.get(n, set()) - {own}]
    if ext:
        print(f"{u}: no ({ext[0]} used elsewhere)")
        continue
    print(f"{u}: fits {b:08X}-{e:08X}")
    fits.append((u, b, e))
    taken.append((b, e))
if APPLY:
    for u, b, e in fits:
        splits = re.sub(
            rf"({re.escape(u)}\.(?:c|cpp):\n\t\.text[^\n]*\n)",
            lambda m: m.group(1) + f"\t.sdata2     start:0x{b:08X} end:0x{e:08X}\n",
            splits,
        )
    open(SPLITS, "w").write(splits)
print("fit:", " ".join(u for u, b, e in fits))
