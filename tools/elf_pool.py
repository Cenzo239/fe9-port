#!/usr/bin/env python3
"""Share literal pools between a compiled unit and the rest of the DOL.

The original compiler pooled each translation unit's literals (floats, the
int-to-float constant, ...) once per TU. A unit compiled on its own from part
of a TU pools them again: the literals its own functions use first are part of
its data (and the neighbours' asm refers to them by their DOL names), while
literals an earlier part of the TU used first are duplicates of data that
lives elsewhere. config/GFEE01/data_pool.txt lists, per unit, how the
compiled object is joined to the original pool:

  <unit> export <section> 0x<offset> <name>
      the object's data at <offset> (counted after the imports below) gets a
      global alias <name> (its DOL name), so code outside the unit that uses
      it links against it
  <unit> import <section> 0x<offset> <name>
      the object's literal at <offset> is a duplicate of the DOL's <name>:
      it is dropped from the section and every relocation against it points
      at <name> instead (the remaining literals keep their order and are laid
      out again with their alignment); <offset> is the compiler's
  <unit> align <section> 0x<alignment> -
      the section's alignment (the part of the original TU's section this unit
      starts with was not aligned to the compiler's default section alignment)

Code bytes and relocation types are left alone; the MWCC .comment entries (one per symbol)
are extended for the symbols this adds.

usage: tools/elf_pool.py <object> <unit> [<data_pool.txt>]   (rewrites <object> in place)
As a module: layout(items, imports) gives the new offsets (shared with tools/place_data.py).
"""
import struct
import sys

SHN_ABS = 0xFFF1


def align_up(x, a):
    return (x + a - 1) & ~(a - 1)


def layout(items, drop):
    """items: [(offset, size, align)] in offset order; drop: set of offsets.
    Returns ({old offset: new offset} for kept items, new section size)."""
    cur, out = 0, {}
    for off, size, al in items:
        if off in drop:
            continue
        cur = align_up(cur, al)
        out[off] = cur
        cur += size
    return out, cur


def _items(syms, si, cmt_of):
    """[(offset, size, align)] of the data objects defined in section si, in offset order
    (align from the MWCC .comment entry, else 8 for a multiple of 8 bytes, else 4)."""
    al = {}
    for i, s in enumerate(syms):
        if s[5] == si and s[2] and (s[3] & 0xF) in (0, 1):
            a = struct.unpack(">I", cmt_of(i)[:4])[0] or (8 if s[2] % 8 == 0 else 4)
            k = (s[1], s[2])
            al[k] = max(al.get(k, 1), a)
    return sorted((o, z, a) for (o, z), a in al.items())


def pool_items(path, secname):
    """_items() for a section of an object file on disk."""
    e = Elf(open(path, "rb").read())
    if secname not in e.names:
        return []
    symi = next(i for i, s in enumerate(e.sh) if s[1] == 2)
    syms = [struct.unpack(">IIIBBH", e.body[symi][j : j + 16]) for j in range(0, len(e.body[symi]), 16)]
    ci = e.names.index(".comment") if ".comment" in e.names else None
    c = e.body[ci] if ci is not None else b""

    def cmt_of(i):
        return c[0x2C + 8 * i : 0x2C + 8 * i + 8] if 0x2C + 8 * i + 8 <= len(c) else b"\0" * 8

    return _items(syms, e.index(secname), cmt_of)


def read_ops(path, unit):
    ops = []
    for line in open(path):
        f = line.split("#")[0].split()
        if len(f) == 5 and f[0] == unit:
            ops.append((f[2], f[1], int(f[3], 16), f[4]))
    return ops


class Elf:
    def __init__(self, data):
        self.d = bytearray(data)
        d = self.d
        self.shoff = struct.unpack(">I", d[0x20:0x24])[0]
        self.shentsize, self.shnum, self.shstrndx = struct.unpack(">HHH", d[0x2E:0x34])
        self.sh = [list(struct.unpack(">10I", d[self.shoff + i * 40 : self.shoff + i * 40 + 40])) for i in range(self.shnum)]
        self.body = [bytes(d[s[4] : s[4] + s[5]]) if s[1] != 8 else b"" for s in self.sh]
        strt = self.body[self.shstrndx]
        self.names = [strt[s[0] : strt.index(b"\0", s[0])].decode() for s in self.sh]

    def index(self, name):
        return self.names.index(name)

    def write(self):
        out = bytearray(self.d[:0x34])
        for i, s in enumerate(self.sh):
            if i == 0 or s[1] == 8:
                continue
            while len(out) % max(s[8], 4):
                out.append(0)
            s[4] = len(out)
            s[5] = len(self.body[i])
            out += self.body[i]
        while len(out) % 4:
            out.append(0)
        shoff = len(out)
        for s in self.sh:
            out += struct.pack(">10I", *s)
        out[0x20:0x24] = struct.pack(">I", shoff)
        return bytes(out)


def apply(path, unit, ops):
    e = Elf(open(path, "rb").read())
    symi = next(i for i, s in enumerate(e.sh) if s[1] == 2)
    stri = e.sh[symi][6]
    syms = [list(struct.unpack(">IIIBBH", e.body[symi][j : j + 16])) for j in range(0, len(e.body[symi]), 16)]
    strtab = bytearray(e.body[stri])
    ci = e.names.index(".comment") if ".comment" in e.names else None
    comment = bytearray(e.body[ci]) if ci is not None else None

    def name(s):
        return strtab[s[0] : strtab.index(b"\0", s[0])].decode("latin1")

    def add_sym(nm, value, size, info, shndx, cmt=b"\0" * 8):
        o = len(strtab)
        strtab.extend(nm.encode() + b"\0")
        syms.append([o, value, size, info, 0, shndx])
        if comment is not None:
            comment.extend(cmt)
        return len(syms) - 1

    def cmt_of(i):
        if comment is None or 0x2C + 8 * i + 8 > len(comment):
            return b"\0" * 8
        return bytes(comment[0x2C + 8 * i : 0x2C + 8 * i + 8])

    by_sec = {}
    for sec, kind, off, nm in ops:
        by_sec.setdefault(sec, []).append((kind, off, nm))
    for sec, sops in by_sec.items():
        si = e.index(sec)
        item_list = _items(syms, si, cmt_of)
        items = [(o, z) for o, z, al in item_list]
        size_of = dict(items)
        drop = {off: nm for kind, off, nm in sops if kind == "import"}
        for off in drop:
            if off not in size_of:
                sys.exit(f"elf_pool: {unit}: no literal at {sec}+0x{off:X} (data_pool.txt is stale)")
        new, new_size = layout(item_list, set(drop))
        if drop:
            if any(e.sh[k][1] == 4 and e.sh[k][7] == si for k in range(len(e.sh))):
                sys.exit(f"elf_pool: {unit}: {sec} has relocations of its own")
            old = e.body[si]
            if e.sh[si][1] == 8:
                body = b""
            else:
                body = bytearray(new_size)
                for o, n in new.items():
                    body[n : n + size_of[o]] = old[o : o + size_of[o]]
                body = bytes(body)
            imp_sym = {off: add_sym(nm, 0, 0, 0x10, 0) for off, nm in drop.items()}

            def remap(v):  # old offset inside the section -> (symbol or None, new offset)
                for o, z in items:
                    if o <= v < o + z or (v == o + z and z == 0):
                        if o in drop:
                            return imp_sym[o], v - o
                        return None, new[o] + v - o
                if v == (items[-1][0] + items[-1][1] if items else 0):
                    return None, new_size
                sys.exit(f"elf_pool: {unit}: {sec}+0x{v:X} is not inside a literal")

            # symbols defined in the section
            for i, s in enumerate(syms):
                if s[5] != si or (s[3] & 0xF) == 3:
                    continue
                if s[1] in drop:
                    # a named (global) duplicate becomes a reference to the DOL's copy
                    s[1], s[2], s[5] = 0, 0, (0 if (s[3] >> 4) == 1 else SHN_ABS)
                elif s[1] in new:
                    s[1] = new[s[1]]
            # relocations that point into the section
            for k, h in enumerate(e.sh):
                if h[1] != 4:
                    continue
                rb = bytearray(e.body[k])
                for j in range(0, len(rb), 12):
                    roff, rinfo, radd = struct.unpack(">IIi", rb[j : j + 12])
                    rs, rt = rinfo >> 8, rinfo & 0xFF
                    s = syms[rs]
                    if s[5] != si:
                        continue
                    if (s[3] & 0xF) == 3:  # section symbol + addend
                        ns, no = remap(radd)
                        if ns is None:
                            radd = no
                        else:
                            rs, radd = ns, no
                    else:
                        continue
                    rb[j : j + 12] = struct.pack(">IIi", roff, (rs << 8) | rt, radd)
                e.body[k] = bytes(rb)
            e.body[si] = body
            if e.sh[si][1] == 8:
                e.sh[si][5] = new_size
            e.sh[si][8] = max([al for o, z, al in item_list if o in new], default=1)
        for kind, off, nm in sops:
            if kind != "export":
                continue
            src = [i for i, sy in enumerate(syms) if sy[5] == si and (sy[3] & 0xF) in (0, 1) and sy[2] and sy[1] == off]
            # (or a string inside a string pool such as @stringBase0)
            inside = [i for i, sy in enumerate(syms) if sy[5] == si and (sy[3] & 0xF) in (0, 1) and sy[1] < off < sy[1] + sy[2]]
            if not src and not inside:
                sys.exit(f"elf_pool: {unit}: no data to export at {sec}+0x{off:X} (data_pool.txt is stale)")
            # a label, not an object: size 0 and no type, else the linker lays it out as
            # data of its own next to the object it names
            add_sym(nm, off, 0, 0x10, si, b"\0\0\0\x01\0\0\0\0")
        for kind, off, nm in sops:
            if kind == "align":
                need = max([al for o, z, al in item_list], default=1)
                if off < need:
                    sys.exit(f"elf_pool: {unit}: {sec} objects need alignment {need} (data_pool.txt is stale)")
                e.sh[si][8] = off
    return e, syms, strtab, comment, symi, stri, ci


def main():
    path, unit = sys.argv[1], sys.argv[2]
    cfg = sys.argv[3] if len(sys.argv) > 3 else "config/GFEE01/data_pool.txt"
    ops = read_ops(cfg, unit)
    if not ops:
        return
    raw = open(path, "rb").read()
    # find the dropped symbols before apply() rewrites them, to retarget their relocations
    e0 = Elf(raw)
    symi = next(i for i, s in enumerate(e0.sh) if s[1] == 2)
    syms0 = [struct.unpack(">IIIBBH", e0.body[symi][j : j + 16]) for j in range(0, len(e0.body[symi]), 16)]
    e, syms, strtab, comment, symi, stri, ci = apply(path, unit, ops)
    # relocations against dropped literal symbols -> the import symbols
    n0 = len(syms0)
    imports = {}
    for sec, kind, off, nm in ops:
        if kind == "import":
            si = e0.index(sec)
            imp = next(i for i in range(n0, len(syms)) if strtab[syms[i][0]:strtab.index(b"\0", syms[i][0])].decode() == nm)
            for i, s in enumerate(syms0):
                if s[5] == si and s[1] == off and s[2] and (s[3] & 0xF) in (0, 1):
                    imports[i] = imp
    for k, h in enumerate(e.sh):
        if h[1] != 4:
            continue
        rb = bytearray(e.body[k])
        for j in range(0, len(rb), 12):
            roff, rinfo, radd = struct.unpack(">IIi", rb[j : j + 12])
            if (rinfo >> 8) in imports:
                rb[j : j + 12] = struct.pack(">IIi", roff, (imports[rinfo >> 8] << 8) | (rinfo & 0xFF), radd)
        e.body[k] = bytes(rb)
    e.body[symi] = b"".join(struct.pack(">IIIBBH", *s) for s in syms)
    e.body[stri] = bytes(strtab)
    if ci is not None:
        e.body[ci] = bytes(comment)
    open(path, "wb").write(e.write())


if __name__ == "__main__":
    main()
