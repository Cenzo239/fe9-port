#!/usr/bin/env python3
"""Constant copies vs. rematerialised constants (used by check_regs.py).

MWCC sometimes materialises a constant once and copies it (`li r28, 0; mr r25,
r28`) where another spelling of the same source loads it again (`li r25, 0`).
Both are the same program: the copy reads a register that provably holds the
constant. `normalize(words)` rewrites every `mr rX, rY` whose source rY is
written exactly once in the function, by `li rY, c`, and whose definition
dominates the copy, into `li rX, c`. Calls count as definitions of the volatile
registers (r0, r3-r12), so a constant is never carried across a call in a
volatile register. The result only feeds the register-blind comparison of
check_regs.py (class `remat`); it is never assembled.
"""
import struct

LI_MASK = 0xFC1F0000  # addi rD, 0, imm: opcode 14 with rA = 0
VOLATILE = {0} | set(range(3, 13))


def _gpr_writes(w):
    op = w >> 26
    d, a = (w >> 21) & 0x1F, (w >> 16) & 0x1F
    if op in (7, 8, 12, 13, 14, 15, 32, 34, 40, 42):
        return {d}
    if op in (33, 35, 41, 43):
        return {d, a}
    if op in (37, 39, 45, 49, 51, 53, 55):
        return {a}
    if op == 46:
        return set(range(d, 32))
    if op in (20, 21, 23, 24, 25, 26, 27, 28, 29):
        return {a}
    if op == 18 and w & 1:  # bl
        return set(VOLATILE)
    if op == 19 and ((w >> 1) & 0x3FF) == 528 and w & 1:  # bctrl
        return set(VOLATILE)
    if op == 31:
        xo = (w >> 1) & 0x3FF
        if xo in (151, 215, 407, 663, 727, 983, 150, 662, 918, 0, 32, 467, 144, 146,
                  86, 54, 278, 470, 1014, 982, 535, 599, 598, 854):
            return set()
        if xo in (183, 247, 439, 695, 759, 567, 631):
            return {a}
        if xo in (28, 60, 444, 124, 316, 412, 476, 284, 24, 536, 792, 824, 954, 922, 26):
            return {a}
        if xo in (55, 119, 311, 375):
            return {d, a}
        return {d}
    return set()


def _is_mr(w):
    return w >> 26 == 31 and ((w >> 1) & 0x3FF) == 444 and \
        ((w >> 21) & 0x1F) == ((w >> 11) & 0x1F) and not w & 1


def _blocks(words):
    """Basic block index of every word and the successor lists (local branches only)."""
    n = len(words)
    starts = {0}
    targets = {}
    for i, w in enumerate(words):
        op = w >> 26
        t = None
        if op == 18 and not w & 1:
            d = w & 0x03FFFFFC
            t = i + ((d - 0x04000000) if d & 0x02000000 else d) // 4
        elif op == 16 and not w & 1:
            d = w & 0xFFFC
            t = i + ((d - 0x10000) if d & 0x8000 else d) // 4
        if op in (16, 18, 19) and not (op == 18 and w & 1) and not (op == 19 and w & 1):
            if i + 1 < n:
                starts.add(i + 1)
            if t is not None and 0 <= t < n:
                starts.add(t)
                targets[i] = t
    order = sorted(starts)
    blk = [0] * n
    b = -1
    for i in range(n):
        if i in starts:
            b += 1
        blk[i] = b
    succ = [set() for _ in order]
    for bi, s in enumerate(order):
        e = order[bi + 1] - 1 if bi + 1 < len(order) else n - 1
        w = words[e]
        op = w >> 26
        uncond = (op == 18 and not w & 1) or (op == 16 and (w >> 21) & 0x14 == 0x14) or \
            (op == 19 and not w & 1 and (w >> 21) & 0x14 == 0x14)
        if e in targets:
            succ[bi].add(blk[targets[e]])
        if not uncond and bi + 1 < len(order):
            succ[bi].add(bi + 1)
    return blk, succ


def _unused_dominators(succ):
    n = len(succ)
    pred = [set() for _ in range(n)]
    for b, ss in enumerate(succ):
        for s in ss:
            pred[s].add(b)
    dom = [set(range(n)) for _ in range(n)]
    dom[0] = {0}
    changed = True
    while changed:
        changed = False
        for b in range(1, n):
            ps = [dom[p] for p in pred[b]]
            new = (set.intersection(*ps) if ps else set()) | {b}
            if new != dom[b]:
                dom[b] = new
                changed = True
    return dom


def normalize(data):
    """Return function bytes with provable constant copies turned into li."""
    n = len(data) // 4
    words = [struct.unpack(">I", data[i * 4:i * 4 + 4])[0] for i in range(n)]
    if not any(_is_mr(w) for w in words):
        return data
    writes = [_gpr_writes(w) for w in words]
    blk, succ = _blocks(words)
    nb = len(succ)
    starts = [blk.index(b) for b in range(nb)]
    ends = [(starts[b + 1] if b + 1 < nb else n) for b in range(nb)]
    pred = [set() for _ in range(nb)]
    for b, ss in enumerate(succ):
        for x in ss:
            pred[x].add(b)
    # Reaching definitions per register; -1 is the value at function entry.
    gen = []
    for b in range(nb):
        g = {}
        for i in range(starts[b], ends[b]):
            for r in writes[i]:
                g[r] = i
        gen.append(g)
    inn = [dict() for _ in range(nb)]
    out = [dict() for _ in range(nb)]
    inn[0] = {r: {-1} for r in range(32)}
    changed = True
    while changed:
        changed = False
        for b in range(nb):
            if b:
                m = {}
                for p in pred[b]:
                    for r, ds in out[p].items():
                        m.setdefault(r, set()).update(ds)
                inn[b] = m
            o = {r: set(ds) for r, ds in inn[b].items()}
            for r, i in gen[b].items():
                o[r] = {i}
            if o != out[b]:
                out[b] = o
                changed = True
    res = list(words)
    for j, w in enumerate(words):
        if not _is_mr(w):
            continue
        src, dst = (w >> 21) & 0x1F, (w >> 16) & 0x1F
        if src in (0, 1, 2, 13):
            continue
        b = blk[j]
        reach = None
        for i in range(j - 1, starts[b] - 1, -1):
            if src in writes[i]:
                reach = {i}
                break
        if reach is None:
            reach = inn[b].get(src, set())
        if len(reach) != 1:
            continue
        i = next(iter(reach))
        if i < 0:
            continue
        d = words[i]
        if d & LI_MASK == (14 << 26) and (d >> 21) & 0x1F == src:
            res[j] = (14 << 26) | (dst << 21) | (d & 0xFFFF)
    return b"".join(struct.pack(">I", x) for x in res)
