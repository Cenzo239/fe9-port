#!/usr/bin/env python3
# draftdiff.py: compare each linked m2c draft, as compiled by MWCC (build/GFEE01 objects; wip drafts
# compiled into OUT), with the original function's asm. Feature multisets: calls, memory accesses
# (op width + offset, non-stack), compare immediates, li immediates, rlwinm masks, symbol refs.
# usage: tools/port/draftdiff.py OUTDIR > report.tsv  (repo root; needs the MWCC build objects, build/port-host
# selection.tsv and the asm split in ../decomp/build/GFEE01/asm). Columns: score (symmetric difference /
# original features), function, instructions, source, MISSING (in the asm, not in the compiled draft), EXTRA.
# Address-mode / switch-shape / tail-merge differences are the usual noise; review per function.
import glob, re, os, sys, collections, subprocess
OUT = sys.argv[1]
os.makedirs(OUT, exist_ok=True)
ASM = '../decomp/build/GFEE01/asm'
def parse(path):
    funcs = {}; cur = None
    for l in open(path, errors='replace'):
        m = re.match(r'\.fn (\S+),', l)
        if m: cur = m.group(1); funcs[cur] = []; continue
        if l.startswith('.endfn'): cur = None; continue
        m = re.match(r'/\* [0-9A-F]{8} [0-9A-F]{8}  [0-9A-F ]{11} \*/\t(\S+)\s*(.*)', l)
        if m and cur: funcs[cur].append((m.group(1), m.group(2).strip()))
    return funcs
orig = {}
for f in glob.glob(ASM + '/**/*.s', recursive=True):
    orig.update(parse(f))
NORM = {'lbzu': 'lbz', 'lbzx': 'lbz', 'lhzu': 'lhz', 'lhzx': 'lhz', 'lhau': 'lha', 'lhax': 'lha', 'lwzu': 'lwz',
        'lwzx': 'lwz', 'stbu': 'stb', 'stbx': 'stb', 'sthu': 'sth', 'sthx': 'sth', 'stwu': 'stw', 'stwx': 'stw',
        'lfsu': 'lfs', 'lfsx': 'lfs', 'stfsu': 'stfs', 'stfsx': 'stfs', 'lfdu': 'lfd', 'stfdu': 'stfd'}
def feats(ins):
    c = collections.Counter()
    for m, o in ins:
        mm = NORM.get(m, m)
        if m == 'bl':
            if not re.match(r'_(save|rest)(gpr|fpr)', o): c[('call', o)] += 1
            continue
        if mm in ('lbz', 'lhz', 'lha', 'lwz', 'lfs', 'lfd', 'stb', 'sth', 'stw', 'stfs', 'stfd'):
            r = re.match(r'[rf]\d+,\s*(-?0x[0-9a-f]+|-?\d+)\((r\d+)\)', o)
            if r and r.group(2) not in ('r1',):
                c[('mem', mm, int(r.group(1), 0))] += 1
            s = re.search(r'(lbl_[0-9A-F]{8}|\w+)@sda21', o)
            if s: c[('sym', s.group(1))] += 1
            continue
        if m in ('cmpwi', 'cmplwi', 'cmpw', 'cmplw'):
            p = o.split(',')[-1].strip()
            if m in ('cmpwi', 'cmplwi'): c[('cmp', m, int(p, 0))] += 1
            else: c[('cmpr', m)] += 1
            continue
        if m == 'li':
            p = o.split(',')[-1].strip()
            try: c[('li', int(p, 0))] += 1
            except: pass
            continue
        if m in ('lis',) or '@ha' in o:
            s = re.search(r'(\w+)@ha', o)
            if s: c[('sym', s.group(1))] += 1
            continue
    return c
sel = {}
for l in open('build/port-host/hostgen/selection.tsv'):
    p = l.rstrip('\n').split('\t')
    if len(p) >= 4 and p[1] == 'draft': sel[p[0]] = p[3]
# objects per source
bysrc = collections.defaultdict(list)
for fn, src in sel.items(): bysrc[src].append(fn)
nin = open('build.ninja', errors='replace').read()
gamecflags = None
m = re.search(r'build build/GFEE01/src/game/r8013CDCC/fn_8013CDCC\.o: mwcc\w* \$\n(?:.*\n){0,6}?\s*cflags = ((?:.*\$\n)*.*)\n', nin)
res = []
for src, fns in sorted(bysrc.items()):
    rel = src[len('src/'):]
    obj = 'build/GFEE01/src/' + rel.rsplit('.', 1)[0] + '.o'
    if not os.path.exists(obj):
        obj = os.path.join(OUT, rel.replace('/', '_') + '.o')
        if not os.path.exists(obj):
            # compile the wip draft with the game flags of a sibling unit
            sib = re.search(r'build build/GFEE01/src/game/[^:]+\.o: mwcc\w* \$\n\s*(src/game/[^ ]+)[^\n]*\n(?:.*\n)*?\s*mw_version = (\S+)\n\s*cflags = ((?:[^\n]*\$\n)*[^\n]*)\n', nin)
            mv, cf = sib.group(2), sib.group(3).replace('$\n', ' ')
            cmd = 'build/tools/wibo build/tools/sjiswrap.exe build/compilers/%s/mwcceppc.exe %s -c %s -o %s' % (mv, cf, src, obj)
            subprocess.run(cmd, shell=True, capture_output=True)
            if not os.path.exists(obj): continue
    s = os.path.join(OUT, rel.replace('/', '_') + '.s')
    if not os.path.exists(s) or os.path.getmtime(s) < os.path.getmtime(obj):
        subprocess.run(['build/tools/dtk', 'elf', 'disasm', obj, s], capture_output=True)
    if not os.path.exists(s): continue
    comp = parse(s)
    for fn in fns:
        if fn not in comp or fn not in orig: continue
        a, b = feats(orig[fn]), feats(comp[fn])
        miss = a - b; extra = b - a
        tot = sum(a.values()) or 1
        score = (sum(miss.values()) + sum(extra.values())) / tot
        res.append((score, fn, len(orig[fn]), src, miss, extra))
res.sort(key=lambda r: -r[0])
def fmt(c):
    out = []
    for k, n in sorted(c.items(), key=str):
        out.append(('%s' % ':'.join(str(x if not isinstance(x, int) else hex(x)) for x in k)) + ('x%d' % n if n > 1 else ''))
    return ' '.join(out)
for sc, fn, n, src, miss, extra in res:
    print('%.2f\t%s\t%d\t%s\tMISSING %s\tEXTRA %s' % (sc, fn, n, src, fmt(miss), fmt(extra)))
