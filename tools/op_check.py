#!/usr/bin/env python3
"""Semantic instruction classes a draft uses differently from the original.

  tools/op_check.py [--min N] [fn ...]

For every draft (or the listed functions) counts instructions per semantic class (signed vs
unsigned compares, signed vs unsigned divide/shift, sign/zero extension width, bitwise ops,
float arithmetic and compares, fused multiply-add, float<->int conversion) in the draft and
in the original and prints the classes whose counts differ by at least N (default 1).
Register allocation and scheduling do not change these counts, so a difference is a lead
for a wrong type (s32 vs u32 compare, s8 vs u8 field), a wrong operator, or a missing or
extra operation. Typical noise: duplicated tails (counts scale), compare folding (`cmpwi`
vs `clrlwi.`), and shifts that MWCC turns into rlwinm forms.
"""
import sys, os, json, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import float_check as fc  # noqa: E402  (chdir to the project root, object cache)
import draft_triage as dt  # noqa: E402
CLS = {
    'cmpw': 'cmp.s', 'cmpwi': 'cmp.s', 'cmplw': 'cmp.u', 'cmplwi': 'cmp.u',
    'divw': 'div.s', 'divwu': 'div.u', 'mullw': 'mul', 'mulli': 'mul', 'mulhw': 'mulh.s', 'mulhwu': 'mulh.u',
    'sraw': 'sra', 'srawi': 'sra', 'srw': 'srl', 'srwi': 'srl', 'slw': 'sll', 'slwi': 'sll',
    'extsb': 'ext.s8', 'extsh': 'ext.s16', 'clrlwi': 'clrl', 'lha': 'ld.s16', 'lhax': 'ld.s16', 'lhau': 'ld.s16',
    'lhz': 'ld.u16', 'lhzx': 'ld.u16', 'lhzu': 'ld.u16', 'lbz': 'ld.u8', 'lbzx': 'ld.u8', 'lbzu': 'ld.u8',
    'lwz': 'ld.32', 'lwzx': 'ld.32', 'lwzu': 'ld.32', 'stb': 'st.8', 'stbx': 'st.8', 'stbu': 'st.8',
    'sth': 'st.16', 'sthx': 'st.16', 'sthu': 'st.16', 'stw': 'st.32', 'stwx': 'st.32', 'stwu': 'st.32',
    'lfs': 'ld.f', 'lfsx': 'ld.f', 'lfd': 'ld.d', 'lfdx': 'ld.d', 'stfs': 'st.f', 'stfsx': 'st.f', 'stfd': 'st.d',
    'and': 'and', 'andi.': 'and', 'andis.': 'and', 'andc': 'andc', 'or': 'or', 'ori': 'or', 'oris': 'or',
    'xor': 'xor', 'xori': 'xor', 'xoris': 'xor', 'nor': 'not', 'neg': 'neg', 'subf': 'sub', 'subfic': 'sub',
    'fadds': 'fadd', 'fadd': 'fadd', 'fsubs': 'fsub', 'fsub': 'fsub', 'fmuls': 'fmul', 'fmul': 'fmul',
    'fdivs': 'fdiv', 'fdiv': 'fdiv', 'fmadds': 'fma', 'fmsubs': 'fma', 'fnmadds': 'fma', 'fnmsubs': 'fma',
    'fmadd': 'fma', 'fmsub': 'fma', 'fnmsub': 'fma', 'fnmadd': 'fma', 'fneg': 'fneg', 'fabs': 'fabs',
    'fcmpu': 'fcmp', 'fcmpo': 'fcmp', 'fctiwz': 'f2i', 'frsp': 'frsp',
    'bl': 'call', 'bctrl': 'icall', 'blr': 'ret',
}
SKIP_ST = True  # stack stores of the int->float idiom are noisy

def hist(ins):
    c = collections.Counter()
    for _, s in ins:
        mn, _, ops = s.partition(' ')
        if mn == 'bl' and ops.startswith(('_savegpr', '_restgpr', '_savefpr', '_restfpr')):
            continue
        if mn == 'xoris' and ops.endswith('0x8000'):
            continue  # int->float idiom
        k = CLS.get(mn)
        if k is None:
            continue
        if mn in ('cmpwi', 'cmplwi') and ops.endswith(', 0x0'):
            continue  # signedness of a compare with zero rarely matters (== / != 0)
        if SKIP_ST and k.startswith(('st.', 'ld.')) and ('(r1)' in ops):
            continue
        c[k] += 1
    return c

def main():
    args = sys.argv[1:]
    mn = 1
    if args[:1] == ['--min']:
        mn = int(args[1]); args = args[2:]
    cov = json.load(open('build/c_coverage.json')); idx = dt.asm_index()
    names = args or cov['functions']['draft']
    for fn in names:
        src = cov['files'].get(fn)
        if not src or fn not in idx:
            continue
        t = fc.object_text(src)
        if t is None:
            continue
        fns = dt.parse_fns(t)
        if fn not in fns:
            continue
        a, b = hist(fns[fn]), hist(idx[fn])
        d = {k: (a[k], b[k]) for k in set(a) | set(b) if abs(a[k] - b[k]) >= mn}
        if d:
            print('%s\t%s\t%s' % (fn, src, '  '.join('%s %d/%d' % (k, x, y) for k, (x, y) in sorted(d.items()))), flush=True)

main()
