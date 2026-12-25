"""retthis.py: host_tu pass "retthis" (docs/port/MONKEY.md, monkey round 3).

MWCC constructors (and a few other functions) leave their first argument in r3: `this` comes
back as the result, and callers use it (`p = fn_80174998(p, ...)`, a `new` expression). The C
definitions are often written `void fn_X(T *p, ...)`; clang leaves whatever x0 held at the
end, so the caller got garbage (monkey testing: the trade panel's help object was the vtable
address lbl_80295160, fn_80174B10+1120).

The set of such functions comes from the asm (build/GFEE01/asm, the dtk split): every `blr`
of the function returns the incoming r3, either untouched (no call, no write to r3 before it in
its block) or through `mr r3, rN` from a non-volatile register whose only write is `mr rN, r3`
in the prologue. For each `void` definition of such a function in a TU, the definition is
renamed fn_X__fe9b and a wrapper `void fn_X(params) { fn_X__fe9b(args); FE9 x0 = arg0; }` is
added on the line of its closing brace (the signature stays `void`: declarations elsewhere in
the TU keep matching). Kept only when the TU compiles. HTU_NO_RETTHIS=1 disables the pass;
`python3 tools/port/retthis.py` lists the set.
"""
import os, re, sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
ASM = os.path.join(ROOT, 'build', 'GFEE01', 'asm')
CACHE = os.path.join(ROOT, 'build', 'port-host', 'tu', 'retthis.txt')

INS = re.compile(r'^/\* [0-9A-F]{8} [0-9A-F]{8}  [0-9A-F ]{11} \*/\s+(\S+)\s*(.*)$')
NONVOL = {'r%d' % i for i in range(14, 32)}
NOWRITE = ('stw', 'sth', 'stb', 'stfs', 'stfd', 'stmw', 'cmp', 'cmpw', 'cmpwi', 'cmplw', 'cmplwi', 'b', 'bl', 'blr',
           'bctr', 'bctrl', 'mtlr', 'mtctr', 'stwx', 'sthx', 'stbx', 'stfsx', 'stfdx', 'stwu', 'stwux', 'psq_st',
           'psq_stx', 'fcmpu', 'fcmpo', 'mtcrf', 'sync', 'isync', 'dcbf', 'dcbst', 'dcbi', 'icbi', 'mtspr', 'crxor',
           'cror', 'crclr', 'crset', 'mtfsf', 'mtfsb0', 'mtfsb1', 'stfiwx', 'dcbz', 'dcbt', 'sc', 'rfi', 'tw', 'twi',
           'nop', 'blrl', 'bdnz', 'bdz')


def written(op, args):
    """GPR written by the instruction (or None); `bl` handled by the caller"""
    if op.startswith('b') or op.startswith('st') or op.startswith('cmp') or op in NOWRITE or op.startswith('f') \
            or op.startswith('ps_') or op.startswith('mt') or op.startswith('dcb') or op.startswith('psq_l'):
        if op.startswith('lwzu') or op.startswith('stwu') or op.startswith('lbzu') or op.startswith('lhzu'):
            pass
        return None
    a = [x.strip() for x in args.split(',')]
    if a and re.match(r'^r\d+$', a[0]):
        return a[0]
    return None


def analyse(lines):
    """lines of one .fn ... .endfn -> True when every blr returns the incoming r3"""
    ins = []
    for l in lines:
        if re.match(r'^\.L_[0-9A-F]+:', l) or re.match(r'^\w+:$', l.strip()):
            ins.append(('LABEL', ''))
            continue
        m = INS.match(l)
        if m:
            ins.append((m.group(1), m.group(2).split('#')[0].strip()))
    if not any(op == 'blr' for op, _ in ins):
        return False
    # aliases: non-volatile rN whose only write is `mr rN, r3` before any write to r3 / call
    alias, r3w = set(), False
    writes = {}
    for op, args in ins:
        w = written(op, args)
        if op in ('bl', 'bctrl', 'blrl'):
            r3w = True
        if w:
            restore = op in ('lwz', 'lmw') and args.replace(' ', '').endswith('(r1)')   # epilogue
            if not restore:
                writes[w] = writes.get(w, 0) + 1
            src_ = args.split(',')[1].strip() if op == 'mr' else None
            if op == 'mr' and w in NONVOL and ((src_ == 'r3' and not r3w) or src_ in alias):
                alias.add(w)
            if w == 'r3':
                r3w = True
    alias = {r for r in alias if writes.get(r) == 1}
    anycall = any(op in ('bl', 'bctrl', 'blrl') for op, _ in ins)
    r3ever = writes.get('r3', 0) > 0
    for i, (op, _a) in enumerate(ins):
        if op != 'blr':
            continue
        ok = None
        for j in range(i - 1, -1, -1):
            op2, a2 = ins[j]
            if op2 == 'LABEL':
                ok = not anycall and not r3ever
                break
            if op2 in ('bl', 'bctrl', 'blrl'):
                ok = False
                break
            if written(op2, a2) == 'r3':
                ok = op2 == 'mr' and a2.split(',')[1].strip() in alias
                break
        if ok is None:
            ok = True   # reached the function start: r3 never written on this path
        if not ok:
            return False
    return True


def scan():
    out = set()
    for dp, _dn, fns in os.walk(ASM):
        for fn in fns:
            if not fn.endswith('.s'):
                continue
            cur, body = None, []
            for l in open(os.path.join(dp, fn), encoding='latin-1'):
                if l.startswith('.fn '):
                    cur, body = l.split()[1].rstrip(','), []
                elif l.startswith('.endfn ') and cur:
                    if analyse(body):
                        out.add(cur)
                    cur = None
                elif cur:
                    body.append(l.rstrip('\n'))
    return out


_SET = None


def the_set():
    global _SET
    if _SET is None:
        try:
            _SET = set(open(CACHE).read().split())
        except OSError:
            if not os.path.isdir(ASM):
                _SET = set()
                return _SET
            _SET = scan()
            os.makedirs(os.path.dirname(CACHE), exist_ok=True)
            tmp = CACHE + '.%d' % os.getpid()
            with open(tmp, 'w') as f:
                f.write('\n'.join(sorted(_SET)) + '\n')
            try:
                os.replace(tmp, CACHE)
            except PermissionError:
                # Windows: another worker of host_tu.py wrote the same list first and has it
                # open; its copy is just as good (first build in a new folder)
                os.remove(tmp)
    return _SET


DEF_RX = re.compile(r'^(\s*(?:extern\s+"C"\s+)?)void(\s+)(fn_[0-9A-F]{8})(\s*\()([^()]*)(\)\s*\{)')


def params_of(ps):
    ps = ps.strip()
    if not ps or ps == 'void':
        return None
    names = []
    for p in ps.split(','):
        p = p.strip()
        if p == '...' or '(' in p or '[' in p:
            return None
        m = re.search(r'([A-Za-z_]\w*)\s*$', p)
        if not m or re.match(r'^(?:const\s+|volatile\s+|unsigned\s+|signed\s+|struct\s+)*[A-Za-z_]\w*\s*\**\s*$', p) and '*' not in p and len(p.split()) < 2:
            return None
        names.append(m.group(1))
    return names


def apply(lines, src, lang, fixes, report, compile_tu, raw=False, view=None):
    if lang != 'c++' or os.environ.get('HTU_NO_RETTHIS'):
        return lines
    S = the_set()
    if not S:
        return lines
    # view: the lines with the dead branch of `#if TARGET_PC` blanked (host_tu.pc_view); a definition
    # with two heads (`#if TARGET_PC` s32, `#else` s8: fn_800381EC) otherwise got a wrapper for each,
    # and the extern "C" one was the dead s8 one
    view = view if view and len(view) == len(lines) else lines
    edits = []
    for i, l in enumerate(view):
        m = DEF_RX.match(l)
        if not m or m.group(3) not in S:
            continue
        names = params_of(m.group(5))
        if not names:
            continue
        # the closing brace of the definition
        d, end = 0, None
        for k in range(i, len(view)):
            s = view[k]
            st = s.find('{') if k == i else 0
            for c in s[st:] if k == i else s:
                if c == '{':
                    d += 1
                elif c == '}':
                    d -= 1
                    if d == 0:
                        end = k
                        break
            if end is not None:
                break
        if end is None:
            continue
        name = m.group(3)
        head = l[:m.start(3)] + name + '__fe9b' + l[m.end(3):]
        wrap = (' %svoid %s(%s) { %s__fe9b(%s); FE9_SET_RET0(%s); }'
                % (m.group(1).strip() + ' ' if m.group(1).strip() else '', name, m.group(5), name, ', '.join(names), names[0]))
        edits.append((name, i, head, end, wrap))
    if not edits:
        return lines

    def build(es):
        t = list(lines)
        for _n, i, head, end, wrap in es:
            if i == end:
                t[i] = head + wrap
            else:
                t[i] = head
                t[end] = t[end] + wrap
        return t

    ok, _d = compile_tu(build(edits), src, lang, raw)
    if not ok:
        good = []
        for e in edits:
            if compile_tu(build(good + [e]), src, lang, raw)[0]:
                good.append(e)
        edits = good
    if edits:
        fixes['retthis'] += len(edits)
        lines = build(edits)
    return lines


if __name__ == '__main__':
    s = scan()
    print('\n'.join(sorted(s)))
    print(len(s), 'functions return their first argument', file=sys.stderr)
