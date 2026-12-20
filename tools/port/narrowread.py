#!/usr/bin/env python3
"""Find DOL data objects that gen_data.py emits in one byte order but that the game reads with
another access width (ported from the RD port, tools/port/narrowread.py there).

Two kinds (from the emission comments in build/<build>/hostgen/host_data.c):
  * u32 / u16: `N-byte words in host byte order (dtk access hint)`: flagged when read narrower
    (bytes of a word, halves of a word, ...);
  * be: `big-endian as on disc` (no hint, no relocation): flagged when read with a load wider
    than a byte (lhz / lwz / lfs / lfd): native host loads see the bytes reversed (the battle HUD
    frame tables lbl_8028DA94 / lbl_8028DAA4). C code that reads such an object through a
    big-endian helper is a false positive: check the function's source.
Objects with relocations (pointer layout) and data_layouts.txt objects are not scanned.

gen_data.py turns objects tagged `data:4byte` / `data:2byte` in symbols.txt (without
relocations) into `uint32_t[]` / `uint16_t[]` in host byte order. That is right for code that
reads whole words, but code that reads such an object (or a struct copy of it) byte-wise
sees the bytes reversed on the little-endian host (e.g. the 'Spec' battle templates read by
fn_800269E4: byte 7 / byte 0xC).

The scanner works on the dtk asm split (build/<ver>/asm/**/*.s), one function at a time,
with a small linear register tracker:

  * object addresses: `lis rX, lbl@ha` + `addi rX, rX, lbl@l`, `lbl@sda21`, `li rX, lbl@sda21`,
    folded `lbz rD, lbl+off@l(rX)` / `@sda21(r13|r0)`; `addi`/`mr`/`add` propagate them
    (`add`, `lXx` indexed forms: offset unknown)
  * copies: `lwz`/`lhz`/`lfd` of an object word stored with the same width to the stack
    (`stw rV, soff(r1)`), `memcpy(r1+soff, obj, n)`; later loads/stores of the stack copy are
    mapped back to the object
  * escapes: object address or stack copy passed in r3..r10 to a `bl fn_Y`; fn_Y's accesses
    through that argument (followed through `mr` and further calls, depth 3) are mapped back

Offsets past the end of the base object are mapped to the neighbouring symbol (MWCC reaches
several objects from one `lbl_A@l` base). An access is flagged when its width is narrower than
the generator's element width (4 for u32, 2 for u16), or wider without being an aligned
8-byte copy, or its offset is not aligned to the element. Objects already listed in
tools/port/wii_data.txt (emitted as Wii bytes) are skipped unless --listed is given. Only accesses from functions listed
in build/<build>/hostgen/selection.tsv (those linked from C sources) are reported; callees of
an escape are reported when the caller is selected.

usage: narrowread.py [--ver RFEE01] [--build port-gfx] [--tsv OUT.tsv] [--all] [--listed] [-v]
"""
import argparse, bisect, collections, glob, os, re, sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))

LOADS = {'lbz': 1, 'lbzu': 1, 'lha': 2, 'lhz': 2, 'lhau': 2, 'lhzu': 2, 'lwz': 4, 'lwzu': 4,
         'lfs': 4, 'lfd': 8, 'lhbrx': 2, 'lwbrx': 4, 'psq_l': 4}
STORES = {'stb': 1, 'stbu': 1, 'sth': 2, 'sthu': 2, 'stw': 4, 'stwu': 4, 'stfs': 4, 'stfd': 8,
          'psq_st': 4}   # psq: paired singles, two (or one) 4-byte floats
XLOADS = {'lbzx': 1, 'lhax': 2, 'lhzx': 2, 'lwzx': 4, 'lfsx': 4, 'lfdx': 8}
XSTORES = {'stbx': 1, 'sthx': 2, 'stwx': 4, 'stfsx': 4, 'stfdx': 8}
NO_DEST = ('cmp', 'b', 'mt', 'st', 'tw', 'sync', 'isync', 'dcb', 'icb', 'crclr', 'crset', 'crxor')
VOLATILE = ['r0'] + ['r%d' % i for i in range(3, 13)] + ['f%d' % i for i in range(0, 14)]
ARGS = ['r%d' % i for i in range(3, 11)]

INSN = re.compile(r'^/\*[^*]*\*/\s+(\S+)\s*(.*?)\s*(?:#.*)?$')
SYM = re.compile(r'^(lbl_[0-9A-F]{8}|[A-Za-z_.$@][\w.$@]*)(?:\+(0x[0-9a-fA-F]+|\d+))?@(ha|l|h|sda21)$')
MEMOP = re.compile(r'^(.*)\((r\d+)\)$')


def num(s):
    s = s.strip()
    try:
        return int(s, 0)
    except ValueError:
        return None


def parse_functions(asm_dir):
    fns = {}
    for p in sorted(glob.glob(os.path.join(asm_dir, '**', '*.s'), recursive=True)):
        cur, body = None, []
        for line in open(p, errors='replace'):
            line = line.rstrip('\n')
            if line.startswith('.fn '):
                cur, body = line.split()[1].rstrip(','), []
            elif line.startswith('.endfn'):
                if cur:
                    fns.setdefault(cur, (p, body))
                cur = None
            elif cur is not None:
                if line.startswith('.L') and line.endswith(':'):
                    body.append(('label', line[:-1], None))
                else:
                    m = INSN.match(line)
                    if m:
                        ops = [o.strip() for o in m.group(2).split(',')] if m.group(2) else []
                        body.append((m.group(1), ops, line))
    return fns


def find_slot(m, off, w):
    """stack/copy map {off: (obj, objoff, width)}: object (name, offset) an access [off, off+w) hits"""
    for so in range(off - 7, off + w):
        v = m.get(so)
        if v and so < off + w and off < so + v[2]:
            return v[0], v[1] + (off - so)
    return None


def symref(op):
    """'lbl+0x4@l' -> (name, add, reloc)"""
    m = SYM.match(op)
    if not m:
        return None
    return m.group(1), num(m.group(2)) if m.group(2) else 0, m.group(3)


class Scan:
    def __init__(self, objs, syms):
        self.objs = objs                      # name -> (kind, size, elem)
        self.syms = syms                      # name -> (addr, size), every symbols.txt object
        self.by_addr = sorted((a, sz, n) for n, (a, sz) in syms.items())
        self.addrs = [a for a, _sz, _n in self.by_addr]
        self.acc = collections.defaultdict(list)   # obj -> [(fn, off, width, op, via)]
        self.argacc = collections.defaultdict(list)  # (fn, argreg) -> [(off, width, op, insn)]
        self.argfwd = collections.defaultdict(list)  # (fn, argreg) -> [(off, callee, argreg)]
        self.esc = []                         # (fn, obj, base_off, callee, argreg, copy_map or None)

    def resolve(self, name, off):
        """MWCC addresses neighbouring objects from one base (`lbl_A + 0x28`): the object
        that `name + off` really falls in"""
        s = self.syms.get(name)
        if s is None or off is None or 0 <= off < max(s[1], 1):
            return name, off
        a = s[0] + off
        i = bisect.bisect_right(self.addrs, a) - 1
        if i >= 0:
            b, sz, n = self.by_addr[i]
            if b <= a < b + max(sz, 1):
                return n, a - b
        return None, None

    def run(self, fn, body):
        T = {}                                # reg -> tag
        stk = {}                              # stack offset -> (obj, off, width)
        for r in ARGS:
            T[r] = ('arg', r, 0)

        def rec_obj(name, off, w, op, line, via='', base=None):
            if off is None and base is not None:
                name = self.resolve(name, base)[0]
            else:
                name, off = self.resolve(name, off)
            if name in self.objs:
                self.acc[name].append((fn, off, w, op, via, line))

        def rec_mem(base, off, w, op, line, val=None):
            t = T.get(base)
            if base == 'r1' and off is not None:
                hit = find_slot(stk, off, w)
                if hit:
                    rec_obj(hit[0], hit[1], w, op, line, 'copy')
                if op == 'st':
                    for so in range(off - 7, off + w):
                        if so in stk and so < off + w and off < so + stk[so][2]:
                            if not (so == off and stk[so][2] == w):
                                break
                            stk.pop(so, None)
                    if val is not None and val[0] == 'val' and val[3] == w and val[1] in self.objs:
                        stk[off] = (val[1], val[2], w)
                return None
            if not t:
                return None
            if t[0] == 'obj':
                o = None if (t[2] is None or off is None) else t[2] + off
                rec_obj(t[1], o, w, op, line)
                if op == 'ld' and o is not None:
                    n2, o2 = self.resolve(t[1], o)
                    return ('val', n2, o2, w) if n2 else None
                return None
            if t[0] == 'arg':
                o = None if (t[2] is None or off is None) else t[2] + off
                self.argacc[(fn, t[1])].append((o, w, op, line))
            return None

        for mn, ops, line in body:
            if mn == 'label':
                continue
            base_mn = mn.rstrip('.')
            # --- object address formation
            if base_mn == 'lis' and len(ops) == 2:
                s = symref(ops[1])
                T[ops[0]] = ('ha', s[0], s[1]) if s and s[2] == 'ha' else None
                continue
            if base_mn in ('addi', 'li', 'la') and len(ops) >= 2:
                s = symref(ops[-1])
                if s and s[2] in ('l', 'sda21'):
                    T[ops[0]] = ('obj', s[0], s[1])
                    continue
                if base_mn == 'addi' and len(ops) == 3:
                    src, imm = T.get(ops[1]), num(ops[2])
                    if ops[1] == 'r1' and imm is not None:
                        T[ops[0]] = ('stack', imm)
                    elif src and src[0] in ('obj', 'arg') and imm is not None:
                        T[ops[0]] = (src[0], src[1], None if src[2] is None else src[2] + imm)
                    elif src and src[0] == 'stack' and imm is not None:
                        T[ops[0]] = ('stack', src[1] + imm)
                    else:
                        T[ops[0]] = None
                    continue
                if base_mn == 'li' and len(ops) == 2:
                    v = num(ops[1])
                    T[ops[0]] = ('imm', v) if v is not None else None
                    continue
            if base_mn == 'subi' and len(ops) == 3:
                src, imm = T.get(ops[1]), num(ops[2])
                T[ops[0]] = (src[0], src[1], None if src[2] is None else src[2] - imm) \
                    if src and src[0] in ('obj', 'arg') and imm is not None else None
                continue
            if base_mn == 'mr' and len(ops) == 2:
                T[ops[0]] = T.get(ops[1])
                continue
            if base_mn == 'add' and len(ops) == 3:
                a, b = T.get(ops[1]), T.get(ops[2])
                p = a if a and a[0] in ('obj', 'arg') else (b if b and b[0] in ('obj', 'arg') else None)
                T[ops[0]] = (p[0], p[1], None) if p else None
                continue
            # --- memory access
            if (base_mn in LOADS or base_mn in STORES) and len(ops) >= 2:
                m = MEMOP.match(ops[1])
                if m:
                    disp, base = m.group(1), m.group(2)
                    w = LOADS.get(base_mn) or STORES.get(base_mn)
                    op = 'ld' if base_mn in LOADS else 'st'
                    s = symref(disp)
                    if s and s[2] in ('l', 'sda21'):
                        rec_obj(s[0], s[1], w, op, line)
                        if base_mn.endswith('u'):
                            T[base] = ('obj', s[0], s[1])
                        if op == 'ld':
                            n2, o2 = self.resolve(s[0], s[1])
                            T[ops[0]] = ('val', n2, o2, w) if n2 and w in (2, 4, 8) else None
                        continue
                    d = num(disp)
                    v = rec_mem(base, d, w, op, line, T.get(ops[0]) if op == 'st' else None)
                    if op == 'ld':
                        T[ops[0]] = v
                    if base_mn.endswith('u') and base != 'r1':
                        t = T.get(base)
                        T[base] = (t[0], t[1], None if (t[2] is None or d is None) else t[2] + d) \
                            if t and t[0] in ('obj', 'arg') else None
                    continue
            if base_mn in XLOADS or base_mn in XSTORES:
                w = XLOADS.get(base_mn) or XSTORES.get(base_mn)
                op = 'ld' if base_mn in XLOADS else 'st'
                for b in ops[1:3]:
                    t = T.get(b)
                    if t and t[0] in ('obj', 'arg'):
                        if t[0] == 'obj':
                            rec_obj(t[1], None, w, op, line, 'indexed', t[2])
                        else:
                            self.argacc[(fn, t[1])].append((None, w, op, line))
                        break
                if op == 'ld':
                    T[ops[0]] = None
                continue
            # --- calls
            if base_mn in ('bl', 'b') and ops and not ops[0].startswith('.L'):
                callee = ops[0]
                if callee == 'memcpy':
                    d, s_, n = T.get('r3'), T.get('r4'), T.get('r5')
                    if d and d[0] == 'stack' and s_ and s_[0] == 'obj' and s_[2] is not None \
                            and n and n[0] == 'imm' and s_[1] in self.objs:
                        el = self.objs[s_[1]][2]
                        for i in range(0, n[1], el):
                            stk[d[1] + i] = (s_[1], s_[2] + i, el)
                        self.acc[s_[1]].append((fn, s_[2], n[1], 'ld', 'memcpy', line))
                else:
                    for r in ARGS:
                        t = T.get(r)
                        if not t:
                            continue
                        if t[0] == 'obj':
                            n2, o2 = self.resolve(t[1], t[2])
                            if n2 in self.objs:
                                self.esc.append((fn, n2, o2, callee, r, None, line))
                        elif t[0] == 'stack':
                            cm = {so - t[1]: v for so, v in stk.items() if so >= t[1]}
                            if cm:
                                self.esc.append((fn, None, None, callee, r, cm, line))
                        elif t[0] == 'arg':
                            self.argfwd[(fn, t[1])].append((t[2], callee, r))
                for r in VOLATILE:
                    T.pop(r, None)
                continue
            if base_mn in ('bctrl', 'blrl'):
                for r in VOLATILE:
                    T.pop(r, None)
                continue
            # --- anything else: kill the destination
            if ops and not mn.startswith(NO_DEST) and re.match(r'^[rf]\d+$', ops[0]):
                T[ops[0]] = None

    def callee_accesses(self, callee, reg, depth=0, seen=None):
        """[(off, width, op, where)] of accesses through `reg` at entry of `callee`"""
        seen = seen or set()
        if (callee, reg) in seen or depth > 3:
            return []
        seen.add((callee, reg))
        out = [(o, w, op, '%s:%s' % (callee, reg), line) for o, w, op, line in self.argacc.get((callee, reg), [])]
        for base, c2, r2 in self.argfwd.get((callee, reg), []):
            for o, w, op, where, line in self.callee_accesses(c2, r2, depth + 1, seen):
                out.append((None if (o is None or base is None) else o + base, w, op, '%s>%s' % (callee, where), line))
        return out


def load_objects(ver, build, listed_too=False):
    sym = os.path.join(ROOT, 'config', ver, 'symbols.txt')
    syms = {}
    for l in open(sym):
        m = re.match(r'^(\S+) = (\.\w+):0x([0-9A-F]+); // type:object(?: size:0x([0-9A-F]+))?', l)
        if m:
            syms[m.group(1)] = (int(m.group(3), 16), int(m.group(4) or '0', 16))
    objs = {}
    for l in open(os.path.join(ROOT, 'build', build, 'hostgen', 'host_data.c')):
        m = re.match(r'^/\* (lbl_[0-9A-F]{8}): \.(\w+), 0x([0-9A-F]+) bytes, (.*?) \*/', l)
        if not m:
            continue
        name, sec, size, how = m.group(1), m.group(2), int(m.group(3), 16), m.group(4)
        if how.startswith('4-byte words in host byte order'):
            objs[name] = ('u32', size, 4)
        elif how.startswith('2-byte words in host byte order'):
            objs[name] = ('u16', size, 2)
        elif how.startswith('big-endian as on disc') and (listed_too or sec not in ('rodata',) or True):
            objs[name] = ('be', size, 1)
    # objects with a data_layouts.txt entry were checked by hand (disc bytes on purpose: word
    # copies of colours read byte-wise, by-value GXColor words)
    if not listed_too:
        for l in open(os.path.join(ROOT, 'tools', 'port', 'data_layouts.txt')):
            p = l.split('#', 1)[0].split()
            if p:
                objs.pop(p[0], None)
    return objs, syms


def load_selection(build):
    sel = {}
    for l in open(os.path.join(ROOT, 'build', build, 'hostgen', 'selection.tsv')):
        if l.startswith('#'):
            continue
        p = l.rstrip('\n').split('\t')
        if len(p) >= 3:
            sel[p[0]] = (p[1], p[2])
    return sel


def is_copy(fns, fn, line, w):
    """the load on `line` is a word copy: its destination register is stored (same width)
    within the next few instructions and not otherwise used before"""
    if fn not in fns or not line:
        return False
    body = fns[fn][1]
    for i, (op, ops, l) in enumerate(body):
        if l == line:
            break
    else:
        return False
    if not ops:
        return False
    dst = ops[0]
    st = {1: ('stb',), 2: ('sth',), 4: ('stw', 'stfs'), 8: ('stfd',)}.get(w, ())
    for op2, ops2, l2 in body[i + 1:i + 8]:
        if op2 == 'label' or not ops2:
            continue
        if op2 in st and ops2[0] == dst:
            return True
        if dst in ops2:
            return False
    return False


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--ver', default='GFEE01')
    ap.add_argument('--build', default='port-gfx')
    ap.add_argument('--tsv', help='write every flagged access as TSV')
    ap.add_argument('--all', action='store_true', help='also report objects not reached from selected functions')
    ap.add_argument('-v', action='store_true', help='print the asm lines')
    ap.add_argument('--listed', action='store_true',
                    help='keep objects listed in tools/port/data_layouts.txt')
    a = ap.parse_args()

    objs, syms = load_objects(a.ver, a.build, a.listed)
    sel = load_selection(a.build)
    fns = parse_functions(os.path.join(ROOT, 'build', a.ver, 'asm'))
    sc = Scan(objs, syms)
    for fn, (_p, body) in fns.items():
        sc.run(fn, body)

    # escapes -> accesses on the object
    for fn, name, base, callee, reg, cmap, line in sc.esc:
        for o, w, op, where, cline in sc.callee_accesses(callee, reg):
            if name is not None:
                sc.acc[name].append((fn, None if (o is None or base is None) else base + o, w, op,
                                     'via %s' % where, cline))
            elif o is not None:
                hit = find_slot(cmap, o, w)
                if hit:
                    sc.acc[hit[0]].append((fn, hit[1], w, op, 'copy via %s' % where, cline))

    flagged = {}
    for name, accs in sc.acc.items():
        if name not in objs:
            continue
        kind, size, el = objs[name]
        bad = []
        for fn, off, w, op, via, line in accs:
            if via == 'memcpy':
                continue
            if not a.all and fn not in sel:
                continue
            if kind == 'be':
                # wide loads only; not the C library's word-wise string routines, and not a
                # word copy (the loaded register stored with the same width right after: the
                # bytes keep their order, byte readers of the copy are right)
                if op == 'ld' and w > 1 and not re.search(r'\b(str\w*|mem\w*|sprintf|fn_8000629[0-9A-F]|fn_800062CC)\b', via) \
                        and not is_copy(fns, fn, line, w):
                    bad.append((fn, off, w, op, via, line))
                continue
            if w == el and (off is None or off % el == 0):
                continue
            # an 8-byte lfd/stfd copy of aligned words keeps the element order (the host copies
            # the struct member-wise or with memcpy)
            if w == 8 and (off is None or off % el == 0):
                continue
            # a callee reading a stack record wider than the element that was copied into it
            # (GXSetTevColorS10 reading a GXColorS10 built from four u16 objects): the host
            # copies the element by value
            if via.startswith('copy via') and w > el:
                continue
            bad.append((fn, off, w, op, via, line))
        if bad:
            flagged[name] = bad

    out = []
    for name in sorted(flagged):
        kind, size, el = objs[name]
        readers = sorted({b[0] for b in flagged[name]})
        out.append('%s  %s size 0x%X  readers: %s' % (name, kind, size,
                   ', '.join('%s(%s)' % (r, sel[r][0] if r in sel else 'asm') for r in readers)))
        seen = set()
        for fn, off, w, op, via, line in flagged[name]:
            k = (fn, off, w, op, via)
            if k in seen:
                continue
            seen.add(k)
            out.append('    %-14s %s w%d off %s %s%s' % (fn, op, w, '?' if off is None else '0x%X' % off, via,
                                                       ('   | ' + line.split('*/')[-1].strip()) if a.v else ''))
    print('\n'.join(out))
    print('# %d objects, %d flagged' % (len(objs), len(flagged)), file=sys.stderr)
    if a.tsv:
        with open(a.tsv, 'w') as f:
            f.write('object\tkind\tsize\tfunction\tsource\top\twidth\toffset\tvia\n')
            for name in sorted(flagged):
                kind, size, el = objs[name]
                for fn, off, w, op, via, line in flagged[name]:
                    f.write('%s\t%s\t0x%X\t%s\t%s\t%s\t%d\t%s\t%s\n' % (
                        name, kind, size, fn, sel[fn][0] if fn in sel else '', op, w,
                        '' if off is None else '0x%X' % off, via))


if __name__ == '__main__':
    main()
