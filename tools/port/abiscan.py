"""abiscan.py: struct arguments / results of indirect calls in the host TUs (clang AST).

MWCC passes a struct argument by value as the address of a copy, and returns a struct through a
hidden result pointer in r3. arm64 (clang) passes a trivially copyable struct of up to 16 bytes
(or a float / double HFA of up to four members) in registers, and returns small structs in
registers, larger ones through x8. Direct calls are handled by host_tu's abi pass (declaration
against the definition); indirect calls (vconv dispatchers fe9_vcall_vt, raw function pointers,
native virtual calls) are not: caller and callee meet only at run time through a GameCube
vtable or a function pointer word. This scan lists

  call  every indirect call whose callee type takes or returns a struct by value
  def   every game function definition that takes a register-passed struct by value or
        returns a struct by value (the callee side)

with the AArch64 class of each struct parameter: `reg` (bytes in GPRs / FPRs: differs from a
pointer callee) or `ind` (address of a copy: same as MWCC). Scalar wrappers (ptr32, be32,
fe9_parg, ...) are left out. Output: JSON lines (build/abiscan.jsonl by default).

  tools/port/abiscan.py [-j 4] [--only REGEX] [--out FILE]
  tools/port/abiscan.py --check [FILE]      # cross-check calls against the definitions

--check compares every direct / cast call to a game function (fn_XXXXXXXX) whose call type has
a struct parameter or result with the host definition (`fdef` records): BAD when one side has a
register-passed struct and the other a pointer / scalar, or when the call expects a struct
result and the definition takes the result slot as a leading pointer (MWCC form), or the other
way round. Indirect calls with register-passed structs (vconv dispatchers, fe9_vcall, function
pointers) are listed as IND: their callees come from GameCube vtables / pointer words and must be
checked against the asm.
"""
import argparse, json, os, re, shlex, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
CC = os.path.join(ROOT, 'build', 'port-gfx', 'compile_commands.json')
GEN = os.path.join(ROOT, 'build', 'port-host', 'tu', 'gen')

# wrappers that stand for a scalar (one register, like the MWCC value)
WRAP = re.compile(r"^(?:const\s+)?(?:ptr32|pp32|i32ret|bptr32|be32|be16|bes32|bes16|bef32|be64|p32ret|"
                  r"fe9_parg|fe9_p32w|htu_\w+)\b")
LOCRX = re.compile(r"<(scratch space|built-in|invalid sloc)>|([^<>:,]+\.(?:cpp|c|h|hpp|inc|cc)):(\d+):\d+|line:(\d+):\d+")
CASTS = ('ImplicitCastExpr', 'ParenExpr', 'CStyleCastExpr', 'CXXReinterpretCastExpr', 'CXXStaticCastExpr',
         'CXXFunctionalCastExpr')
NODE = re.compile(r"^([A-Za-z]\w*)(?: 0x([0-9a-f]+))?")


def split_params(s):
    out, d, cur = [], 0, ''
    for ch in s:
        if ch in '(<[':
            d += 1
        elif ch in ')>]':
            d -= 1
        if ch == ',' and d == 0:
            out.append(cur.strip())
            cur = ''
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def fn_type(t):
    """'R (A, B)' / 'R (*)(A, B)' -> (R, [A, B]) or None"""
    t = t.strip()
    m = re.match(r"^(.*?)\s*\((?:\*|&)\)\s*\((.*)\)\s*(?:const)?$", t, re.S)
    if not m:
        # find the parameter list: the last top-level (...) group
        d = 0
        end = len(t)
        while end > 0 and t[end - 1] in ' ':
            end -= 1
        if end == 0 or t[end - 1] != ')':
            k = t.rfind(')')
            if k < 0:
                return None
            end = k + 1
        j = end - 1
        d = 0
        while j >= 0:
            if t[j] == ')':
                d += 1
            elif t[j] == '(':
                d -= 1
                if d == 0:
                    break
            j -= 1
        if j <= 0:
            return None
        r, ps = t[:j].strip(), t[j + 1:end - 1]
    else:
        r, ps = m.group(1), m.group(2)
    ps = ps.strip()
    pl = [] if ps in ('', 'void') else split_params(ps)
    return r.strip(), pl


def quoted_types(s):
    """the 'type' or 'sugar':'desugared' groups of a dump line, desugared preferred"""
    out = []
    for m in re.finditer(r"'((?:[^'])*)'(?::'((?:[^'])*)')?", s):
        out.append(m.group(2) if m.group(2) is not None else m.group(1))
    return out


def scan(entry):
    args = shlex.split(entry['command'])
    a2, skip = [], False
    for x in args:
        if skip:
            skip = False
            continue
        if x == '-o':
            skip = True
            continue
        if x in ('-c', '-g') or x.startswith('-O'):
            continue
        a2.append(x)
    a2 += ['-fsyntax-only', '-Xclang', '-ast-dump', '-Xclang', '-fdump-record-layouts-complete',
           '-fno-color-diagnostics', '-w']
    src = entry['file']
    try:
        p = subprocess.Popen(a2, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True,
                             cwd=entry.get('directory'), errors='replace')
    except Exception as e:
        return {'tu': src, 'error': str(e)}
    layouts = {}     # record name -> (size, hfa)
    preg = {}        # record name -> pass_in_registers
    vmeth = set()    # virtual method decl addresses
    disp = {}        # dispatcher method addr -> info
    methname = {}    # method addr -> (class, name)
    calls, defs = [], []
    cur_file, cur_line = None, 0
    stack = []       # [depth, kind, addr, info dict]
    cls_stack = []   # (depth, class name)
    lay = None
    pend_rec = None
    anon, anon_alias = None, {}
    it = iter(p.stdout)
    for l in it:
        if lay is not None and (l.startswith('*** Dumping') or l.startswith('TranslationUnitDecl') or not l.strip()):
            if lay['name'] and lay['size'] is not None:
                fl = lay['fields']
                hfa = 0 < len(fl) <= 4 and (all(f in ('float', 'f32') for f in fl) or all(f in ('double', 'f64') for f in fl))
                layouts.setdefault(lay['name'], (lay['size'], hfa))
            lay = None
            if not l.strip():
                continue
        if l.startswith('*** Dumping AST Record Layout'):
            lay = {'name': None, 'fields': [], 'size': None}
            continue
        if lay is not None:
            s = l.rstrip('\n')
            m = re.match(r"^\s*(\d+) \| (.*)$", s)
            if m:
                body = m.group(2)
                if lay['name'] is None:
                    lay['name'] = re.sub(r"^(struct|class|union) ", "", body.strip())
                    lay['indent'] = len(body) - len(body.lstrip())
                else:
                    ind = len(body) - len(body.lstrip())
                    if ind == lay['indent'] + 2:
                        b = body.strip()
                        ft = re.sub(r"\s+\w+(\[\d+\])?$", lambda mm: mm.group(1) or '', b)
                        if re.search(r"\[\d+\]$", b):
                            n = int(re.search(r"\[(\d+)\]$", b).group(1))
                            ft = re.sub(r"\s+\w+\[\d+\]$", '', b)
                            lay['fields'] += [ft.strip()] * n
                        else:
                            lay['fields'].append(ft.strip())
                continue
            m = re.search(r"\[sizeof=(\d+)", s)
            if m:
                lay['size'] = int(m.group(1))
            continue
        # AST dump
        k = 0
        n = len(l)
        while k < n and l[k] in ' |`-':
            k += 1
        depth = k // 2
        s = l[k:].rstrip('\n')
        first = None
        for lm in LOCRX.finditer(s):
            if lm.group(1):
                continue
            if lm.group(2):
                cur_file, cur_line = lm.group(2), int(lm.group(3))
            else:
                cur_line = int(lm.group(4))
            if first is None:
                first = (cur_file, cur_line)
        nm = NODE.match(s)
        if not nm:
            continue
        kind, addr = nm.group(1), nm.group(2)
        while stack and stack[-1][0] >= depth:
            stack.pop()
        while cls_stack and cls_stack[-1][0] >= depth:
            cls_stack.pop()
        parent = stack[-1] if stack else None
        info = {}
        if parent is not None:
            parent[3]['nchild'] = parent[3].get('nchild', 0) + 1
            info['argi'] = parent[3]['nchild'] - 1
        loc = first or (cur_file, cur_line)
        if pend_rec is not None:
            if kind == 'DefinitionData':
                preg.setdefault(pend_rec, ' pass_in_registers' in ' ' + s)
            pend_rec = None
        if kind == 'CXXRecordDecl' and re.search(r" (?:struct|class|union) definition$", s.rstrip()):
            # anonymous record: its typedef (next line at this depth) names it; the layout dump
            # calls it "(unnamed at FILE:LINE:COL)"
            mm = re.search(r"<(?:[^<>]*?:)?(\d+):(\d+)[,>]", s)
            bm = re.search(r"<(?:[^<>,]*\.(?:cpp|c|h|hpp|inc|cc):(\d+):(\d+)|line:(\d+):(\d+)|col:(\d+))", s)
            if bm:
                ln = int(bm.group(1) or bm.group(3) or cur_line)
                co = int(bm.group(2) or bm.group(4) or bm.group(5))
                anon = (depth, ln, co)
                pend_rec = '__anon__'
        elif kind == 'TypedefDecl' and anon is not None and anon[0] == depth:
            mm = re.search(r" (\w+) '", s)
            if mm:
                anon_alias[mm.group(1)] = (anon[1], anon[2])
                if '__anon__' in preg:
                    preg[mm.group(1)] = preg.pop('__anon__')
            anon = None
        if kind == 'ClassTemplateSpecializationDecl':
            mm = re.search(r"\b(?:struct|class|union) (\w+) definition", s)
            if mm:
                cls_stack.append((depth, mm.group(1)))
        elif kind == 'CXXRecordDecl' and s.rstrip().endswith(' definition') and not re.search(r" (?:struct|class|union) definition$", s.rstrip()):
            mm = re.search(r"\b(?:struct|class|union) (\w+) definition$", s)
            if mm:
                pend_rec = mm.group(1)
                cls_stack.append((depth, mm.group(1)))
        elif kind in ('CXXMethodDecl', 'FunctionDecl', 'CXXConstructorDecl', 'CXXDestructorDecl'):
            mm = re.search(r" (?:used |referenced )*(~?\w+|operator\S+) '", s)
            name = mm.group(1) if mm else '?'
            qt = quoted_types(s)
            info.update({'fn': name, 'type': qt[0] if qt else '', 'loc': loc, 'body': False,
                         'inl': bool(re.search(r"' (?:\w+ )*(?:inline|static)\b", s)),
                         'used': ' used ' in s,
                         'cls': cls_stack[-1][1] if cls_stack and kind != 'FunctionDecl' else None})
            if kind == 'CXXMethodDecl':
                if ' virtual' in s:
                    vmeth.add(addr)
                methname[addr] = (info['cls'], name, info['type'], loc)
            if kind == 'FunctionDecl' and ' implicit ' not in s:
                info['extc'] = False
        elif kind == 'CompoundStmt' and parent is not None and parent[1] in ('CXXMethodDecl', 'FunctionDecl'):
            pi = parent[3]
            if not pi.get('body'):
                pi['body'] = True
                defs.append(pi)
        elif kind == 'AsmLabelAttr' and parent is not None and parent[1] == 'FunctionDecl':
            mm = re.search(r'"(?:_)?(\w+)"', s)
            if mm:
                parent[3]['asm'] = mm.group(1)
        elif kind in ('CallExpr', 'CXXMemberCallExpr', 'CXXOperatorCallExpr'):
            qt = quoted_types(s)
            info.update({'call': kind, 'loc': loc, 'rtype': qt[0] if qt else '', 'callee': None})
            # the enclosing function
            for st in reversed(stack):
                if st[1] in ('CXXMethodDecl', 'FunctionDecl'):
                    info['in'] = (st[3].get('cls'), st[3].get('fn'), st[2], st[3].get('inl'), st[3].get('used'))
                    break
            calls.append(info)
        elif kind == 'IntegerLiteral' and parent is not None:
            mm = re.search(r"' (\d+)$", s)
            if mm:
                info['ival'] = int(mm.group(1))
        # the callee of a call: its first child (through implicit casts / parens)
        if parent is not None and info.get('argi') == 0:
            # walk up the cast chain to the call
            chain = [parent]
            q = len(stack) - 1
            while q >= 0 and stack[q][1] in CASTS and stack[q][3].get('argi') == 0 and q > 0:
                q -= 1
                chain.append(stack[q])
            call = stack[q] if q >= 0 else None
            if call is not None and call[1] in ('CallExpr', 'CXXMemberCallExpr', 'CXXOperatorCallExpr') and \
                    call[3].get('callee') is None and kind not in CASTS:
                ci = call[3]
                qt = quoted_types(s)
                ci['ckind'] = kind
                ci['ctype'] = qt[0] if qt else ''
                if kind == 'DeclRefExpr':
                    mm = re.search(r" (Function|Var|ParmVar|CXXMethod) 0x([0-9a-f]+) '([^']*)'", s)
                    if mm:
                        ci['callee'] = (mm.group(1), mm.group(3), mm.group(2))
                    else:
                        ci['callee'] = ('?', s[-80:], None)
                elif kind == 'MemberExpr':
                    mm = re.search(r" (?:->|\.)(~?\w+|operator\S+) 0x([0-9a-f]+)", s)
                    ci['callee'] = ('Member', mm.group(1) if mm else '?', mm.group(2) if mm else None)
                else:
                    ci['callee'] = (kind, '', None)
                # the cast just above the callee: the function pointer type of the call
                for st in chain:
                    if st[1] in CASTS and st[1] != 'ParenExpr':
                        q2 = quoted_types(st[3].get('line', ''))
                        if q2:
                            ci['ptype'] = q2[0]
                        if st[1] != 'ImplicitCastExpr':
                            ci['casted'] = True
        info['line'] = s
        stack.append([depth, kind, addr, info])
        # dispatcher: fe9_vcall_vt / fe9_vcall called in a method body
    p.wait()
    for nm, (ln, co) in anon_alias.items():
        suf = ':%d:%d)' % (ln, co)
        for k, v in layouts.items():
            if k.startswith('(unnamed') and k.endswith(suf):
                layouts.setdefault(nm, v)
                break
    return {'tu': src, 'layouts': layouts, 'preg': preg, 'vmeth': sorted(vmeth), 'calls': calls,
            'defs': defs, 'methname': {k: v for k, v in methname.items()}}


def classify(t, layouts, preg):
    """by-value struct parameter type -> 'reg' / 'ind' / None (not a struct)"""
    t = t.strip()
    if not t or t.endswith(('*', '&', '&&')) or '(*)' in t or '(&)' in t or t == '...':
        return None
    if WRAP.match(t):
        return None
    b = re.sub(r"^(?:const\s+|volatile\s+)*(?:struct\s+|class\s+|union\s+)?", "", t).strip()
    b = re.sub(r"\s+const$", "", b)
    if b not in layouts:
        return None
    size, hfa = layouts[b]
    if not preg.get(b.split('<')[0].split('::')[-1], True):
        return 'ind'
    if size <= 16 or (hfa and size <= 32):
        return 'reg'
    return 'ind'


def summarize(r, gen_text):
    """-> list of findings (dicts)"""
    out = []
    lay, preg = r['layouts'], r['preg']
    vmeth = set(r['vmeth'])
    # dispatcher methods: methods whose body calls fe9_vcall_vt
    dmeth = {}
    for c in r['calls']:
        cal = c.get('callee')
        if cal and cal[0] == 'Function' and cal[1] in ('fe9_vcall_vt', 'fe9_vcall') and c.get('in'):
            dmeth[c['in'][2]] = c
    inline_fns = set(d['fn'] for d in r['defs'] if d.get('inl'))
    for c in r['calls']:
        cal = c.get('callee')
        if not cal:
            continue
        inn = c.get('in')
        if inn and len(inn) > 4 and inn[3] and not inn[4]:
            continue   # in an inline function this TU never uses (not emitted)
        kind = None
        ftype = None
        if cal[0] == 'Function':
            if cal[1] in ('fe9_vcall_vt', 'fe9_vcall'):
                inn = c.get('in') or (None, None, None)
                if inn[0] is not None and inn[2] in r['methname'] and \
                        r['methname'][inn[2]][3] and r['methname'][inn[2]][3][1] == (c['loc'] or (0, 0))[1]:
                    continue   # a dispatcher body (reported at the dispatcher's uses)
                if c['loc'] and str(c['loc'][0]).endswith('fe9/vcall.h'):
                    continue
                ft = fn_type(c.get('ctype', ''))
                if not ft:
                    continue
                kind, tgt, ftype = 'vhand', cal[1], (c['rtype'], ft[1][3:])
            elif cal[1] == 'fe9_ptmf_call':
                ft = fn_type(c.get('ctype', ''))
                if not ft:
                    continue
                kind, tgt, ftype = 'ptmf', cal[1], (c['rtype'], ft[1][2:])
            elif c.get('casted'):
                ft = fn_type(c.get('ptype', ''))
                if not ft:
                    continue
                kind, tgt, ftype = 'fncast', cal[1], (ft[0], ft[1])
            else:
                ft = fn_type(c.get('ctype', ''))
                if not ft or not re.match(r"fn_[0-9A-F]{8}(__h\d+)?$", cal[1]) or cal[1] in inline_fns:
                    continue
                kind, tgt, ftype = 'direct', cal[1], (ft[0], ft[1])
                c['nargs0'] = not ft[1]
        elif cal[0] == 'CXXMethod':
            mc = r['methname'].get(cal[2], (None, None))
            if mc[0] != 'fe9_anyfn':
                continue   # static members, lambdas (host_tu's abi shims): compiled together
            # m2c vtable slot `T (**)()` called with the call's argument types (endian.h)
            ft = fn_type(c.get('ctype', ''))
            if not ft:
                continue
            kind, tgt, ftype = 'anyfn', 'fe9_anyfn', (c['rtype'], ft[1])
        elif cal[0] == 'Member':
            if cal[2] in dmeth:
                kind = 'vconv'
                d = dmeth[cal[2]]
                ft = fn_type(d.get('ctype', ''))
                if ft:
                    ftype = (d['rtype'], ft[1][3:])
                cls, nm = r['methname'].get(cal[2], (None, cal[1]))[:2]
                tgt = '%s::%s' % (cls, nm)
            elif cal[2] in vmeth:
                kind = 'native-virtual'
                cls, nm, mt, _ml = r['methname'].get(cal[2], (None, cal[1], '', None))
                tgt = '%s::%s' % (cls, nm)
                ft = fn_type(mt)
                ftype = (ft[0], ft[1]) if ft else None
            else:
                continue
        else:
            # call through a function pointer value
            t = c.get('ptype') or c.get('ctype') or ''
            ft = fn_type(t)
            if not ft:
                continue
            kind = 'fnptr'
            ftype = (ft[0], ft[1])
            tgt = cal[1] if cal[0] in ('Var', 'ParmVar') else cal[0]
        if kind == 'fnptr' and c['loc'] and str(c['loc'][0]).endswith('fe9/vcall.h'):
            continue   # the dispatcher templates themselves (reported at their uses)
        if ftype is None:
            # native virtual: take the method's declared type from defs/decls is not kept: report raw
            out.append({'what': 'call', 'kind': kind, 'loc': c['loc'], 'target': tgt, 'type': c.get('ctype'),
                        'in': c.get('in', (None, None, None))[:2], 'params': [], 'ret': None})
            continue
        ret, ps = ftype
        pc = [classify(x, lay, preg) for x in ps]
        rc = classify(ret, lay, preg)
        if kind in ('vconv', 'vhand'):
            rc = None   # fe9_vcall_vt passes the result slot MWCC style already
        if any(pc) or rc or (kind == 'direct' and not ps and c.get('nargs0')):
            dl = r['methname'].get(cal[2], (None, None, None, None))[3] if kind != 'fnptr' else None
            out.append({'what': 'call', 'kind': kind, 'loc': c['loc'], 'target': tgt, 'decl': dl,
                        'in': c.get('in', (None, None, None))[:2], 'params': list(zip(ps, pc)),
                        'ret': (ret, rc)})
    disp_fns = set()
    for c in r['calls']:
        cal = c.get('callee')
        if cal and cal[0] == 'Function' and cal[1] in ('fe9_vcall_vt', 'fe9_vcall') and c.get('in'):
            disp_fns.add(c['in'][1])
    for d in r['defs']:
        ft = fn_type(d.get('type', ''))
        if not ft:
            continue
        nm = d.get('asm') or d['fn']
        if d.get('inl') or d['fn'] in disp_fns:
            continue   # inline shims and the dispatchers themselves
        if not re.match(r"^(fn_|text_|lbl_)?[0-9A-Fa-f]{8}$|^fn_[0-9A-F]{8}", nm) and not d.get('asm'):
            # C++ members of game classes still matter when they are vtable entries by name
            if d.get('cls') is None:
                continue
        pc = [classify(x, lay, preg) for x in ft[1]]
        rc = classify(ft[0], lay, preg)
        if re.match(r"fn_[0-9A-F]{8}$", nm):
            out.append({'what': 'fdef', 'loc': d['loc'], 'fn': nm, 'type': d.get('type'),
                        'params': list(zip(ft[1], pc)), 'ret': (ft[0], rc)})
            continue
        if any(c == 'reg' for c in pc) or rc:
            out.append({'what': 'def', 'loc': d['loc'], 'fn': nm, 'cls': d.get('cls'), 'type': d.get('type'),
                        'params': list(zip(ft[1], pc)), 'ret': (ft[0], rc)})
    return out


def ptrish(t):
    t = t.strip()
    return t.endswith(('*', '&')) or bool(WRAP.match(t))


_ASM = None
NOWR = re.compile(r"(stw|stb|sth|stfs|stfd|stwu|stmw|stwx|stbx|sthx|cmpw|cmplw|cmpwi|cmplwi|cmp|cmpl|dcbf|dcbst|icbi|tw|twi)\b")


def r3_at_calls(fn, callee):
    """what r3 holds at each `bl callee` in the MWCC asm of fn (CFG walk back from the call):
    'entry' (fn's own first argument), 'ret:X' (the result of a call), 'set:<insn>'"""
    global _ASM
    if _ASM is None:
        import glob
        _ASM, cur = {}, None
        asmdir = os.path.join(ROOT, 'build', 'GFEE01', 'asm')
        if not os.path.isdir(asmdir):
            asmdir = os.path.join(ROOT, '..', 'decomp', 'build', 'GFEE01', 'asm')
        for f in glob.glob(os.path.join(asmdir, '**', '*.s'), recursive=True):
            if '_data' in f or 'rodata' in f or 'bss' in f:
                continue
            for l in open(f, errors='replace'):
                m = re.match(r"\.fn (\w+)", l)
                if m:
                    cur = m.group(1)
                    _ASM.setdefault(cur, ([], {}))
                    continue
                if l.startswith('.endfn'):
                    cur = None
                elif cur:
                    m = re.match(r"(\.L_\w+|lbl_\w+):", l)
                    if m:
                        _ASM[cur][1][m.group(1)] = len(_ASM[cur][0])
                    elif '*/\t' in l:
                        _ASM[cur][0].append(l.split('*/\t', 1)[1].strip())
    if fn not in _ASM:
        return None
    ins, lab = _ASM[fn]
    preds = {}
    for i, x in enumerate(ins):
        m = re.match(r"(b\w*)\s+(?:cr\d,\s*)?(\.L_\w+|lbl_\w+)$", x)
        if m and m.group(1) not in ('bl', 'bla') and lab.get(m.group(2)) is not None:
            preds.setdefault(lab[m.group(2)], []).append(i)
        if i + 1 < len(ins) and not re.match(r"(b|blr|bctr)(\s|$)", x):
            preds.setdefault(i + 1, []).append(i)
    out = []
    for ci, x in enumerate(ins):
        if not re.match(r"bl %s$" % callee, x):
            continue
        seen, st, defs = set(), [ci], set()
        while st:
            p = st.pop()
            if p == 0 and p != ci:
                defs.add('entry')
                continue
            for q in preds.get(p, []):
                if q in seen:
                    continue
                seen.add(q)
                y = ins[q]
                m = re.match(r"bl\s+(\w+)", y)
                if m:
                    defs.add('ret:' + m.group(1))
                elif y.startswith(('bctrl', 'blrl')):
                    defs.add('ret:indirect')
                elif re.match(r"[\w.]+\s+r3,", y) and not NOWR.match(y):
                    defs.add('set:' + y)
                elif q == 0:
                    defs.add('entry')
                else:
                    st.append(q)
        out.append(sorted(defs))
    return out


def check(path):
    F = [json.loads(l) for l in open(path)]
    defs = {}
    for f in F:
        if f['what'] == 'fdef':
            defs.setdefault(f['fn'], []).append(f)
    nbad = nind = nok = nzarg = 0
    for f in F:
        if f['what'] != 'call':
            continue
        loc = '%s:%d' % (f['loc'][0], f['loc'][1]) if f['loc'] else '?'
        if f['kind'] in ('direct', 'fncast'):
            nm = re.sub(r"__h\d+$", "", f['target'])
            ds = defs.get(nm)
            if not ds:
                continue
            if f['kind'] == 'direct' and not f['params']:
                # no arguments: the callee reads whatever x0.. hold (on the console r3.. often still
                # hold the caller's arguments: fn_8019C1B0's callback, round 15)
                if any(d['params'] for d in ds):
                    nzarg += 1
                    print('ZARG\t%s\tin %s\t%s\tdef %s\tr3 %s' % (loc, f['in'][1], nm, ds[0]['type'],
                                                             r3_at_calls(f['in'][1], nm)))
                continue
            for d in ds:
                bad = []
                dps = d['params']
                rc, drc = f['ret'][1], d['ret'][1]
                # MWCC result slot: void (or pointer) definition with one more leading pointer
                sret_def = rc and not drc and len(dps) >= 1 and ptrish(dps[0][0]) and \
                    (d['ret'][0] == 'void' or ptrish(d['ret'][0]))
                if sret_def:
                    bad.append(('ret', f['ret'][0], 'slot ' + dps[0][0]))
                    dps = dps[1:]
                elif drc and not rc and f['ret'][0] != d['ret'][0]:
                    bad.append(('ret', f['ret'][0], d['ret'][0]))
                for i, (t, c) in enumerate(f['params']):
                    if i >= len(dps):
                        break
                    dt, dc = dps[i]
                    if (c == 'reg') != (dc == 'reg') or (c == 'ind' and dc is None and not ptrish(dt)):
                        bad.append((i, t, dt))
                if bad:
                    nbad += 1
                    print('BAD\t%s\t%s\tin %s\t%s\tdef %s:%d' % (f['kind'], loc, f['in'][1], nm, d['loc'][0], d['loc'][1]),
                          bad, sep='\t')
                else:
                    nok += 1
        else:
            regs = [p[0] for p in f['params'] if p[1] == 'reg']
            ind = [p[0] for p in f['params'] if p[1] == 'ind']
            rc = f['ret'][1] if f['ret'] else None
            nind += 1
            print('IND\t%s\t%s\tin %s\t%s\treg=%s ind=%s ret=%s' % (f['kind'], loc, f['in'][1], f['target'], regs, ind,
                                                                f['ret'][0] if rc else ''))
    for nm, ds in sorted(defs.items()):
        for d in ds:
            if any(p[1] == 'reg' for p in d['params']) or d['ret'][1]:
                print('DEF\t%s\t%s\t%s:%d' % (nm, d['type'], d['loc'][0], d['loc'][1]))
    print('direct/cast calls ok %d, BAD %d; indirect %d; zero-argument calls to functions with parameters %d' % (
        nok, nbad, nind, nzarg))


def main():
    if len(sys.argv) >= 2 and sys.argv[1] == '--check':
        return check(sys.argv[2] if len(sys.argv) > 2 else os.path.join(ROOT, 'build', 'abiscan.jsonl'))
    ap = argparse.ArgumentParser()
    ap.add_argument('-j', type=int, default=4)
    ap.add_argument('--only')
    ap.add_argument('--out', default=os.path.join(ROOT, 'build', 'abiscan.jsonl'))
    ap.add_argument('--raw', help='also dump the per-TU raw scan here (debug)')
    a = ap.parse_args()
    ents = [e for e in json.load(open(CC)) if e['file'].startswith(GEN)]
    if a.only:
        ents = [e for e in ents if re.search(a.only, e['file'])]
    seen = set()
    nout = 0
    with open(a.out, 'w') as fo, ThreadPoolExecutor(a.j) as ex:
        for r in ex.map(scan, ents):
            if 'error' in r:
                print('error', r['tu'], r['error'], file=sys.stderr)
                continue
            if a.raw:
                with open(a.raw, 'a') as fr:
                    fr.write(json.dumps({'tu': r['tu'], 'calls': r['calls'][:0], 'ndefs': len(r['defs'])}) + '\n')
            for f in summarize(r, None):
                key = (f['what'], tuple(f['loc']) if f['loc'] else None, f.get('target') or f.get('fn'))
                if key in seen:
                    continue
                seen.add(key)
                f['tu'] = os.path.relpath(r['tu'], GEN)
                fo.write(json.dumps(f) + '\n')
                nout += 1
    print('%d findings -> %s' % (nout, a.out))


if __name__ == '__main__':
    sys.exit(main())
