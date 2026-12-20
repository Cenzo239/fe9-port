#!/usr/bin/env python3
# passthru.py: call sites in linked game C that pass fewer arguments than the callee's
# definition where the callee reads the missing register. For each, where the console caller's
# value comes from: 'set' (written before the bl), 'ret' (result of an earlier call: r3/f1),
# 'param' (caller's own incoming register, nothing wrote it). Run from the repo root after host_build.sh (gen TUs, defs.tsv, selection.tsv).
import glob, re, os, sys, collections
ASM = '../decomp/build/GFEE01/asm'
NOWRITE = ('st', 'cmp', 'mt', 'dcb', 'icb', 'sync', 'isync', 'tw', 'psq_st', 'eieio', 'cr', 'mcrf', 'sc', 'rfi')
funcs = {}
for f in glob.glob(ASM + '/**/*.s', recursive=True):
    cur = None
    for l in open(f, errors='replace'):
        m = re.match(r'\.fn (\S+),', l)
        if m: cur = m.group(1); funcs[cur] = []; continue
        if l.startswith('.endfn'): cur = None; continue
        m = re.match(r'/\* ([0-9A-F]{8}) [0-9A-F]{8}  [0-9A-F ]{11} \*/\t(\S+)\s*(.*)', l)
        if m and cur: funcs[cur].append((m.group(2), m.group(3).strip()))
def writes(mn, ops):
    if mn.startswith('b') or mn.startswith(NOWRITE) and not mn.startswith('stwu'): return None
    if mn.startswith('stwu') or mn.startswith('stmw'): return None
    d = ops.split(',')[0].strip()
    return d if re.match(r'^[rf]\d+$', d) else None
def regs_read(mn, ops):
    parts = [p.strip() for p in ops.split(',')]
    w = writes(mn, ops)
    src = parts[1:] if w else parts
    out = set()
    for p in src:
        for r in re.findall(r'\b([rf]\d+)\b', p): out.add(r)
    return out
def used_regs(fn):
    """registers the function reads before writing them (linear approximation)"""
    seen_w = set(); used = set()
    for mn, ops in funcs.get(fn, [])[:200]:
        for r in regs_read(mn, ops):
            if r not in seen_w: used.add(r)
        if mn == 'bl': break
        w = writes(mn, ops)
        if w: seen_w.add(w)
        if mn.startswith('lmw'):
            pass
    return used
def origin(fn, idx, reg):
    """walk back from instruction idx: 'set', 'ret', 'param'"""
    ins = funcs[fn]
    for j in range(idx - 1, -1, -1):
        mn, ops = ins[j]
        if mn == 'bl':
            return 'ret' if reg in ('r3', 'f1', 'r4') else 'clobbered'
        if writes(mn, ops) == reg:
            return 'set:%s %s' % (mn, ops)
    return 'param'
defs = {}
for l in open('build/port-host/tu/defs.tsv'):
    p = l.rstrip('\n').split('\t')
    if len(p) < 3 or p[1] == '?': continue
    ps = p[2].strip()
    params = [] if ps in ('void', '') else [x.strip() for x in ps.split(',')]
    defs[p[0]] = (p[1], params)
def regs(params):
    out = []; gi = 3; fi = 1
    for t in params:
        if t == '...': return None
        if re.search(r'\b(f32|f64|float|double)\b', t) and '*' not in t: out.append('f%d' % fi); fi += 1
        else: out.append('r%d' % gi); gi += 1
    return out
sel = {}
for l in open('build/port-host/hostgen/selection.tsv'):
    p = l.rstrip('\n').split('\t')
    if len(p) >= 4 and p[3] not in ('-', ''): sel[p[0]] = p[3]
def body(text, fn):
    m = re.search(r'^[^\n;]*\b%s\s*\([^;{]*\)\s*\{' % fn, text, re.M)
    if not m: return None
    i = m.end(); d = 1
    while d and i < len(text):
        d += text[i] == '{'; d -= text[i] == '}'; i += 1
    return text[m.end():i]
def callargs(b, callee):
    out = []
    for m in re.finditer(r'(?<![\w.>])%s\s*\(' % callee, b):
        i = m.end(); d = 1; n = 0; nonempty = False
        while d and i < len(b):
            c = b[i]
            if c in '([{': d += 1
            elif c in ')]}': d -= 1
            elif c == ',' and d == 1: n += 1
            if d and not c.isspace(): nonempty = True
            i += 1
        out.append((n + 1 if nonempty else 0, b[m.start():i][:160].replace('\n', ' ')))
    return out
SCAL = set('void char short int long float double signed unsigned s8 u8 s16 u16 s32 u32 s64 u64 f32 f64 BOOL bool const volatile size_t'.split())
cache = {}
res = []
usedc = {}
for caller, ins in funcs.items():
    src = sel.get(caller)
    if not src: continue
    g = os.path.join('build/port-host/tu/gen', src + ('' if src.endswith('.cpp') else '.cpp'))
    if not os.path.exists(g): g = os.path.join('build/port-host/tu/gen', src)
    if not os.path.exists(g): continue
    if g not in cache: cache[g] = open(g, errors='replace').read()
    text = cache[g]
    b = body(text, caller)
    if b is None: continue
    sites = [(k, ops) for k, (mn, ops) in enumerate(ins) if mn == 'bl']
    for callee in sorted(set(o for _, o in sites)):
        if callee not in defs: continue
        pr = regs(defs[callee][1])
        if not pr: continue
        cs = callargs(b, callee)
        if not cs: continue
        # struct-return declarations (hidden pointer): skip
        dm = list(re.finditer(r'([A-Za-z_]\w*)\s*\**\s*(?<![\w.>])%s\s*\(' % callee, text))
        if dm and dm[-1].group(1) not in SCAL and dm[-1].group(1) not in ('return', 'extern', 'static', 'inline') and '*' not in text[dm[-1].start():dm[-1].end()]:
            continue
        if callee not in usedc: usedc[callee] = used_regs(callee)
        n = min(c for c, _ in cs)
        if n >= len(pr): continue
        miss = [r for r in pr[n:] if r in usedc[callee]]
        if not miss: continue
        origs = []
        for k, o in sites:
            if o != callee: continue
            origs.append(';'.join('%s=%s' % (r, origin(caller, k, r)) for r in miss))
        res.append((caller, callee, n, len(pr), ' | '.join(sorted(set(origs))), src))
for r in sorted(res):
    print('\t'.join(map(str, r)))
