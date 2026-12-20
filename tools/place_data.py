#!/usr/bin/env python3
"""Place the data of fully matching units, so they can be linked from source.

A unit's object owns data (.sdata2 float literals, .rodata/.data tables and
string pools, .bss/.sbss variables). Linking the object means splits.txt must
hand the unit exactly the DOL ranges its sections occupy. This follows the
checks of the Radiant Dawn project's tools/build/place.py, for PoR's per-unit
splits:

  - base of each data section: from the original instructions that reference
    the object's own data (sda21 against r2/r13, lis/addi, lis/ori pairs), at
    the same offset in the unit's .text split; then from data words of already
    placed sections (pointer tables). All votes must agree on one base, which
    must be aligned to the section alignment.
  - bytes of the section equal main.dol, relocated words compared against the
    address of the target they name.
  - the range lies inside the DOL section, is not owned by another split and
    does not start or end inside a symbols.txt symbol (a range that ends inside
    its own last symbol may take that symbol's zero padding).
  - literal pools (.sdata2): the original compiler pooled literals once per
    TU, a unit compiled from part of a TU pools them again. Each literal of
    the object gets its DOL address from the instructions that load it. The
    unit owns the longest run of its literals that sits in the DOL exactly as
    the object lays it out; the others are duplicates of literals an earlier
    part of the TU owns, and the object imports them by their DOL names
    instead of defining them. Owned literals that code outside the unit uses
    (dtk's asm of unlinked units, linked C objects, other units' imports) are
    exported under their DOL names. tools/elf_pool.py applies both to the
    compiled object after the compiler (config/GFEE01/data_pool.txt); code
    bytes and relocation types stay the compiler's.
  - every other symbols.txt symbol inside an owned range that is used outside
    the unit must be defined by the object under its DOL name (else exported
    the same way).
  - functions the object defines that are not in symbols.txt (pool_ /
    StringPool helpers that only exist to keep the pool order) are left to the
    linker's dead stripping; their references don't vote for bases.

No asm or opword code is generated: units whose functions don't all match are
not candidates.

Needs a current build. Without --apply it only prints the plan.

usage: tools/place_data.py [--apply] [-v] unit...   (unit = fepor/auto/text_XXXXXXXX, game/r.../fn_X)
"""
import bisect
import collections
import glob
import os
import re
import struct
import sys

sys.path.insert(0, "tools")
import elf_pool  # noqa: E402

exec(open("tools/resolve_externs.py").read().split("\ndef main")[0])
APPLY = "--apply" in sys.argv
VERBOSE = "-v" in sys.argv
NOEXPORT = "--no-export" in sys.argv  # only units that need no global aliases in their objects
units = [a for a in sys.argv[1:] if not a.startswith("-")]
POOLCFG = f"config/{VERSION}/data_pool.txt"
POOL = {".sdata2": (2,), ".sbss2": (2,), ".sdata": (13,), ".sbss": (13,)}  # pool sections: sda21 base
DATA = (".rodata", ".data", ".sdata", ".sdata2", ".bss", ".sbss", ".sbss2")
ORDER = (".init", ".text", ".ctors", ".dtors", ".rodata", ".data", ".bss", ".sdata", ".sbss", ".sdata2", ".sbss2")
R_ADDR32, R_LO, R_HI, R_HA, R_REL24, R_SDA21 = 1, 4, 5, 6, 10, 109


def restore(splits_before, pool_before, us):
    """Give the listed units that are not linked their old splits.txt block and data_pool.txt lines."""
    cfg = open("configure.py").read() + open(f"config/{VERSION}/game_objects.txt").read()
    dropped = [u for u in us if not re.search(r'(Object\(Matching, "|^Matching )' + re.escape(u) + r"\.c", cfg, re.M)]

    def blocks(text):
        out, cur = {}, None
        for line in text.split("\n"):
            m = re.match(r"^(\S+)\.(?:c|cp|cpp|s):$", line)
            if m:
                cur = m.group(1)
                out[cur] = []
            elif cur and line.startswith("\t"):
                out[cur].append(line)
            else:
                cur = None
        return out

    old = blocks(open(splits_before).read())
    lines, res, i = open(SPLITS).read().split("\n"), [], 0
    while i < len(lines):
        m = re.match(r"^(\S+)\.(?:c|cp|cpp|s):$", lines[i])
        res.append(lines[i])
        i += 1
        if m and m.group(1) in dropped and m.group(1) in old:
            while i < len(lines) and lines[i].startswith("\t"):
                i += 1
            res += old[m.group(1)]
    open(SPLITS, "w").write("\n".join(res))
    keep = [l for l in open(POOLCFG) if l.split()[0] not in dropped] if os.path.exists(POOLCFG) else []
    keep += [l for l in open(pool_before) if not l.startswith("#") and l.split() and l.split()[0] in dropped]
    head = [l for l in keep if l.startswith("#")]
    body = sorted(l for l in keep if not l.startswith("#"))
    open(POOLCFG, "w").writelines(head + body)
    print(f"restored {len(dropped)} units that did not link")


if "--restore" in sys.argv:
    a = [x for x in sys.argv[1:] if not x.startswith("-")]
    restore(a[0], a[1], a[2:])
    sys.exit(0)


def elf_secs(path):
    d = open(path, "rb").read()
    shoff = struct.unpack(">I", d[0x20:0x24])[0]
    shentsize, shnum, shstrndx = struct.unpack(">HHH", d[0x2E:0x34])
    return d, [struct.unpack(">10I", d[shoff + i * shentsize : shoff + i * shentsize + 40]) for i in range(shnum)]


def plain(n):
    return re.sub(r"__F.*", "", n)


words = read_dol(DOL)
sym_addr, sym_size, sym_sec = {}, {}, {}
by_sec = collections.defaultdict(list)
bounds = {}
for line in open(SYMBOLS):
    m = re.match(r"(\S+) = (\S+):0x([0-9A-F]+);(?:.*?size:0x([0-9A-F]+))?", line)
    if not m:
        continue
    n, s, a = m.group(1), m.group(2), int(m.group(3), 16)
    z = int(m.group(4), 16) if m.group(4) else 0
    sym_addr[n], sym_size[n], sym_sec[n] = a, z, s
    by_sec[s].append((a, n))
    lo, hi = bounds.get(s, (a, a + z))
    bounds[s] = (min(lo, a), max(hi, a + z))
for s in by_sec:
    by_sec[s].sort()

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

# who references which symbol: dtk asm of every unit (the unit's own asm is
# ignored for that unit) and the undefined symbols of linked C objects
cfg = open("configure.py").read()
linked = set(re.findall(r'Object\(Matching, "([^"]+)\.(?:c|cpp|cp)"', cfg))
try:
    linked |= set(re.findall(r"^Matching (\S+)\.(?:c|cpp)\s*$", open(f"config/{VERSION}/game_objects.txt").read(), re.M))
except FileNotFoundError:
    pass
refs = collections.defaultdict(set)
DEF = re.compile(r"^\s*(\.obj|\.endobj|\.fn|\.endfn|\.sym|\.global|\.local|\.weak)\b|^\S+:\s*$")
for path in glob.glob(f"build/{VERSION}/asm/**/*.s", recursive=True):
    unit = path[len(f"build/{VERSION}/asm/") : -2]
    if unit in linked:
        continue
    for line in open(path):
        if not DEF.match(line):
            for name in re.findall(r"\b(lbl_80[0-9A-F]{6}|@\d+|[A-Za-z_][\w@$]*)\b", line.split("*/")[-1]):
                refs[name].add(unit)
for unit in linked:
    p = f"build/{VERSION}/src/{unit}.o"
    if not os.path.exists(p):
        continue
    try:
        _, ss, _ = read_elf(p)
    except Exception:
        continue
    for n, v, sz, info, sh in ss:
        if sh == 0 and n:
            refs[n].add(unit)

pool_lines = collections.defaultdict(list)  # unit -> [(kind, sec, off, name)]
if os.path.exists(POOLCFG):
    for line in open(POOLCFG):
        f = line.split("#")[0].split()
        if len(f) == 5:
            pool_lines[f[0]].append((f[1], f[2], int(f[3], 16), f[4]))
local_syms = set(re.findall(r"^(\S+) = .*scope:local", open(SYMBOLS).read(), re.M))
owner = {}  # (section, start) -> unit, for every split range
for u, ss in split_of.items():
    for s, (b, e) in ss.items():
        owner[(s, b)] = u


def owner_of(sec, a):
    for (s, b), u in owner.items():
        if s == sec and b <= a < split_of[u][s][1]:
            return u, b
    return None, None


def byte(a):
    w = words.get(a & ~3)
    return None if w is None else (w >> (8 * (3 - (a & 3)))) & 0xFF


def straddle(sec, a):
    """symbols.txt symbol that starts before a and ends after it"""
    xs = by_sec.get(sec, [])
    i = bisect.bisect_left(xs, (a, "")) - 1
    if i >= 0:
        sa, sn = xs[i]
        if sa < a < sa + sym_size[sn]:
            return sn
    return None


def is_taken(sec, b, e):
    return any(lo < e and b < hi for lo, hi in taken[sec])


def order_window(u, sec):
    """dtk links the units in one order for all sections: a unit's range in sec must lie after
    the ranges of units whose .text comes first and before those whose .text comes later."""
    ts = split_of[u][".text"][0]
    lo, hi = 0, 0xFFFFFFFF
    for v, ss in split_of.items():
        if v == u or sec not in ss or ".text" not in ss:
            continue
        if ss[".text"][0] < ts:
            lo = max(lo, ss[sec][1])
        else:
            hi = min(hi, ss[sec][0])
    return lo, hi


ALIGNS = {}  # unit -> [(section, alignment)] for tools/elf_pool.py
SYMSPLITS = {}  # unit -> [(symbols.txt symbol, address where its rest becomes a new symbol)]


class Fail(Exception):
    pass


def dol_target(w, rt, ra_ok=(2, 13)):
    ra = (w >> 16) & 0x1F
    if ra not in ra_ok:
        raise Fail(f"sda21 base r{ra}")
    return (R2 if ra == 2 else R13) + sext(w & 0xFFFF, 16)


def fit_pool(u, obj, sh, sname, syms, rels, d, secs, known, ti, code_word):
    """Owned range, imports and the final offsets of a literal pool section."""
    syms_all = syms
    items = elf_pool.pool_items(obj, sname)
    for (o1, z1, a1), (o2, z2, a2) in zip(items, items[1:]):
        if o1 + z1 > o2:
            raise Fail(f"{sname} overlapping objects")
    size = secs[sh][5]
    if items and items[-1][0] + items[-1][1] > size:
        raise Fail(f"{sname} object past the section end")
    tgt = {o: set() for o, z, a in items}
    for off, si, rt, add in rels.get(ti, []):
        n, v, sz, info, s2 = syms[si]
        if s2 != sh:
            continue
        w = code_word(off)
        if w is None:
            continue  # scaffold code
        if rt != R_SDA21:
            raise Fail(f"{sname} reloc type {rt}")
        t = dol_target(w, rt, POOL[sname])
        x = v + add
        it = [o for o, z, a in items if o <= x < o + max(z, 1)]
        if not it:
            raise Fail(f"{sname} reference outside its objects")
        tgt[it[0]].add(t - (x - it[0]))
    for o, ts in tgt.items():
        if len(ts) > 1:
            raise Fail(f"{sname} literal at +0x{o:X} loaded from {len(ts)} addresses")
    T = {o: (next(iter(ts)) if ts else None) for o, ts in tgt.items()}
    data = d[secs[sh][4] : secs[sh][4] + size] if secs[sh][1] == 1 else bytes(size)
    dol_syms = {a: n for a, n in by_sec[sname]}

    def same_bytes(o, z, t):
        if secs[sh][1] == 8:
            return True  # .sbss: no bytes
        return all(byte(t + k) == data[o + k] for k in range(z))

    lo, hi = order_window(u, sname)
    best = None
    for k, (o0, z0, a0) in enumerate(items):
        if NOEXPORT:
            break  # every literal stays in dtk's asm; the object refers to them by name
        if T[o0] is None or is_taken(sname, T[o0], T[o0] + z0):
            continue
        drop = {o for o, z, a in items[:k]}
        cur = T[o0]
        for o, z, a in items[k:]:
            ex = elf_pool.align_up(cur, a)
            if (T[o] is None or T[o] == ex) and not is_taken(sname, ex, ex + z) and same_bytes(o, z, ex):
                cur = ex + z
            else:
                drop.add(o)
        new, nsize = elf_pool.layout(items, drop)
        b = T[o0]
        al = max([a for o, z, a in items if o in new], default=1)
        if b % al or any(T[o] is not None and T[o] != b + n for o, n in new.items()):
            continue
        if any(T[o] is None for o in drop):
            continue
        if not (lo <= b and b + nsize <= hi):
            continue
        owned = {b + n for n in new.values()}
        if any(b <= a < b + nsize and a not in owned for a in dol_syms):
            continue
        score = sum(z for o, z, a in items if o in new)
        if best is None or score > best[0]:
            best = (score, b, nsize, new, drop)
    if best is None:
        if any(t is None for t in T.values()):
            raise Fail(f"{sname} has literals no placed code loads")
        best = (0, None, 0, {}, {o for o, z, a in items})
    score, b, nsize, new, drop = best
    imports = []
    for o, z, a in items:
        if o not in drop:
            continue
        t = T[o]
        n = dol_syms.get(t)
        if n is None:
            raise Fail(f"{sname} duplicate literal {t:08X} has no DOL symbol")
        if n in local_syms:
            raise Fail(f"{sname} duplicate literal {n} is local")
        if not same_bytes(o, z, t):
            raise Fail(f"{sname} duplicate literal {n} differs")
        for gn, gv, gz, gi, gs in syms_all:
            if gs == sh and gv == o and (gi >> 4) == 1 and gn != n:
                raise Fail(f"{sname} defines {gn}, a copy of the DOL's {n}")
        imports.append((o, n, t))
    return b, nsize, new, imports


def fit(u):
    obj = f"build/{VERSION}/src/{u}.o"
    names, syms, rels = read_elf(obj)
    d, secs = elf_secs(obj)
    if ".text" not in names or ".text" not in split_of.get(u, {}):
        raise Fail("no text split")
    tstart, tend = split_of[u][".text"]
    ti = names.index(".text")
    want = {i: names[i] for i, s in enumerate(secs) if names[i] in DATA and s[5] and names[i] not in split_of[u]}
    if not want:
        return {}, "nothing to place", [], []
    funcs = [(v, sz, plain(n)) for n, v, sz, info, sh in syms if sh == ti and (info & 0xF) == 2]
    known = [(v, sz, n) for v, sz, n in funcs if sym_sec.get(n) == ".text"]
    scaffold = {n for v, sz, n in funcs if sym_sec.get(n) != ".text"}
    for off, si, rt, add in rels.get(ti, []):
        n = plain(syms[si][0])
        if n in scaffold and any(v <= off < v + sz for v, sz, fn in known):
            raise Fail(f"calls unknown function {n}")
    if sum(sz for v, sz, n in known) > tend - tstart:
        raise Fail("text larger than its split")
    # the functions must come out exactly as in the DOL (order, no gaps), as tools/carve_select.py checks
    seq = sorted(known)
    if not seq or sym_addr[seq[0][2]] != tstart:
        raise Fail("text does not start with the split's first function")
    for (v1, z1, n1), (v2, z2, n2) in zip(seq, seq[1:]):
        if sym_addr[n2] != sym_addr[n1] + z1:
            raise Fail(f"function order/size: {n2} after {n1}")
    if sym_addr[seq[-1][2]] + seq[-1][1] != tend:
        raise Fail("text does not end with the split")
    for n, v, sz, info, sh in syms:
        if sh == 0 and n and (info >> 4) == 1 and n not in sym_addr:
            if any(syms[si][0] == n for rl in rels.values() for off, si, rt, add in rl):
                raise Fail(f"undefined {n}")

    def code_word(off):
        f = [(fv, fn) for fv, fsz, fn in known if fv <= off < fv + fsz]
        if not f:
            return None
        w = words.get(sym_addr[f[0][1]] + ((off - f[0][0]) & ~3))
        if w is None:
            raise Fail("text outside DOL")
        return w

    base, final, imports, exports, aligns = {}, {}, [], [], []
    own_undef = {n for n, v, sz, info, sh in syms if sh == 0 and n}
    pooled = {sh for sh, sname in want.items() if sname in POOL and not rels.get(sh)}
    for sh, sname in want.items():
        if sh in pooled:
            b, nsize, new, imp = fit_pool(u, obj, sh, sname, syms, rels, d, secs, known, ti, code_word)
            final[sh] = (b, nsize, new)
            imports += [(sname, o, n, t) for o, n, t in imp]
            if b is not None:
                base[sh] = b
    cand = collections.defaultdict(collections.Counter)
    hl = collections.defaultdict(lambda: [set(), set()])
    for off, si, rt, add in rels.get(ti, []):
        n, v, sz, info, sh = syms[si]
        if sh not in want or sh in pooled:
            continue
        w = code_word(off)
        if w is None:
            continue
        f = [(fv, fn) for fv, fsz, fn in known if fv <= off < fv + fsz][0]
        if rt == R_SDA21:
            cand[sh][dol_target(w, rt) - (v + add)] += 1
        elif rt == R_LO:
            hl[(sh, v + add, f[1])][1].add(sext(w & 0xFFFF, 16))
        elif rt == R_HA:
            hl[(sh, v + add, f[1])][0].add(w & 0xFFFF)
        elif rt == R_HI:  # lis + ori: no carry from the low half
            hl[(sh, v + add, f[1])][0].add(("hi", w & 0xFFFF))
        else:
            raise Fail(f"reloc type {rt}")
    for (sh, va, fn), (his, los) in hl.items():
        if len(his) != 1 or len(los) != 1:
            raise Fail(f"{names[sh]} ha/lo pairs {len(his)}/{len(los)} in {fn}")
        hi, lo = next(iter(his)), next(iter(los))
        cand[sh][((hi[1] << 16) + (lo & 0xFFFF) if isinstance(hi, tuple) else (hi << 16) + lo) - va] += 1
    for sh, c in cand.items():
        if len(c) != 1:
            raise Fail(f"{names[sh]} bases {len(c)} " + " ".join(f"{b:08X}x{k}" for b, k in c.most_common(4)))
        base[sh] = next(iter(c))
    changed = True
    while changed:  # data sections pointed to only from other data sections
        changed = False
        for ds, b in list(base.items()):
            for off, si, rt, add in rels.get(ds, []):
                n, v, sz, info, sh = syms[si]
                if sh in want and sh not in base and sh not in pooled and rt == R_ADDR32 and words.get(b + off) is not None:
                    base[sh] = words[b + off] - (v + add)
                    changed = True
    for sh in want:  # sections no code points to: by a global data name that symbols.txt knows
        if sh in base or sh in pooled:
            continue
        for n, v, sz, info, s2 in syms:
            if s2 == sh and (info >> 4) == 1 and sym_sec.get(n) == names[sh]:
                base[sh] = sym_addr[n] - v
                break
    out = {}
    for sh, sname in want.items():
        if sh not in base:
            continue
        b = base[sh]
        s = secs[sh]
        items = elf_pool.pool_items(obj, sname)
        if sh in pooled:
            size, new = final[sh][1], final[sh][2]
            align = max([a for o, z, a in items if o in new], default=1)
            sec_align = align if final[sh][2] != {o: o for o, z, a in items} else max(s[8], 1)
        else:
            size, new = s[5], None
            align = max([a for o, z, a in items], default=1)
            sec_align = max(s[8], 1)
        if b % align:
            raise Fail(f"{sname} base {b:08X} not aligned to {align}")
        if b % sec_align:
            # mwld lays MWCC .data out 8-aligned whatever the section header says
            raise Fail(f"{sname} base {b:08X} not aligned to {sec_align}")
        if s[1] == 1 and new is None:  # PROGBITS: compare bytes, relocated words against their targets
            data = bytearray(d[s[4] : s[4] + size])
            for off, si, rt, add in rels.get(sh, []):
                n, v, sz, info, tsh = syms[si]
                if rt != R_ADDR32:
                    raise Fail(f"{sname} data reloc type {rt}")
                if tsh == 0:
                    if n not in sym_addr:
                        raise Fail(f"{sname} points to unknown {n}")
                    t = sym_addr[n] + add
                elif tsh == ti:
                    f = [(fv, fn) for fv, fsz, fn in known if fv <= v + add < fv + max(fsz, 1)]
                    if not f:
                        raise Fail(f"{sname} points into text")
                    t = sym_addr[f[0][1]] + v + add - f[0][0]
                elif tsh in base and tsh not in pooled:
                    t = base[tsh] + v + add
                else:
                    raise Fail(f"{sname} points to {names[tsh]}")
                data[off : off + 4] = struct.pack(">I", t & 0xFFFFFFFF)
            for o in range(size):
                if byte(b + o) != data[o]:
                    raise Fail(f"{sname} bytes differ at {b + o:08X}")
        elif s[1] == 1 and rels.get(sh):
            raise Fail(f"{sname} pool with relocations")
        e = b + size
        lo_s, hi_s = bounds.get(sname, (0, 0))
        if not (lo_s <= b and e <= hi_s):
            raise Fail(f"{sname} range {b:08X}-{e:08X} outside the DOL section")
        st = straddle(sname, b)
        if st:
            raise Fail(f"{sname} start {b:08X} inside {st}")
        st = straddle(sname, e)
        if st:
            sa, se = sym_addr[st], sym_addr[st] + sym_size[st]
            if b <= sa and (s[1] == 8 or all(byte(x) == 0 for x in range(e, se))):
                e = se  # the symbol's size covers alignment padding after our last object
            elif b <= sa and s[1] == 1 and sname in (".rodata", ".data") and sym_size[st] and not st.startswith("jumptable_") and e % 4 == 0:
                # a string pool (or table) the original TU shares with code after this unit:
                # symbols.txt gets the rest as a symbol of its own (dtk wants splits 4-aligned)
                SYMSPLITS[u] = SYMSPLITS.get(u, []) + [(st, e)]
            else:
                raise Fail(f"{sname} end {e:08X} inside {st}")
        # dtk needs every byte in a split: zero padding after our last object that no
        # symbol starts goes with us, a symbol-less gap after another split before us fails
        xs = by_sec[sname]
        k = bisect.bisect_left(xs, (e, ""))
        nxt = min([xs[k][0]] if k < len(xs) else [] + [hi_s], default=hi_s)
        nxt = min([nxt] + [lo for lo, hi in taken[sname] if lo >= e])
        if any(at == e for st, at in SYMSPLITS.get(u, [])):
            nxt = e  # the rest of a cut symbol starts here
        if nxt > e:
            if nxt - e < 32 and (s[1] == 8 or all(byte(x) == 0 for x in range(e, nxt))):
                e = nxt
            else:
                raise Fail(f"{sname} {nxt - e:#x} bytes after {e:08X} that no symbol owns")
        ns = min([lo for lo, hi in taken[sname] if lo >= e], default=0)
        if ns and 0 < ns - e < 8 and any(e <= a < ns for a, n in xs[k : k + 4]):
            raise Fail(f"{sname} {ns - e}-byte gap {e:08X}-{ns:08X} up to the next split")
        pe = max([hi for lo, hi in taken[sname] if hi <= b], default=0)
        if pe and 0 < b - pe < 8 and any(pe <= a < b for a, n in by_sec[sname]):
            raise Fail(f"{sname} {b - pe}-byte gap {pe:08X}-{b:08X} after the previous split")
        if pe and pe < b and not any(pe <= a < b for a, n in xs[bisect.bisect_left(xs, (pe, "")) : bisect.bisect_left(xs, (b, ""))]):
            raise Fail(f"{sname} gap {pe:08X}-{b:08X} before the range that no symbol owns")
        if is_taken(sname, b, e):
            raise Fail(f"{sname} range {b:08X}-{e:08X} taken")
        lo, hi = order_window(u, sname)
        if not (lo <= b and e <= hi):
            raise Fail(f"{sname} range {b:08X}-{e:08X} out of link order")
        # object symbols by final offset
        defs = collections.defaultdict(list)
        for n, v, sz, info, s2 in syms:
            if s2 == sh and n:
                vv = v if new is None else next((nn for oo, nn in new.items() if oo == v), None)
                if vv is not None:
                    defs[vv].append((n, info >> 4, sz))
        xs = by_sec[sname]
        for a, n in xs[bisect.bisect_left(xs, (b, "")) : bisect.bisect_left(xs, (e, ""))]:
            users = refs.get(n, set()) - {u}
            if n in own_undef:
                users.add(u)  # the unit's own code names it as an extern
            if not users:
                continue
            if any(dn == n and bind == 1 for dn, bind, sz in defs.get(a - b, [])):
                continue  # the object defines it under the same global name
            if not any(sz for dn, bind, sz in defs.get(a - b, [])):
                inside = [1 for o, z, al in items if (o if new is None else new.get(o, -1)) < a - b < (o if new is None else new.get(o, -1)) + z]
                if sh in pooled or not inside:
                    raise Fail(f"{sname} {n} used by {sorted(users)[0]} is not an object of the unit")
            if n in local_syms:
                raise Fail(f"{sname} {n} used outside is local")
            exports.append((sname, a - b, n))
        out[sname] = (b, e)
    left = sorted(set(want.values()) - set(out))
    for sh, sname in want.items():
        if sname in left and sh not in pooled:
            g = [n for n, v, sz, info, s2 in syms if s2 == sh and (info >> 4) == 1 and n]
            if g:
                raise Fail(f"{sname} not placed but defines {g[0]}")
        if sname in out:
            b0 = out[sname][0]
            for n, v, sz, info, s2 in syms:
                if s2 == sh and (info >> 4) == 1 and n in sym_addr and sh not in pooled and sym_addr[n] != b0 + v:
                    raise Fail(f"{sname} defines {n} at {b0 + v:08X}, the DOL has it at {sym_addr[n]:08X}")
    for sh, sname in want.items():
        if sname in left and sh not in pooled:
            used = any(syms[si][4] == sh for sec_i, rl in rels.items() if sec_i != sh for off, si, rt, add in rl
                       if not (sec_i == ti and code_word(off) is None))
            if used:
                raise Fail(f"{sname} referenced but not placed")
    left = [x for x in left if not (names.index(x) in pooled and final.get(names.index(x), (None,))[0] is None)]
    ALIGNS[u] = aligns
    if NOEXPORT and exports:
        raise Fail(f"{exports[0][0]} {exports[0][2]} is used outside the unit (needs an export)")
    return out, ("unplaced " + " ".join(left)) if left else "ok", imports, exports


# units in address order, so a literal's owner (its first user) comes first
units.sort(key=lambda u: split_of.get(u, {}).get(".text", (0, 0))[0])
fits, plan = {}, {}
for u in units:
    if u in pool_lines:
        print(f"{u}: no (already in {POOLCFG})")
        continue
    try:
        out, why, imports, exports = fit(u)
        if not out and not imports:
            print(f"{u}: {why}")
            if why != "nothing to place":
                fits[u] = (out, why, imports, exports)
            continue
        # where each import comes from: dtk asm, a unit placed in this run, or a linked object
        extra = []
        for sname, o, n, t in imports:
            v, vb = owner_of(sname, t)
            if v is None:
                continue  # asm of the unit around it
            if NOEXPORT:
                raise Fail(f"{sname} {n} lives in {v} (would need an export)")
            if v in plan:
                vo = plan[v]
                if not any(k == "export" and s == sname and nm == n for k, s, off, nm in vo):
                    extra.append((v, ("export", sname, t - vb, n)))
            elif v in linked:
                p = f"build/{VERSION}/src/{v}.o"
                vn, vs, vr = read_elf(p)
                if any(nm == n and (info >> 4) == 1 and sh and vn[sh] == sname for nm, val, sz, info, sh in vs):
                    continue
                if not any(sz and sh and vn[sh] == sname and val == t - vb for nm, val, sz, info, sh in vs):
                    raise Fail(f"{sname} {n} lives in {v}, which has no object there")
                extra.append((v, ("export", sname, t - vb, n)))
    except Fail as ex:
        print(f"{u}: no ({ex})")
        continue
    except (FileNotFoundError, ValueError, KeyError, IndexError) as ex:
        print(f"{u}: no (error {type(ex).__name__} {ex})")
        continue
    for v, op in extra:
        plan.setdefault(v, list(pool_lines.get(v, [])))
        plan[v].append(op)
    for sname, o, n, t in imports:
        refs[n].add(u)
    # owned symbols other units placed earlier in this run import: export them too
    for sname, (b, e) in out.items():
        for a, n in by_sec[sname][bisect.bisect_left(by_sec[sname], (b, "")) : bisect.bisect_left(by_sec[sname], (e, ""))]:
            if any(n == nm for v in fits for s2, o2, nm, t2 in fits[v][2]) and not any(n == x[2] for x in exports):
                exports.append((sname, a - b, n))
    plan[u] = ([("import", s, o, n) for s, o, n, t in imports] + [("export", s, o, n) for s, o, n in exports]
               + [("align", s, a, "-") for s, a in ALIGNS.get(u, [])])
    print(f"{u}: {why} " + " ".join(f"{s} {b:08X}-{e:08X}" for s, (b, e) in out.items())
          + (f" imports {len(imports)}" if imports else "") + (f" exports {len(exports)}" if exports else ""))
    if VERBOSE:
        for k, s, o, n in plan[u]:
            print(f"    {k} {s}+0x{o:X} {n}")
    fits[u] = (out, why, imports, exports)
    for st, at in SYMSPLITS.get(u, []):
        nn = f"lbl_{at:08X}"
        sec = sym_sec[st]
        sym_addr[nn], sym_size[nn], sym_sec[nn] = at, sym_addr[st] + sym_size[st] - at, sec
        sym_size[st] = at - sym_addr[st]
        bisect.insort(by_sec[sec], (at, nn))
    for s, (b, e) in out.items():
        taken[s].append((b, e))
        owner[(s, b)] = u
        split_of.setdefault(u, {})[s] = (b, e)

if APPLY and fits:
    lines = splits_txt.split("\n")
    res, i = [], 0
    while i < len(lines):
        m = re.match(r"^(\S+)\.(?:c|cp|cpp|s):$", lines[i])
        if m and m.group(1) in fits and fits[m.group(1)][0]:
            u = m.group(1)
            res.append(lines[i])
            i += 1
            ent = []
            while i < len(lines) and lines[i].startswith("\t"):
                ent.append(lines[i])
                i += 1
            for s, (b, e) in fits[u][0].items():
                ent.append(f"\t{s:<11s} start:0x{b:08X} end:0x{e:08X}")
            ent.sort(key=lambda l: ORDER.index(l.split()[0]) if l.split()[0] in ORDER else 99)
            res += ent
            continue
        res.append(lines[i])
        i += 1
    open(SPLITS, "w").write("\n".join(res))
    cuts = {st: at for u in fits for st, at in SYMSPLITS.get(u, [])}
    # literals the objects import (or export) by name must be global in dtk's asm too
    named = {n for u in fits for x in plan.get(u, []) if x[0] in ("import", "export") for n in [x[3]]}
    if cuts or named:
        out_lines = []
        for line in open(SYMBOLS):
            m = re.match(r"(\S+) = (\S+):0x([0-9A-F]+); // (.*)", line.rstrip("\n"))
            if m and m.group(1) in cuts:
                at, a0 = cuts[m.group(1)], int(m.group(3), 16)
                attrs = m.group(4)
                old = int(re.search(r"size:0x([0-9A-F]+)", attrs).group(1), 16)
                out_lines.append(f"{m.group(1)} = {m.group(2)}:0x{a0:08X}; // " + re.sub(r"size:0x[0-9A-F]+", f"size:0x{at - a0:X}", attrs) + "\n")
                rest = re.sub(r"size:0x[0-9A-F]+", f"size:0x{a0 + old - at:X}", attrs)
                rest = re.sub(r" ?align:\d+", "", rest)
                out_lines.append(f"lbl_{at:08X} = {m.group(2)}:0x{at:08X}; // {rest}\n")
            elif m and m.group(1) in named and "scope:" not in m.group(4):
                out_lines.append(line.rstrip("\n") + " scope:global\n")
            else:
                out_lines.append(line)
        open(SYMBOLS, "w").writelines(out_lines)
    allp = {u: ls for u, ls in pool_lines.items()}
    allp.update(plan)
    with open(POOLCFG, "w") as fh:
        fh.write("# <unit> import|export <section> 0x<offset> <DOL name>: how a unit's compiled object joins the\n"
                 "# original literal pool (tools/elf_pool.py, run after the compiler). Written by tools/place_data.py.\n")
        for u in sorted(allp):
            seen = set()
            for k, s, o, n in sorted(allp[u], key=lambda x: (x[0] != "import", x[1], x[2])):
                if (k, s, o, n) not in seen:
                    seen.add((k, s, o, n))
                    fh.write(f"{u} {k} {s} 0x{o:X} {n}\n")
print("fit:", " ".join(fits))
