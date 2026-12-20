"""varargs.py: host_tu pass "varargs" (docs/port/MONKEY.md, monkey round 1).

On the console a variadic function takes its arguments in r3.. like any other, so game code
declares e.g. the text printer fn_8001019C(x, y, colour, fmt, ...) in many shapes:
`(s16, s16, s32, ...)`, `(s16, s16, s32, void *, s32, ...)`, `(s16, M2C_UNK, M2C_UNK, u32)`.
On Apple arm64 the named arguments go in registers and the variadic ones on the stack, so a
caller whose declaration has a different number of named parameters than the definition puts
arguments where the callee does not look: the format string or a %s / %d argument came from
a stale stack slot (monkey testing: vsnprintf fault in fn_8001019C <- fn_80135084, the base
conversation text).

For every declaration `T fn_X(params);` of a function whose definition is variadic with N named
parameters, the declaration gets exactly N named parameters and `...`: its own first N, filled
up from the definition when it has fewer. Rewrites are kept only when the TU compiles.
"""
import re

DECL_RX = re.compile(r'^(\s*(?:extern\s+(?:"C"\s+)?)?(?:static\s+)?)([A-Za-z_][\w\s\*]*?[\s\*])(fn_[0-9A-F]{8})\s*\(([^()]*)\)\s*;')
TYPE_RX = re.compile(r'^\s*(?:const\s+|volatile\s+|unsigned\s+|signed\s+|struct\s+)*[A-Za-z_]\w*(?:\s*\*+\s*|\s+)*(?:[A-Za-z_]\w*)?\s*$')


def split_params(ps):
    ps = ps.strip()
    if not ps or ps == 'void':
        return []
    return [p.strip() for p in ps.split(',')]


def apply(lines, src, lang, fixes, report, proto_of, compile_tu, raw=False):
    edits = []
    for i, l in enumerate(lines):
        m = DECL_RX.match(l)
        if not m:
            continue
        name = m.group(3)
        pr = proto_of(name)
        if not pr or not pr[1] or '...' not in pr[1]:
            continue
        dparams = split_params(pr[1])
        dnamed = [p for p in dparams if p != '...']
        params = split_params(m.group(4))
        if any(p != '...' and not TYPE_RX.match(p) for p in params):
            continue   # not a declaration (a call with expressions)
        named = [p for p in params if p != '...']
        variadic = '...' in params
        if variadic and len(named) == len(dnamed):
            continue
        new_named = named[:len(dnamed)] + dnamed[len(named):]
        new = '%s%s%s(%s);' % (m.group(1), m.group(2), name, ', '.join(new_named + ['...']))
        edits.append((i, l[:m.start()] + new + l[m.end():]))
    if not edits:
        return lines

    def build(es):
        t = list(lines)
        for i, nl in es:
            t[i] = nl
        return t

    ok, _d = compile_tu(build(edits), src, lang, raw)
    if ok:
        fixes['varargs'] += len(edits)
        return build(edits)
    good = []
    for e in edits:
        ok, _d = compile_tu(build(good + [e]), src, lang, raw)
        if ok:
            good.append(e)
        else:
            report.append(('varargs-reject', '', 0, e[1].strip()[:80]))
    if good:
        fixes['varargs'] += len(good)
        return build(good)
    return lines
