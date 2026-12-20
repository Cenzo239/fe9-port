#!/usr/bin/env python3
"""Find C that leaves arguments implicitly in registers.

From the original asm, the argument registers each function reads before writing them
(r3-r10, f1-f8; a linear scan of the entry path that stops at the first call or branch;
a call or tail branch to a known function counts as reading that function's arguments,
iterated to a fixpoint; variadic functions count as no fixed arguments). Then in every
C/C++ file under src/:

  DEF   a definition `T fn_X(void) {` / `T fn_X() {` whose original reads argument registers
        (the C usually passes them on through an unprototyped or (void) callee: the bytes
        match but the C hides the parameter);
  CALL  a call `fn_X()` with no arguments to a function that reads argument registers.

Both are leads, not proofs: read the asm before changing a prototype. After a fix, check that
the objects are unchanged (md5 of build/GFEE01/src/**/*.o before/after ninja).

Usage: tools/implicit_args.py [--json arity.json] [--few] [--linear]

Arity is a CFG dataflow (registers read where no path from the entry wrote them; a register
written on only some paths is an uninitialised variable unless every write is r = f(r));
--linear uses the old straight-line scan up to the first branch. --few also lists definitions
that have parameters, but fewer than the asm reads (FEW).
"""
import sys, os, re, json, glob
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import draft_triage as dt  # noqa: E402
ROOT = dt.ROOT
os.chdir(ROOT)
idx = dt.asm_index()
REGS=re.compile(r'\b(r\d+|f\d+)\b')
AR={}
def arity(ins):
    written=set(); used=set()
    for pc,i in ins:
        mn,_,ops=i.partition(' ')
        regs=REGS.findall(ops.split('#')[0])
        if mn in ('bl','b') and ops.strip() in AR:
            n,nf=AR[ops.strip()]
            for k in range(n):
                r='r%d'%(3+k)
                if r not in written: used.add(r)
            for k in range(nf):
                r='f%d'%(1+k)
                if r not in written: used.add(r)
            break
        if mn in ('bl',):
            break
        if mn in ('blr','bctr','b','bctrl'):
            # reads at blr: r3 as return value doesn't count
            break
        # destination is first operand for most, except stores/compares/mtctr etc
        if mn.startswith('st') or mn.startswith('cmp') or mn in('mtctr','mtlr','mtspr','mtcrf','dcbf','dcbi','dcbst','dcbz','icbi','tw','twi','mtmsr','mtfsf','mtsr','psq_st','psq_stx','stmw') or mn.startswith('psq_st') or mn.startswith('b'):
            srcs=regs; dsts=[]
        elif mn=='lmw':
            srcs=regs[1:]; dsts=[]
        elif mn.startswith('stmw'):
            srcs=[]; dsts=[]
        else:
            dsts=regs[:1]; srcs=regs[1:]
            if mn in ('rlwimi','insrwi','inslwi'): srcs=regs
            if re.match(r'(lbzu|lhzu|lwzu|lhau|lfsu|lfdu|lbzux|lwzux)$',mn): dsts=regs[:2]
        for r in srcs:
            if r not in written: used.add(r)
        if mn=='mr' and len(regs)==2: pass
        for r in dsts: written.add(r)
    ints=[r for r in ('r3','r4','r5','r6','r7','r8','r9','r10') if r in used]
    flts=[r for r in ('f1','f2','f3','f4','f5','f6','f7','f8') if r in used]
    n=max([int(r[1:])-2 for r in ints],default=0)
    nf=max([int(r[1:]) for r in flts],default=0)
    return n,nf
AR={k:(0,0) for k in idx}
for it in range(8):
    new={k:arity(v) for k,v in idx.items()}
    new={k:((0,0) if v==(8,8) or any('crclr' in i or 'bne cr1' in i for _,i in idx[k][:12]) and v[0]>=6 else v) for k,v in new.items()}
    if new==AR: break
    AR=new
out=AR
AR = {k: (0, 0) for k in idx}
for it in range(8):
    new = {k: arity(v) for k, v in idx.items()}
    new = {k: ((0, 0) if v == (8, 8) or any('crclr' in i or 'bne cr1' in i for _, i in idx[k][:12]) and v[0] >= 6 else v)
           for k, v in new.items()}
    if new == AR:
        break
    AR = new

SAVEREST = re.compile(r'_(save|rest)[gf]pr_\d+$')
VOLATILE = {'r0'} | {'r%d' % k for k in range(3, 13)} | {'f%d' % k for k in range(0, 14)}
ARGREGS = ['r%d' % k for k in range(3, 11)] + ['f%d' % k for k in range(1, 9)]


def _sd(mn, regs):
    if mn.startswith('st') or mn.startswith('cmp') or mn in ('mtctr', 'mtlr', 'mtspr', 'mtcrf', 'dcbf', 'dcbi', 'dcbst', 'dcbz', 'icbi', 'tw', 'twi', 'mtmsr', 'mtfsf', 'mtsr') or mn.startswith('psq_st') or mn.startswith('b'):
        if mn.startswith('stmw') or mn.startswith('stswi'):
            return regs[1:], []
        if re.match(r'st\w*u x?$', mn) or re.match(r'st\w*ux?$', mn):
            return regs, regs[1:2]
        return regs, []
    if mn == 'lmw':
        return regs[1:], []
    srcs, dsts = regs[1:], regs[:1]
    if mn in ('rlwimi', 'insrwi', 'inslwi'):
        srcs = regs
    if re.match(r'(lbzu|lhzu|lwzu|lhau|lfsu|lfdu|lbzux|lhzux|lwzux|lfsux|lfdux)$', mn):
        dsts = regs[:2]
    return srcs, dsts


def flow_arity(ins):
    """Argument registers read where no path from the entry has written them (CFG dataflow over
    may-defined sets: a register written on only some paths before a read is an uninitialised
    variable, not an argument)."""
    if not ins:
        return (0, 0)
    pcs = [pc for pc, _ in ins]
    at = {pc: k for k, pc in enumerate(pcs)}
    leaders = {0}
    succ_of = {}
    for k, (pc, i) in enumerate(ins):
        mn, _, ops = i.partition(' ')
        if mn.startswith('b') and mn not in ('bl', 'bctrl', 'blrl'):
            if k + 1 < len(ins):
                leaders.add(k + 1)
            m = re.search(r'\.L_([0-9A-F]{8})', ops)
            if m and int(m.group(1), 16) in at:
                leaders.add(at[int(m.group(1), 16)])
    starts = sorted(leaders)
    blocks = []
    for n, st in enumerate(starts):
        en = starts[n + 1] if n + 1 < len(starts) else len(ins)
        blocks.append((st, en))
    bidx = {st: n for n, (st, en) in enumerate(blocks)}
    succs = []
    for st, en in blocks:
        mn, _, ops = ins[en - 1][1].partition(' ')
        out = []
        m = re.search(r'\.L_([0-9A-F]{8})', ops)
        tgt = bidx.get(at.get(int(m.group(1), 16), -1)) if m else None
        if mn in ('blr', 'bctr', 'rfi') or (mn == 'b' and not m):
            pass
        elif mn == 'b':
            out = [tgt]
        elif mn.startswith('b') and mn not in ('bl', 'bctrl', 'blrl'):
            out = [x for x in (tgt, bidx.get(en)) if x is not None]
            if mn.startswith('bdnz') or mn.startswith('bdz'):
                pass
        else:
            if en < len(ins):
                out = [bidx[en]]
        succs.append([x for x in out if x is not None])
    used = set()

    def walk(b, defined, record):
        st, en = blocks[b]
        d = set(defined)
        for pc, i in ins[st:en]:
            mn, _, ops = i.partition(' ')
            regs = REGS.findall(ops.split('#')[0])
            tgt = ops.strip()
            if mn in ('bl', 'b') and tgt in AR:
                n, nf = AR[tgt]
                for k in range(n):
                    r = 'r%d' % (3 + k)
                    if r not in d and record:
                        used.add(r)
                for k in range(nf):
                    r = 'f%d' % (1 + k)
                    if r not in d and record:
                        used.add(r)
                d |= VOLATILE
                continue
            if mn == 'bl' and SAVEREST.match(tgt):
                continue  # _savegpr_N/_restgpr_N leave r3-r10 and f1-f8 alone
            if mn in ('bl', 'bctrl', 'blrl'):
                d |= VOLATILE
                continue
            if mn in ('blr', 'bctr'):
                continue
            srcs, dsts = _sd(mn, regs)
            if record:
                for r in srcs:
                    if r not in d:
                        used.add(r)
            d |= set(dsts)
        return frozenset(d)
    def solve(meet):
        IN = [None] * len(blocks)
        IN[0] = frozenset()
        changed = True
        rounds = 0
        while changed and rounds < 50:
            changed = False
            rounds += 1
            for b in range(len(blocks)):
                if IN[b] is None:
                    continue
                o = walk(b, IN[b], False)
                for t in succs[b]:
                    new = o if IN[t] is None else meet(IN[t], o)
                    if new != IN[t]:
                        IN[t] = new
                        changed = True
        return IN
    MUST = solve(lambda a, b: a & b)
    MAY = solve(lambda a, b: a | b)
    # registers every write of which also reads them (r = f(r): an argument used as an
    # induction variable); a register written plainly on some path before a read is an
    # uninitialised variable, not an argument
    selfupd = {}
    for k, (pc, i) in enumerate(ins):
        bk = max(n for n, (st, en) in enumerate(blocks) if st <= k)
        if not succs[bk]:
            continue  # writes in exit blocks (return value set before blr) reach no read
        mn, _, ops = i.partition(' ')
        regs = REGS.findall(ops.split('#')[0])
        srcs, dsts = _sd(mn, regs)
        for r in dsts:
            selfupd[r] = selfupd.get(r, True) and r in srcs
    for b in range(len(blocks)):
        if MUST[b] is None:
            continue
        used_must = set()
        used.clear() if False else None
        before = set(used)
        walk(b, MUST[b], True)
        new = used - before
        if new:
            # keep only those not may-defined (or induction-only) at their read
            used_may = set(used)
            used.difference_update(new)
            walk(b, MAY[b] if MAY[b] is not None else MUST[b], True)
            may_new = used - before
            used.difference_update(may_new)
            used.update(r for r in new if r in may_new or selfupd.get(r, False))
    ints = [r for r in ARGREGS[:8] if r in used]
    flts = [r for r in ARGREGS[8:] if r in used]
    n = max([int(r[1:]) - 2 for r in ints], default=0)
    nf = max([int(r[1:]) for r in flts], default=0)
    return n, nf



def entry_regs_at(ins, target_pc):
    """Argument registers that no path from the entry has written when target_pc executes."""
    may = {}
    pcs = [pc for pc, _ in ins]
    at = {pc: k for k, pc in enumerate(pcs)}
    leaders = {0}
    for k, (pc, i) in enumerate(ins):
        mn, _, ops = i.partition(' ')
        if mn.startswith('b') and mn not in ('bl', 'bctrl', 'blrl'):
            if k + 1 < len(ins):
                leaders.add(k + 1)
            m = re.search(r'\.L_([0-9A-F]{8})', ops)
            if m and int(m.group(1), 16) in at:
                leaders.add(at[int(m.group(1), 16)])
    starts = sorted(leaders)
    blocks = [(st, starts[n + 1] if n + 1 < len(starts) else len(ins)) for n, st in enumerate(starts)]
    bidx = {st: n for n, (st, en) in enumerate(blocks)}
    succs = []
    for st, en in blocks:
        mn, _, ops = ins[en - 1][1].partition(' ')
        m = re.search(r'\.L_([0-9A-F]{8})', ops)
        tgt = bidx.get(at.get(int(m.group(1), 16), -1)) if m else None
        if mn in ('blr', 'bctr', 'rfi') or (mn == 'b' and not m):
            out = []
        elif mn == 'b':
            out = [tgt]
        elif mn.startswith('b') and mn not in ('bl', 'bctrl', 'blrl'):
            out = [tgt, bidx.get(en)]
        else:
            out = [bidx.get(en)] if en < len(ins) else []
        succs.append([x for x in out if x is not None])

    def step(d, i):
        mn, _, ops = i.partition(' ')
        if mn == 'bl' and SAVEREST.match(ops.strip()):
            return d
        if mn in ('bl', 'bctrl', 'blrl'):
            return d | VOLATILE
        if mn.startswith('b'):
            return d
        srcs, dsts = _sd(mn, REGS.findall(ops.split('#')[0]))
        return d | set(dsts)
    IN = [None] * len(blocks)
    IN[0] = frozenset()
    changed = True
    while changed:
        changed = False
        for b, (st, en) in enumerate(blocks):
            if IN[b] is None:
                continue
            d = set(IN[b])
            for pc, i in ins[st:en]:
                d = step(d, i)
            for t in succs[b]:
                new = frozenset(d) if IN[t] is None else IN[t] | frozenset(d)
                if new != IN[t]:
                    IN[t] = new
                    changed = True
    k = at[target_pc]
    b = max(n for n, (st, en) in enumerate(blocks) if st <= k)
    if IN[b] is None:
        return set()
    d = set(IN[b])
    for pc, i in ins[blocks[b][0]:k]:
        d = step(d, i)
    return {r for r in ARGREGS if r not in d}

if '--linear' not in sys.argv:
    AR = {k: (0, 0) for k in idx}
    for it in range(10):
        new = {k: flow_arity(v) for k, v in idx.items()}
        new = {k: ((0, 0) if v == (8, 8) or any('crclr' in i or 'bne cr1' in i for _, i in idx[k][:12]) and v[0] >= 6 else v)
               for k, v in new.items()}
        if new == AR:
            break
        AR = new
if '--json' in sys.argv:
    json.dump(AR, open(sys.argv[sys.argv.index('--json') + 1], 'w'))

def sd(mn, regs):
    if mn.startswith('st') or mn.startswith('cmp') or mn in ('mtctr','mtlr','mtspr','mtcrf','dcbf','dcbi','dcbst','dcbz','icbi','tw','twi','mtmsr','mtfsf','mtsr') or mn.startswith('psq_st') or mn.startswith('b'):
        return regs, []
    if mn == 'lmw':
        return regs[1:], []
    if mn.startswith('stmw'):
        return [], []
    srcs, dsts = regs[1:], regs[:1]
    if mn in ('rlwimi','insrwi','inslwi'): srcs = regs
    if re.match(r'(lbzu|lhzu|lwzu|lhau|lfsu|lfdu|lbzux|lwzux)$', mn): dsts = regs[:2]
    return srcs, dsts
# RES[fn] = set of 'r3'/'f1' that some caller reads after calling fn (directly, or by returning it)
RES = {k: set() for k in idx}
RESBY = {k: {} for k in idx}
for it in range(8):
    chg = False
    for k, ins in idx.items():
        for j, (pc, i) in enumerate(ins):
            mn, _, ops = i.partition(' ')
            tgt = ops.strip()
            if tgt not in idx:
                continue
            if mn == 'b':
                got = set(RES[k])
            elif mn == 'bl':
                got = set(); written = set()
                for pc2, i2 in ins[j + 1:]:
                    mn2, _, ops2 = i2.partition(' ')
                    regs = REGS.findall(ops2.split('#')[0])
                    if mn2 == 'blr':
                        got |= {r for r in ('r3', 'f1') if r in RES[k] and r not in written}
                        break
                    if mn2 in ('bl', 'b', 'bctr', 'bctrl') or mn2.startswith('b'):
                        if mn2.startswith('b') and mn2 not in ('bl', 'b', 'bctr', 'bctrl', 'blr') and not ops2.startswith('.L'):
                            pass
                        if mn2 not in ('bl', 'bctrl', 'b', 'bctr', 'blr'):
                            # conditional branch: stop, but it may read cr only
                            break
                        break
                    srcs, dsts = sd(mn2, regs)
                    for r in ('r3', 'f1'):
                        if r in srcs and r not in written:
                            got.add(r)
                    written |= set(dsts)
                    if 'r3' in written and 'f1' in written:
                        break
            else:
                continue
            for r in got:
                RESBY[tgt].setdefault(r, set()).add(k)
            if not got <= RES[tgt]:
                RES[tgt] |= got; chg = True
    if not chg:
        break
DEF=re.compile(r'^(?:extern\s+"C"\s+)?[A-Za-z_][\w \*]*?\b(fn_[0-9A-F]{8})\s*\(\s*(void)?\s*\)\s*\{', re.M)
CALL=re.compile(r'\b(fn_[0-9A-F]{8})\s*\(\s*\)')
defs=[];calls={}
for p in sorted(glob.glob('src/**/*.c',recursive=True)+glob.glob('src/**/*.cpp',recursive=True)):
    s=open(p,errors='replace').read()
    for m in DEF.finditer(s):
        fn=m.group(1)
        if fn in AR and (AR[fn][0]>0):
            defs.append((fn,AR[fn],p))
    for m in CALL.finditer(s):
        fn=m.group(1)
        # skip declarations: preceded by type on same line ending with ';' and no '='
        line=s[s.rfind('\n',0,m.start())+1:s.find('\n',m.end())]
        if re.match(r'^\s*(extern\s+("C"\s+)?)?[\w\s\*]+\b'+fn+r'\s*\(\s*\)\s*;',line): continue
        st = max(s.rfind(';', 0, m.start()), s.rfind('{', 0, m.start()), s.rfind('}', 0, m.start())) + 1
        pre = s[st:m.start()]
        if re.fullmatch(r'\s*(extern\s+("C"\s+)?)?(static\s+)?[A-Za-z_][\w\s\*]*', pre) and not re.search(r'\b(return|else|do|case|goto)\b', pre) and re.match(r'\s*;', s[m.end():]):
            continue  # a declaration in a list of declarations on one line
        if fn in AR and AR[fn][0]>0:
            calls.setdefault(fn,[]).append(p)
print("definitions without params whose asm reads int arg regs:",len(defs))
for d in defs: print(' DEF',*d)
RDEF = re.compile(r'^(?:extern\s+"C"\s+)?(?:static\s+|inline\s+)*(void|[A-Za-z_][\w \*]*?)\s*\b(fn_[0-9A-F]{8})\s*\(([^;{)]*)\)\s*\{', re.M)
rets = []
for p in sorted(glob.glob('src/**/*.c', recursive=True) + glob.glob('src/**/*.cpp', recursive=True)):
    s = open(p, errors='replace').read()
    for m in RDEF.finditer(s):
        fn = m.group(2)
        if fn not in RES or not RES[fn]:
            continue
        rt = m.group(1).strip()
        if re.search(r'\basm\b', rt) or re.match(r'\s*(nofralloc|asm\b)', s[m.end():m.end()+40].strip()):
            continue
        # body
        i = m.end(); depth = 1
        while depth and i < len(s):
            c = s[i]; depth += (c == '{') - (c == '}'); i += 1
        body = s[m.end():i]
        if rt == 'void' or rt.endswith(' void'):
            rets.append((fn, 'void', sorted(RES[fn]), p))
        elif not re.search(r'\breturn\b', body) or re.search(r'\breturn\s*;', body):
            rets.append((fn, 'noreturn', sorted(RES[fn]), p))
print("definitions whose result a caller uses but that are void / don't return a value:", len(rets))
for r in rets: print(' RET', *r)
FEWDEF = re.compile(r'^(?:extern\s+"C"\s+)?(?:static\s+|inline\s+)*[A-Za-z_][\w \t\*]*?\b(fn_[0-9A-F]{8})\s*\(([^;{}()]*)\)\s*\{', re.M)
few = []
for p in sorted(glob.glob('src/**/*.c', recursive=True) + glob.glob('src/**/*.cpp', recursive=True)):
    s = open(p, errors='replace').read()
    for m in FEWDEF.finditer(s):
        fn, ps = m.group(1), m.group(2).strip()
        if fn not in AR or ps in ('', 'void') or '...' in ps:
            continue
        pl = [x.strip() for x in ps.split(',')]
        ni = sum(1 for x in pl if not re.search(r'\b(f32|f64|float|double)\b', x) or '*' in x)
        nf = len(pl) - ni
        if AR[fn][0] > ni or AR[fn][1] > nf:
            few.append((fn, AR[fn], '%d+%df' % (ni, nf), p))
print("definitions with fewer parameters than the asm reads:", len(few))
if '--few' in sys.argv:
    for r in few: print(' FEW', *r)
print("calls with () to functions reading int args:",sum(len(v) for v in calls.values()))
for k,v in sorted(calls.items()): print(' CALL',k,AR[k],len(v),sorted(set(v))[:4])
