"""ptrsub.py: host_tu pass "ptrsub" (monkey round 4, tools/port/ptrstride.py).

`((void **)p)[1]` indexes game memory with the host's 8-byte pointer stride: on the console
element 1 is at +4 (list nodes {prev, next, value}: fn_801E4540 / fn_801EA514 / fn_80181DF0
splice their lists this way and wrote the `next` word into `value`, monkey testing:
fn_801E85A4+184 read a 32-bit slot with the next word as its upper half). Such a subscript of a
cast to `T **` (T a scalar / void) becomes `((pp32<T>)(T **)(void *)p)[i]`: 32-bit slots, pointers
converted on access (fe9/endian.h). Also `*(void *volatile *)&p->x` (an MWCC-matching
volatile read of a pointer member, fn_801E8920) -> `((void *)(p->x))`: the member may be a
32-bit slot (wstruct), which the cast read as 8 bytes (fn_801E85A4+184: 0x1802a6bfc). Each
rewrite is kept only when the TU compiles.
HTU_NO_PTRSUB=1 disables the pass.
"""
import os, re

CAST = re.compile(r'\(\(\s*((?:const\s+)?(?:void|u8|s8|u16|s16|u32|s32|char|f32))\s*\*\s*\*\s*\)')


def _close(s, i):
    """index of the ')' matching the '(' at s[i], or -1"""
    d = 0
    for k in range(i, len(s)):
        c = s[k]
        if c == '(':
            d += 1
        elif c == ')':
            d -= 1
            if d == 0:
                return k
    return -1


def rewrite_line(l):
    out, pos, n = [], 0, 0
    for m in CAST.finditer(l):
        if m.start() < pos:
            continue
        end = _close(l, m.start())
        if end < 0 or end + 1 >= len(l) or l[end + 1] != '[':
            continue
        out.append(l[pos:m.start()])
        t_ = m.group(1).replace('const ', ''); out.append('((pp32<%s>)(%s **)(void *)' % (t_, t_))
        pos = m.end()
        n += 1
    out.append(l[pos:])
    return ''.join(out), n


VOLRD = re.compile(r'\*\(\s*void\s*\*\s*volatile\s*\*\s*\)\s*&\s*([A-Za-z_][\w]*(?:\s*(?:->|\.)\s*[A-Za-z_]\w*)*)')


def apply(lines, src, lang, fixes, report, compile_tu, raw=False):
    if lang != 'c++' or os.environ.get('HTU_NO_PTRSUB'):
        return lines
    edits = []
    for i, l in enumerate(lines):
        if l.lstrip().startswith('#'):
            continue
        l0 = l
        if 'volatile' in l:
            l = VOLRD.sub(lambda m: '((void *)(%s))' % m.group(1), l)
        nl, n = rewrite_line(l) if '**' in l else (l, 0)
        while n:   # nested casts: rewrite until stable
            nl2, n = rewrite_line(nl)
            nl = nl2
        if nl != l0:
            edits.append((i, nl))
    if not edits:
        return lines

    def build(es):
        t = list(lines)
        for i, nl in es:
            t[i] = nl
        return t

    if not compile_tu(build(edits), src, lang, raw)[0]:
        good = []
        for e in edits:
            if compile_tu(build(good + [e]), src, lang, raw)[0]:
                good.append(e)
        edits = good
    if edits:
        fixes['ptrsub'] += len(edits)
        lines = build(edits)
    return lines
