#!/usr/bin/env python3
"""ppcdiff.py: execution-level differential test of the game C against the original PPC code.

For a function F it runs, in a small PowerPC (Gekko integer / FPU subset) interpreter on the
same big-endian memory:
  A. the original code of F from main.dol, and
  B. the game's C for F (the file the port links, c_coverage draft / equiv / exact), compiled
     with Homebrew clang for ppc32 big-endian (tools/port/ppc/ppc_compat.h: the MWCC view,
     TARGET_PC 0; host_tu.py's syntax fixes only, no host layout passes),
and compares the result registers (r3, r4, f1) and every byte written outside the stack.
Calls from either version go to the original code of the callee (only F differs).

Memory: every address is readable / writable. main.dol's sections are loaded at their
addresses; any other page is filled on first touch with bytes derived from (seed, page), the same
for both runs, so random pointers in the inputs or in the random data stay consistent.
Inputs: per test seed, argument registers from the definition's parameter types (pointers into
a random heap, small integers, floats).

    tools/port/ppcdiff.py fn_80038A48 [fn_X ...] [-n 200] [--src FILE] [-v]
    tools/port/ppcdiff.py --list "^fn_80(03|09|0F|10|1A)" -n 40 --limit 300000   # a whole address range

Needs: orig/GFEE01/sys/main.dol, config/GFEE01/symbols.txt, build/port-host/hostgen/selection.tsv
and build/port-host/tu/defs.tsv (host_build.sh), /opt/homebrew/opt/llvm*/bin/clang with the
PowerPC target. Only the stdlib.
"""
import argparse
import glob
import hashlib
import math
import os
import random
import re
import struct
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
HERE = os.path.dirname(os.path.abspath(__file__))
SDA_BASE, SDA2_BASE = 0x8036EDA0, 0x80370B60
STACK_TOP = 0x8F000000
OBJ_BASE = 0x81740000
HEAP = (0x81000000, 0x81700000)
MASK = 0xFFFFFFFF


class Unimpl(Exception):
    pass


class Timeout(Exception):
    pass


def s32(v):
    v &= MASK
    return v - (1 << 32) if v & 0x80000000 else v


def f2s(x):
    """round a Python float to single precision"""
    try:
        return struct.unpack('>f', struct.pack('>f', x))[0]
    except OverflowError:
        return math.copysign(math.inf, x)


# ---------------------------------------------------------------------------------------------
class Memory:
    PAGE = 0x1000

    def __init__(self, seed, base_pages):
        self.seed = seed
        self.pages = {}
        self.base = base_pages      # page number -> bytes (DOL sections)
        self.written = {}           # address -> byte (writes outside the stack)
        self.track = True

    def page(self, a):
        n = a >> 12
        p = self.pages.get(n)
        if p is None:
            b = self.base.get(n)
            if b is None and (STACK_TOP - 0x100000) >> 12 <= n < STACK_TOP >> 12:
                b = bytes(self.PAGE)   # the stack starts zeroed (frame layouts differ between A and B)
            if b is None:
                h = hashlib.sha256(b'%d:%d' % (self.seed, n)).digest()
                b = (h * (self.PAGE // len(h)))
            p = self.pages[n] = bytearray(b)
        return p

    def rd(self, a, n):
        a &= MASK
        p = self.page(a)
        o = a & 0xFFF
        if o + n <= self.PAGE:
            return bytes(p[o:o + n])
        return bytes(self.rd(a + i, 1)[0] for i in range(n))

    def wr(self, a, data):
        a &= MASK
        for i, x in enumerate(data):
            b = (a + i) & MASK
            p = self.page(b)
            p[b & 0xFFF] = x
            if self.track and not (STACK_TOP - 0x100000 <= b < STACK_TOP):
                self.written[b] = x

    def u8(self, a): return self.rd(a, 1)[0]
    def u16(self, a): return struct.unpack('>H', self.rd(a, 2))[0]
    def u32(self, a): return struct.unpack('>I', self.rd(a, 4))[0]
    def w8(self, a, v): self.wr(a, bytes([v & 0xFF]))
    def w16(self, a, v): self.wr(a, struct.pack('>H', v & 0xFFFF))
    def w32(self, a, v): self.wr(a, struct.pack('>I', v & MASK))


def load_dol(path):
    d = open(path, 'rb').read()
    offs = struct.unpack('>18I', d[0:72])
    addrs = struct.unpack('>18I', d[72:144])
    sizes = struct.unpack('>18I', d[144:216])
    bss_addr, bss_size = struct.unpack('>II', d[216:224])
    img = {}
    def put(a, data):
        for i in range(0, len(data)):
            pass
    pages = {}
    def putb(a, data):
        i = 0
        while i < len(data):
            n = (a + i) >> 12
            o = (a + i) & 0xFFF
            k = min(len(data) - i, 0x1000 - o)
            p = pages.setdefault(n, bytearray(0x1000))
            p[o:o + k] = data[i:i + k]
            i += k
    # the DOL's bss range spans .sdata / .sbss / .sdata2 too: zero it first, then the sections
    putb(bss_addr, bytes(bss_size))
    for o, a, s in zip(offs, addrs, sizes):
        if s:
            putb(a, d[o:o + s])
    return {k: bytes(v) for k, v in pages.items()}


# ---------------------------------------------------------------------------------------------
class CPU:
    def __init__(self, mem, syms, stubs, limit=3_000_000):
        self.m = mem
        self.r = [0] * 32
        self.f = [0.0] * 32
        self.ps1 = [0.0] * 32
        self.cr = 0
        self.lr = 0
        self.ctr = 0
        self.ca = 0
        self.pc = 0
        self.syms = syms        # address -> name
        self.stubs = stubs      # address -> python callable(cpu) (returns: True = handled)
        self.limit = limit
        self.n = 0
        self.gqr = [0] * 8

    # CR helpers
    def setcr(self, fld, lt, gt, eq):
        v = (8 if lt else 0) | (4 if gt else 0) | (2 if eq else 0)
        sh = (7 - fld) * 4
        self.cr = (self.cr & ~(0xF << sh)) | (v << sh)

    def crbit(self, b):
        return (self.cr >> (31 - b)) & 1

    def setcrbit(self, b, v):
        if v:
            self.cr |= 1 << (31 - b)
        else:
            self.cr &= ~(1 << (31 - b))

    def rec(self, v):
        v = s32(v)
        self.setcr(0, v < 0, v > 0, v == 0)

    def call(self, addr, ret=0xDEAD0000):
        """run from addr until the return to `ret`"""
        self.lr = ret
        self.pc = addr
        while self.pc != ret:
            self.step()

    def step(self):
        self.n += 1
        if self.n > self.limit:
            raise Timeout()
        pc = self.pc
        st = self.stubs.get(pc)
        if st is not None:
            st(self)
            self.pc = self.lr
            return
        if not (0x80003100 <= pc < 0x80267A80 or OBJ_BASE <= pc < OBJ_BASE + 0xC0000) and pc not in self.stubs:
            # a call through a random function pointer (vtables / callbacks in the random data):
            # both versions get the same stand-in, an empty function returning 0
            self.r[3] = 0
            self.pc = self.lr
            return
        ins = self.m.u32(pc)
        self.pc = (pc + 4) & MASK
        op = ins >> 26
        rd = (ins >> 21) & 31
        ra = (ins >> 16) & 31
        rb = (ins >> 11) & 31
        r = self.r
        simm = ins & 0xFFFF
        if simm & 0x8000:
            simm -= 0x10000
        uimm = ins & 0xFFFF
        m = self.m
        if op == 14:   # addi
            r[rd] = (simm + (r[ra] if ra else 0)) & MASK
        elif op == 15:  # addis
            r[rd] = ((simm << 16) + (r[ra] if ra else 0)) & MASK
        elif op == 32: r[rd] = m.u32(self.ea(ra, simm))
        elif op == 33: a = (r[ra] + simm) & MASK; r[rd] = m.u32(a); r[ra] = a
        elif op == 34: r[rd] = m.u8(self.ea(ra, simm))
        elif op == 35: a = (r[ra] + simm) & MASK; r[rd] = m.u8(a); r[ra] = a
        elif op == 40: r[rd] = m.u16(self.ea(ra, simm))
        elif op == 41: a = (r[ra] + simm) & MASK; r[rd] = m.u16(a); r[ra] = a
        elif op == 42:
            v = m.u16(self.ea(ra, simm)); r[rd] = (v - 0x10000 if v & 0x8000 else v) & MASK
        elif op == 43:
            a = (r[ra] + simm) & MASK; v = m.u16(a); r[rd] = (v - 0x10000 if v & 0x8000 else v) & MASK; r[ra] = a
        elif op == 36: m.w32(self.ea(ra, simm), r[rd])
        elif op == 37: a = (r[ra] + simm) & MASK; m.w32(a, r[rd]); r[ra] = a
        elif op == 38: m.w8(self.ea(ra, simm), r[rd])
        elif op == 39: a = (r[ra] + simm) & MASK; m.w8(a, r[rd]); r[ra] = a
        elif op == 44: m.w16(self.ea(ra, simm), r[rd])
        elif op == 45: a = (r[ra] + simm) & MASK; m.w16(a, r[rd]); r[ra] = a
        elif op == 46:  # lmw
            a = self.ea(ra, simm)
            for i in range(rd, 32):
                r[i] = m.u32(a); a += 4
        elif op == 47:  # stmw
            a = self.ea(ra, simm)
            for i in range(rd, 32):
                m.w32(a, r[i]); a += 4
        elif op == 48: self.f[rd] = struct.unpack('>f', m.rd(self.ea(ra, simm), 4))[0]; self.ps1[rd] = self.f[rd]
        elif op == 49:
            a = (r[ra] + simm) & MASK; self.f[rd] = struct.unpack('>f', m.rd(a, 4))[0]; self.ps1[rd] = self.f[rd]; r[ra] = a
        elif op == 50: self.f[rd] = struct.unpack('>d', m.rd(self.ea(ra, simm), 8))[0]
        elif op == 51: a = (r[ra] + simm) & MASK; self.f[rd] = struct.unpack('>d', m.rd(a, 8))[0]; r[ra] = a
        elif op == 52: m.wr(self.ea(ra, simm), struct.pack('>f', f2s(self.f[rd])))
        elif op == 53: a = (r[ra] + simm) & MASK; m.wr(a, struct.pack('>f', f2s(self.f[rd]))); r[ra] = a
        elif op == 54: m.wr(self.ea(ra, simm), struct.pack('>d', self.f[rd]))
        elif op == 55: a = (r[ra] + simm) & MASK; m.wr(a, struct.pack('>d', self.f[rd])); r[ra] = a
        elif op == 7: r[rd] = (s32(r[ra]) * simm) & MASK
        elif op == 8:   # subfic
            v = simm - s32(r[ra]); r[rd] = v & MASK
            self.ca = 1 if (simm & MASK) >= r[ra] else 0
        elif op == 10:
            fld = rd >> 2; a = r[ra]
            self.setcr(fld, a < uimm, a > uimm, a == uimm)
        elif op == 11:
            fld = rd >> 2; a = s32(r[ra])
            self.setcr(fld, a < simm, a > simm, a == simm)
        elif op in (12, 13):  # addic(.)
            v = r[ra] + (simm & MASK)
            self.ca = 1 if v > MASK else 0
            r[rd] = v & MASK
            if op == 13: self.rec(r[rd])
        elif op == 24: r[ra] = r[rd] | uimm
        elif op == 25: r[ra] = r[rd] | (uimm << 16)
        elif op == 26: r[ra] = r[rd] ^ uimm
        elif op == 27: r[ra] = r[rd] ^ (uimm << 16)
        elif op == 28: r[ra] = r[rd] & uimm; self.rec(r[ra])
        elif op == 29: r[ra] = r[rd] & (uimm << 16); self.rec(r[ra])
        elif op in (20, 21, 23):
            sh = rb if op != 23 else (r[rb] & 31)
            mb = (ins >> 6) & 31
            me = (ins >> 1) & 31
            v = r[rd]
            rot = ((v << sh) | (v >> (32 - sh))) & MASK if sh else v
            mask = self.mask(mb, me)
            if op == 20:
                r[ra] = (rot & mask) | (r[ra] & ~mask & MASK)
            else:
                r[ra] = rot & mask
            if ins & 1: self.rec(r[ra])
        elif op == 18:  # b
            li = ins & 0x03FFFFFC
            if li & 0x02000000: li -= 0x04000000
            tgt = (li if ins & 2 else pc + li) & MASK
            if ins & 1:
                self.lr = (pc + 4) & MASK
                self.clear_below_sp()
            self.pc = tgt
        elif op == 16:  # bc
            bd = ins & 0xFFFC
            if bd & 0x8000: bd -= 0x10000
            if self.bcond(rd, ra):
                self.pc = (bd if ins & 2 else pc + bd) & MASK
            if ins & 1: self.lr = (pc + 4) & MASK
        elif op == 19:
            self.op19(ins, rd, ra, rb, pc)
        elif op == 31:
            self.op31(ins, rd, ra, rb)
        elif op == 59:
            self.op59(ins, rd, ra, rb)
        elif op == 63:
            self.op63(ins, rd, ra, rb)
        elif op in (56, 57, 60, 61, 4):
            self.paired(ins, op, rd, ra, rb)
        else:
            raise Unimpl('op %d at %#x' % (op, pc))

    def clear_below_sp(self, n=0x2000):
        # callee frames start zeroed: A and B call from different stack depths, so leftovers of
        # earlier calls would otherwise differ in callees' uninitialized locals
        lo = (self.r[1] - n) & MASK
        a = lo
        while a < self.r[1]:
            pg = self.m.page(a)
            o = a & 0xFFF
            k = min(0x1000 - o, self.r[1] - a)
            pg[o:o + k] = bytes(k)
            a += k

    def ea(self, ra, d):
        return ((self.r[ra] if ra else 0) + d) & MASK

    @staticmethod
    def mask(mb, me):
        if mb <= me:
            return ((MASK >> mb) & (MASK << (31 - me))) & MASK
        return ((MASK >> mb) | (MASK << (31 - me))) & MASK

    def bcond(self, bo, bi):
        if not bo & 4:
            self.ctr = (self.ctr - 1) & MASK
            ctr_ok = (self.ctr != 0) != bool(bo & 2)
        else:
            ctr_ok = True
        cond_ok = True if bo & 16 else (self.crbit(bi) == ((bo >> 3) & 1))
        return ctr_ok and cond_ok

    def op19(self, ins, bt, ba, bb, pc):
        xo = (ins >> 1) & 0x3FF
        if xo == 16:   # bclr
            tgt = self.lr
            if self.bcond(bt, ba):
                if ins & 1: self.lr = (pc + 4) & MASK
                self.pc = tgt & ~3
            elif ins & 1:
                self.lr = (pc + 4) & MASK
        elif xo == 528:  # bcctr
            if self.bcond(bt | 4, ba):
                if ins & 1: self.lr = (pc + 4) & MASK
                self.pc = self.ctr & ~3
        elif xo == 0:   # mcrf
            v = (self.cr >> ((7 - (ba >> 2)) * 4)) & 0xF
            sh = (7 - (bt >> 2)) * 4
            self.cr = (self.cr & ~(0xF << sh)) | (v << sh)
        elif xo in (33, 129, 193, 225, 257, 289, 417, 449):
            a, b = self.crbit(ba), self.crbit(bb)
            v = {33: not (a or b), 129: a and not b, 193: a ^ b, 225: not (a and b), 257: a and b,
                 289: not (a ^ b), 417: a or not b, 449: a or b}[xo]
            self.setcrbit(bt, int(bool(v)))
        elif xo == 150:  # isync
            pass
        else:
            raise Unimpl('op19 xo %d' % xo)

    def op31(self, ins, rd, ra, rb):
        r = self.r
        m = self.m
        xo = (ins >> 1) & 0x3FF
        xo9 = (ins >> 1) & 0x1FF
        rc = ins & 1
        def res(v):
            r[rd] = v & MASK
            if rc: self.rec(r[rd])
        def resa(v):
            r[ra] = v & MASK
            if rc: self.rec(r[ra])
        if xo == 0:
            fld = rd >> 2; a, b = s32(r[ra]), s32(r[rb]); self.setcr(fld, a < b, a > b, a == b)
        elif xo == 32:
            fld = rd >> 2; a, b = r[ra], r[rb]; self.setcr(fld, a < b, a > b, a == b)
        elif xo9 == 266: res(r[ra] + r[rb])
        elif xo9 == 40: res(r[rb] - r[ra])
        elif xo9 == 10:  # addc
            v = r[ra] + r[rb]; self.ca = 1 if v > MASK else 0; res(v)
        elif xo9 == 8:   # subfc
            v = r[rb] - r[ra]; self.ca = 1 if r[rb] >= r[ra] else 0; res(v)
        elif xo9 == 138:  # adde
            v = r[ra] + r[rb] + self.ca; self.ca = 1 if v > MASK else 0; res(v)
        elif xo9 == 136:  # subfe
            v = (~r[ra] & MASK) + r[rb] + self.ca; self.ca = 1 if v > MASK else 0; res(v)
        elif xo9 == 202:  # addze
            v = r[ra] + self.ca; self.ca = 1 if v > MASK else 0; res(v)
        elif xo9 == 200:  # subfze
            v = (~r[ra] & MASK) + self.ca; self.ca = 1 if v > MASK else 0; res(v)
        elif xo9 == 234:  # addme
            v = r[ra] + self.ca + MASK; self.ca = 1 if v > MASK else 0; res(v)
        elif xo9 == 232:  # subfme
            v = (~r[ra] & MASK) + self.ca + MASK; self.ca = 1 if v > MASK else 0; res(v)
        elif xo9 == 104: res(-s32(r[ra]))
        elif xo9 == 235: res(s32(r[ra]) * s32(r[rb]))
        elif xo9 == 75: res((s32(r[ra]) * s32(r[rb])) >> 32)
        elif xo9 == 11: res((r[ra] * r[rb]) >> 32)
        elif xo9 == 491:  # divw
            a, b = s32(r[ra]), s32(r[rb])
            res(0 if b == 0 or (a == -0x80000000 and b == -1) else int(a / b))
        elif xo9 == 459:
            res(0 if r[rb] == 0 else r[ra] // r[rb])
        elif xo == 28: resa(r[rd] & r[rb])
        elif xo == 60: resa(r[rd] & ~r[rb])
        elif xo == 444: resa(r[rd] | r[rb])
        elif xo == 412: resa(r[rd] | (~r[rb] & MASK))
        elif xo == 316: resa(r[rd] ^ r[rb])
        elif xo == 124: resa(~(r[rd] | r[rb]))
        elif xo == 476: resa(~(r[rd] & r[rb]))
        elif xo == 284: resa(~(r[rd] ^ r[rb]))
        elif xo == 24:
            n = r[rb] & 0x3F; resa(0 if n > 31 else r[rd] << n)
        elif xo == 536:
            n = r[rb] & 0x3F; resa(0 if n > 31 else r[rd] >> n)
        elif xo == 792:  # sraw
            n = r[rb] & 0x3F; v = s32(r[rd])
            out = v >> min(n, 31)
            self.ca = 1 if v < 0 and n and (v & ((1 << min(n, 32)) - 1)) else 0
            resa(out)
        elif xo == 824:  # srawi
            n = rb; v = s32(r[rd])
            self.ca = 1 if v < 0 and n and (v & ((1 << n) - 1)) else 0
            resa(v >> n)
        elif xo == 26:
            v = r[rd]; resa(32 - v.bit_length())
        elif xo == 954:
            v = r[rd] & 0xFF; resa(v - 0x100 if v & 0x80 else v)
        elif xo == 922:
            v = r[rd] & 0xFFFF; resa(v - 0x10000 if v & 0x8000 else v)
        elif xo in (23, 55, 87, 119, 279, 311, 343, 375, 151, 183, 215, 247, 407, 439, 535, 567, 599, 631, 663, 695, 727, 759, 534, 662, 790, 918):
            a = ((r[ra] if ra else 0) + r[rb]) & MASK
            upd = xo in (55, 119, 311, 375, 183, 247, 439, 567, 631, 695, 759)
            if xo in (23, 55): r[rd] = m.u32(a)
            elif xo in (87, 119): r[rd] = m.u8(a)
            elif xo in (279, 311): r[rd] = m.u16(a)
            elif xo in (343, 375):
                v = m.u16(a); r[rd] = (v - 0x10000 if v & 0x8000 else v) & MASK
            elif xo in (151, 183): m.w32(a, r[rd])
            elif xo in (215, 247): m.w8(a, r[rd])
            elif xo in (407, 439): m.w16(a, r[rd])
            elif xo in (535, 567): self.f[rd] = struct.unpack('>f', m.rd(a, 4))[0]; self.ps1[rd] = self.f[rd]
            elif xo in (599, 631): self.f[rd] = struct.unpack('>d', m.rd(a, 8))[0]
            elif xo in (663, 695): m.wr(a, struct.pack('>f', f2s(self.f[rd])))
            elif xo in (727, 759): m.wr(a, struct.pack('>d', self.f[rd]))
            elif xo == 534: r[rd] = struct.unpack('<I', m.rd(a, 4))[0]
            elif xo == 790: r[rd] = struct.unpack('<H', m.rd(a, 2))[0]
            elif xo == 662: m.wr(a, struct.pack('<I', r[rd]))
            elif xo == 918: m.wr(a, struct.pack('<H', r[rd] & 0xFFFF))
            if upd: r[ra] = a
        elif xo == 339:  # mfspr
            spr = ((rb << 5) | ra)
            if spr == 8: r[rd] = self.lr
            elif spr == 9: r[rd] = self.ctr
            elif spr == 1: r[rd] = self.ca << 29
            elif 912 <= spr <= 919: r[rd] = self.gqr[spr - 912]
            else: r[rd] = 0
        elif xo == 467:  # mtspr
            spr = ((rb << 5) | ra)
            if spr == 8: self.lr = r[rd]
            elif spr == 9: self.ctr = r[rd]
            elif spr == 1: self.ca = (r[rd] >> 29) & 1
            elif 912 <= spr <= 919: self.gqr[spr - 912] = r[rd]
        elif xo == 19: r[rd] = self.cr
        elif xo == 144:  # mtcrf
            fxm = (ins >> 12) & 0xFF
            for i in range(8):
                if fxm & (0x80 >> i):
                    sh = (7 - i) * 4
                    self.cr = (self.cr & ~(0xF << sh)) | (r[rd] & (0xF << sh))
        elif xo in (83, 146, 371, 595, 659, 210, 242):  # mfmsr mtmsr mftb mfsr ...
            if xo in (83, 371, 595, 659): r[rd] = 0
        elif xo in (86, 54, 278, 470, 982, 1014, 598, 854, 246):  # cache ops, sync, eieio
            if xo == 1014:   # dcbz
                a = ((r[ra] if ra else 0) + r[rb]) & ~31 & MASK
                m.wr(a, bytes(32))
        elif xo in (20, 150):  # lwarx / stwcx.
            a = ((r[ra] if ra else 0) + r[rb]) & MASK
            if xo == 20: r[rd] = m.u32(a)
            else: m.w32(a, r[rd]); self.setcr(0, 0, 0, 1)
        elif xo == 512:  # mcrxr (SO and OV are not modelled)
            self.setcr(rd >> 2, 0, 0, self.ca); self.ca = 0
        elif xo == 983:  # stfiwx: the integer fctiwz left in the low word
            m.w32(((r[ra] if ra else 0) + r[rb]) & MASK, struct.unpack('>II', struct.pack('>d', self.f[rd]))[1])
        elif xo == 4:   # tw
            pass
        else:
            raise Unimpl('op31 xo %d' % xo)

    def fres(self, rd, v, single, rc):
        self.f[rd] = f2s(v) if single else v
        self.ps1[rd] = self.f[rd]

    def op59(self, ins, fd, fa, fb):
        fc = (ins >> 6) & 31
        xo = (ins >> 1) & 31
        f = self.f
        if xo == 21: v = f[fa] + f[fb]
        elif xo == 20: v = f[fa] - f[fb]
        elif xo == 25: v = f[fa] * f[fc]
        elif xo == 18: v = f[fa] / f[fb] if f[fb] != 0 else (math.copysign(math.inf, f[fa]) if f[fa] else math.nan)
        elif xo == 29: v = f[fa] * f[fc] + f[fb]
        elif xo == 28: v = f[fa] * f[fc] - f[fb]
        elif xo == 31: v = -(f[fa] * f[fc] + f[fb])
        elif xo == 30: v = -(f[fa] * f[fc] - f[fb])
        elif xo == 24: v = 1.0 / f[fb] if f[fb] else math.inf
        else: raise Unimpl('op59 xo %d' % xo)
        self.fres(fd, v, True, ins & 1)

    def op63(self, ins, fd, fa, fb):
        f = self.f
        xo = (ins >> 1) & 0x3FF
        xo5 = (ins >> 1) & 31
        fc = (ins >> 6) & 31
        if xo in (0, 32):  # fcmpu / fcmpo
            a, b = f[fa], f[fb]
            fld = fd >> 2
            if math.isnan(a) or math.isnan(b):
                v = 1
                sh = (7 - fld) * 4
                self.cr = (self.cr & ~(0xF << sh)) | (v << sh)
            else:
                self.setcr(fld, a < b, a > b, a == b)
            return
        if xo == 12: f[fd] = f2s(f[fb]); return
        if xo == 15 or xo == 14:   # fctiwz / fctiw
            x = f[fb]
            if math.isnan(x): iv = -0x80000000
            elif xo == 15: iv = int(x) if abs(x) < 2**31 else (0x7FFFFFFF if x > 0 else -0x80000000)
            else:
                iv = round(x) if abs(x) < 2**31 else (0x7FFFFFFF if x > 0 else -0x80000000)
            iv = max(-0x80000000, min(0x7FFFFFFF, iv))
            f[fd] = struct.unpack('>d', struct.pack('>II', 0xFFF80000, iv & MASK))[0]
            return
        if xo == 72: f[fd] = f[fb]; self.ps1[fd] = self.ps1[fb]; return
        if xo == 40: f[fd] = -f[fb]; return
        if xo == 264: f[fd] = abs(f[fb]); return
        if xo == 136: f[fd] = -abs(f[fb]); return
        if xo in (38, 70, 134, 711, 64): return   # fpscr
        if xo == 583: f[fd] = 0.0; return
        if xo5 == 21: v = f[fa] + f[fb]
        elif xo5 == 20: v = f[fa] - f[fb]
        elif xo5 == 25: v = f[fa] * f[fc]
        elif xo5 == 18: v = f[fa] / f[fb] if f[fb] != 0 else (math.copysign(math.inf, f[fa]) if f[fa] else math.nan)
        elif xo5 == 29: v = f[fa] * f[fc] + f[fb]
        elif xo5 == 28: v = f[fa] * f[fc] - f[fb]
        elif xo5 == 31: v = -(f[fa] * f[fc] + f[fb])
        elif xo5 == 30: v = -(f[fa] * f[fc] - f[fb])
        elif xo5 == 23: v = f[fc] if f[fa] >= 0 else f[fb]
        elif xo5 == 26: v = 1.0 / math.sqrt(f[fb]) if f[fb] > 0 else math.inf
        else: raise Unimpl('op63 xo %d' % xo)
        f[fd] = v

    def paired(self, ins, op, fd, ra, rb):
        """psq_l / psq_st (W=1 single value through the GQR) and the few ps ops on scalars"""
        if op in (56, 57, 60, 61):
            d = ins & 0xFFF
            if d & 0x800: d -= 0x1000
            w = (ins >> 15) & 1
            i = (ins >> 12) & 7
            a = ((self.r[ra] if ra or op in (57, 61) else 0) + d) & MASK
            g = self.gqr[i]
            if op in (56, 57):
                typ, scale = (g >> 16) & 7, (g >> 24) & 0x3F
                vals = []
                for k in range(1 if w else 2):
                    vals.append(self.qload(a, typ, scale, k))
                self.f[fd] = vals[0]
                self.ps1[fd] = 1.0 if w else vals[1]
            else:
                typ, scale = g & 7, (g >> 8) & 0x3F
                self.qstore(a, typ, scale, self.f[fd], 0)
                if not w: self.qstore(a, typ, scale, self.ps1[fd], 1)
            if op in (57, 61): self.r[ra] = a
            return
        f0, f1 = self.f, self.ps1
        fc = (ins >> 6) & 31
        xo5 = (ins >> 1) & 31
        xo10 = (ins >> 1) & 0x3FF
        a0, a1, b0, b1, c0, c1 = f0[ra], f1[ra], f0[rb], f1[rb], f0[fc], f1[fc]
        def setp(x, y):
            f0[fd], f1[fd] = f2s(x), f2s(y)
        def dv(x, y):
            return x / y if y else (math.copysign(math.inf, x) if x else math.nan)
        if xo10 in (0, 32, 64, 96):   # ps_cmpu0 / cmpo0 / cmpu1 / cmpo1
            x, y = (a0, b0) if xo10 in (0, 32) else (a1, b1)
            fld = fd >> 2
            if math.isnan(x) or math.isnan(y):
                sh = (7 - fld) * 4; self.cr = (self.cr & ~(0xF << sh)) | (1 << sh)
            else:
                self.setcr(fld, x < y, x > y, x == y)
            return
        if xo10 == 40: setp(-b0, -b1); return
        if xo10 == 72: f0[fd], f1[fd] = b0, b1; return
        if xo10 == 136: setp(-abs(b0), -abs(b1)); return
        if xo10 == 264: setp(abs(b0), abs(b1)); return
        if xo10 == 528: setp(a0, b0); return
        if xo10 == 560: setp(a0, b1); return
        if xo10 == 592: setp(a1, b0); return
        if xo10 == 624: setp(a1, b1); return
        if xo10 == 1014: return   # dcbz_l
        if xo5 == 21: setp(a0 + b0, a1 + b1)
        elif xo5 == 20: setp(a0 - b0, a1 - b1)
        elif xo5 == 25: setp(a0 * c0, a1 * c1)
        elif xo5 == 18: setp(dv(a0, b0), dv(a1, b1))
        elif xo5 == 29: setp(a0 * c0 + b0, a1 * c1 + b1)
        elif xo5 == 28: setp(a0 * c0 - b0, a1 * c1 - b1)
        elif xo5 == 31: setp(-(a0 * c0 + b0), -(a1 * c1 + b1))
        elif xo5 == 30: setp(-(a0 * c0 - b0), -(a1 * c1 - b1))
        elif xo5 == 10: setp(a0 + b1, c1)          # ps_sum0
        elif xo5 == 11: setp(c0, a0 + b1)          # ps_sum1
        elif xo5 == 12: setp(a0 * c0, a1 * c0)     # ps_muls0
        elif xo5 == 13: setp(a0 * c1, a1 * c1)     # ps_muls1
        elif xo5 == 14: setp(a0 * c0 + b0, a1 * c0 + b1)
        elif xo5 == 15: setp(a0 * c1 + b0, a1 * c1 + b1)
        elif xo5 == 23: setp(c0 if a0 >= 0 else b0, c1 if a1 >= 0 else b1)
        elif xo5 == 24: setp(dv(1.0, b0), dv(1.0, b1))
        elif xo5 == 26: setp(1 / math.sqrt(b0) if b0 > 0 else math.inf, 1 / math.sqrt(b1) if b1 > 0 else math.inf)
        elif xo5 in (6, 7):   # psq_lx / psq_stx
            w = (ins >> 10) & 1
            i = (ins >> 7) & 7
            a = ((self.r[ra] if ra else 0) + self.r[rb]) & MASK
            g = self.gqr[i]
            if xo5 == 6:
                typ, scale = (g >> 16) & 7, (g >> 24) & 0x3F
                f0[fd] = self.qload(a, typ, scale, 0)
                f1[fd] = 1.0 if w else self.qload(a, typ, scale, 1)
            else:
                typ, scale = g & 7, (g >> 8) & 0x3F
                self.qstore(a, typ, scale, f0[fd], 0)
                if not w: self.qstore(a, typ, scale, f1[fd], 1)
        else:
            raise Unimpl('paired-single op4 %#x' % ins)

    @staticmethod
    def qsize(typ):
        return 4 if typ == 0 else 1 if typ in (4, 6) else 2

    def qload(self, a, typ, scale, k):
        s = scale - 64 if scale & 0x20 else scale
        n = self.qsize(typ)
        b = self.m.rd(a + k * n, n)
        if typ == 0: return struct.unpack('>f', b)[0]
        v = {4: '>B', 5: '>H', 6: '>b', 7: '>h'}[typ]
        return struct.unpack(v, b)[0] * (2.0 ** -s)

    def qstore(self, a, typ, scale, x, k):
        s = scale - 64 if scale & 0x20 else scale
        n = self.qsize(typ)
        if typ == 0:
            self.m.wr(a + k * n, struct.pack('>f', f2s(x))); return
        lo, hi, fmt = {4: (0, 255, '>B'), 5: (0, 65535, '>H'), 6: (-128, 127, '>b'), 7: (-32768, 32767, '>h')}[typ]
        v = x * (2.0 ** s)
        v = 0 if math.isnan(v) else int(max(lo, min(hi, v)))
        self.m.wr(a + k * n, struct.pack(fmt, v))


# ---------------------------------------------------------------------------------------------
def load_symbols():
    addr, name = {}, {}
    sec = {}
    for l in open(os.path.join(ROOT, 'config/GFEE01/symbols.txt')):
        mm = re.match(r'(\S+) = \.(\w+):0x([0-9A-Fa-f]+);', l)
        if mm:
            a = int(mm.group(3), 16)
            addr.setdefault(mm.group(1), a)
            name.setdefault(a, mm.group(1))
            sec[mm.group(1)] = mm.group(2)
    return addr, name, sec


def load_selection():
    sel = {}
    p = os.path.join(ROOT, 'build/port-host/hostgen/selection.tsv')
    for l in open(p):
        f = l.rstrip('\n').split('\t')
        if len(f) >= 4:
            sel[f[0]] = (f[1], f[3])
    return sel


def load_defs():
    d = {}
    for l in open(os.path.join(ROOT, 'build/port-host/tu/defs.tsv')):
        f = l.rstrip('\n').split('\t')
        if len(f) == 3 and f[1] != '?':
            ps = [] if f[2].strip() in ('void', '') else [x.strip() for x in f[2].split(',')]
            d[f[0]] = (f[1], ps)
    return d


# ---- ELF32 big-endian loader for the clang object ----------------------------------------
def load_elf(path, mem_pages, base, symaddr, helpers, keep=()):
    d = open(path, 'rb').read()
    shoff, = struct.unpack('>I', d[0x20:0x24])
    shentsize, shnum, shstrndx = struct.unpack('>HHH', d[0x2E:0x34])
    secs = []
    for i in range(shnum):
        s = struct.unpack('>IIIIIIIIII', d[shoff + i * shentsize: shoff + i * shentsize + 40])
        secs.append(s)
    def name(off, tab):
        e = d.index(b'\0', tab + off)
        return d[tab + off:e].decode()
    shstr = secs[shstrndx][4]
    names = [name(s[0], shstr) for s in secs]
    # place SHF_ALLOC sections
    place = {}
    cur = base
    for i, s in enumerate(secs):
        if s[2] & 2 and s[5]:
            al = max(s[8], 4)
            cur = (cur + al - 1) & ~(al - 1)
            place[i] = cur
            data = d[s[4]:s[4] + s[5]] if s[1] != 8 else bytes(s[5])
            for k in range(0, len(data)):
                pass
            put(mem_pages, cur, data)
            cur += s[5]
    # symbols
    symtab = next(i for i, s in enumerate(secs) if s[1] == 2)
    st = secs[symtab]
    strtab = secs[st[6]][4]
    syms = []
    for k in range(st[5] // 16):
        nm, val, sz, info, oth, shn = struct.unpack('>IIIBBH', d[st[4] + k * 16: st[4] + k * 16 + 16])
        syms.append((name(nm, strtab), val, shn, info))
    defined = {}
    for nm, val, shn, info in syms:
        if 0 < shn < 0xFF00 and shn in place and nm:
            defined[nm] = place[shn] + val
    def resolve(k):
        nm, val, shn, info = syms[k]
        if (info & 0xF) == 3 and shn in place:   # section symbol
            return place[shn]
        if nm in symaddr and nm not in keep:     # other game functions / data: the original's
            return symaddr[nm]
        if 0 < shn < 0xFF00 and shn in place:
            return place[shn] + val
        if nm in symaddr:
            return symaddr[nm]
        if nm in helpers:
            return helpers[nm]
        if nm in NAME_ALIAS and NAME_ALIAS[nm] in symaddr:
            return symaddr[NAME_ALIAS[nm]]
        if nm.startswith('_') and nm[1:] in symaddr:   # __asm__("_fn_X") labels of the host view
            return symaddr[nm[1:]]
        if nm.startswith(('fe9_', 'FE9_')) and '*' in helpers:
            return helpers['*'](nm)                   # host-only helper: a zero stand-in
        raise Unimpl('unresolved symbol %s' % nm)
    # relocations
    for i, s in enumerate(secs):
        if s[1] != 4:
            continue
        tgt = s[7]
        if tgt not in place:
            continue
        tbase = place[tgt]
        for k in range(s[5] // 12):
            off, info, addend = struct.unpack('>IIi', d[s[4] + k * 12: s[4] + k * 12 + 12])
            typ, sym = info & 0xFF, info >> 8
            S = (resolve(sym) + addend) & MASK
            P = tbase + off
            if typ == 1:     # ADDR32
                put(mem_pages, P, struct.pack('>I', S))
            elif typ == 4:   # ADDR16_LO
                put(mem_pages, P, struct.pack('>H', S & 0xFFFF))
            elif typ == 5:   # ADDR16_HI
                put(mem_pages, P, struct.pack('>H', S >> 16))
            elif typ == 6:   # ADDR16_HA
                put(mem_pages, P, struct.pack('>H', ((S + 0x8000) >> 16) & 0xFFFF))
            elif typ in (10, 18):  # REL24 / PLTREL24
                v = struct.unpack('>I', get(mem_pages, P, 4))[0]
                rel = (S - P) & 0x03FFFFFC
                if not -0x02000000 <= (S - P) < 0x02000000:
                    raise Unimpl('REL24 out of range %#x -> %#x' % (P, S))
                put(mem_pages, P, struct.pack('>I', (v & 0xFC000003) | rel))
            elif typ == 11:  # REL14
                v = struct.unpack('>I', get(mem_pages, P, 4))[0]
                put(mem_pages, P, struct.pack('>I', (v & 0xFFFF0003) | ((S - P) & 0xFFFC)))
            elif typ == 26:  # REL32
                put(mem_pages, P, struct.pack('>I', (S - P) & MASK))
            else:
                raise Unimpl('reloc type %d' % typ)
    return defined


def put(pages, a, data):
    i = 0
    while i < len(data):
        n = (a + i) >> 12
        o = (a + i) & 0xFFF
        k = min(len(data) - i, 0x1000 - o)
        p = pages.get(n)
        p = bytearray(p) if p is not None else bytearray(0x1000)
        p[o:o + k] = data[i:i + k]
        pages[n] = bytes(p)
        i += k


def get(pages, a, n):
    return bytes(pages.get((a + i) >> 12, bytes(0x1000))[(a + i) & 0xFFF] for i in range(n))


# ---- compile the game C for ppc32 --------------------------------------------------------
def clang_bin():
    c = sorted(glob.glob('/opt/homebrew/opt/llvm*/bin/clang'))
    return c[-1] if c else None


def compile_ppc(src, out):
    try:
        return compile_ppc_view(src, out, 'ppc_compat.h')
    except RuntimeError as e:
        first = e
    try:
        # host view: the file's C++-only fixes are under TARGET_PC
        return compile_ppc_view(src, out, 'ppc_compat_pc.h')
    except RuntimeError:
        raise first


def compile_ppc_view(src, out, compat):
    env = dict(os.environ)
    for k in ('HTU_NO_HDR', 'HTU_NO_WSTRUCT', 'HTU_NO_VPTRM', 'HTU_NO_SLOT32', 'HTU_NO_INTSLOT', 'HTU_NO_VCONV',
              'HTU_NO_BITFIX', 'HTU_NO_DPTR', 'HTU_NO_ABI', 'HTU_NO_I32RET', 'HTU_NO_LARR'):
        env[k] = '1'
    code = r'''
import os, sys
sys.path.insert(0, %r)
import host_tu as h
# the fix loop sees the MWCC view too (TARGET_PC 0): conflicts only there get their aliases
h.COMMON = [x if x != "mwcc_compat.h" else %r for x in h.COMMON]
r = h.process(%r, False)
if not r["ok"]:
    print("FAIL", r["errors"][:2]); sys.exit(1)
ext = ".cpp" if r["lang"] == "c++" else ".c"
open(%r + ext, "w").write(r["text"])
import json
print(json.dumps([r["lang"], [x for x in h.flags_for(%r, r["lang"]) if "tu/hdr" not in x]]))
''' % (HERE, os.path.join(HERE, 'ppc', compat), src, out, src)
    p = subprocess.run([sys.executable, '-c', code], cwd=ROOT, env=env, capture_output=True, text=True)
    if p.returncode:
        raise RuntimeError('host_tu: ' + (p.stdout + p.stderr)[-500:])
    import json
    lang, flags = json.loads(p.stdout.strip().split('\n')[-1])
    tu = out + ('.cpp' if lang == 'c++' else '.c')
    cmd = [clang_bin(), '-target', 'powerpc-unknown-linux-gnu', '-O1', '-ffreestanding', '-fno-builtin', '-fno-exceptions',
           '-fms-extensions', '-fms-compatibility', '-fno-common', '-Wno-everything', '-ferror-limit=5', '-fno-jump-tables',
           '-include', os.path.join(HERE, 'ppc', compat), '-DVERSION_GFEE01', '-Dmain=fe9_game_main'] + \
          flags + ['-c', tu, '-o', out]
    p = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    if p.returncode:
        raise RuntimeError('clang ppc: ' + p.stderr[-800:])


# ---- runtime helpers clang may call -----------------------------------------------------
HELPER_BASE = 0x817F0000
# names the C uses for functions symbols.txt lists by address
NAME_ALIAS = {'BSearch': 'fn_802612A0'}   # sndBSearch (port/dol-extra/musyx_fx.cpp)


def _r64(cpu, a):
    return (cpu.r[a] << 32) | cpu.r[a + 1]


def _w64(cpu, v):
    v &= (1 << 64) - 1
    cpu.r[3], cpu.r[4] = v >> 32, v & MASK


def _s64(v):
    v &= (1 << 64) - 1
    return v - (1 << 64) if v >> 63 else v


def _sdiv(a, b):
    return 0 if b == 0 else abs(a) // abs(b) * (1 if (a < 0) == (b < 0) else -1)


HELPERS = {   # compiler runtime calls clang emits for ppc32 (Python stand-ins, at fake addresses)
    '__divdi3': lambda c: _w64(c, _sdiv(_s64(_r64(c, 3)), _s64(_r64(c, 5)))),
    '__udivdi3': lambda c: _w64(c, 0 if not _r64(c, 5) else _r64(c, 3) // _r64(c, 5)),
    '__moddi3': lambda c: _w64(c, 0 if not _s64(_r64(c, 5)) else _s64(_r64(c, 3)) - _sdiv(_s64(_r64(c, 3)), _s64(_r64(c, 5))) * _s64(_r64(c, 5))),
    '__umoddi3': lambda c: _w64(c, 0 if not _r64(c, 5) else _r64(c, 3) % _r64(c, 5)),
    '__ashldi3': lambda c: _w64(c, _r64(c, 3) << (c.r[5] & 63)),
    '__lshrdi3': lambda c: _w64(c, _r64(c, 3) >> (c.r[5] & 63)),
    '__ashrdi3': lambda c: _w64(c, _s64(_r64(c, 3)) >> (c.r[5] & 63)),
    '__muldi3': lambda c: _w64(c, _r64(c, 3) * _r64(c, 5)),
}


def make_helpers(base=HELPER_BASE):
    """name -> fake address, address -> stub; names['*'](nm) allocates a zero stand-in (data or
    function: 0x100 zero bytes, and a stub returning 0 when called)"""
    names, stubs = {}, {}
    for i, (nm, fn) in enumerate(sorted(HELPERS.items())):
        a = base + i * 4
        names[nm] = a
        stubs[a] = fn
    nxt = [base + 0x1000]
    def extra(nm):
        if nm not in names:
            names[nm] = nxt[0]
            stubs[nxt[0]] = lambda c: c.r.__setitem__(3, 0)
            nxt[0] += 0x100
        return names[nm]
    names['*'] = extra
    return names, stubs


# ---- the test --------------------------------------------------------------------------------
def gen_args(rng, params):
    ir, fr = [], []
    for t in params:
        t = t.strip()
        if '*' in t:
            ir.append(rng.randrange(HEAP[0], HEAP[1]) & ~3)
        elif re.search(r'\b(f32|float|f64|double)\b', t):
            fr.append(rng.choice([0.0, 1.0, -1.0, 0.5, 2.0, 10.0, rng.uniform(-100, 100)]))
        elif re.search(r'\bu8\b|\bs8\b|char|bool', t):
            ir.append(rng.randrange(0, 256) if 'u8' in t else rng.randrange(-128, 128) & MASK)
        elif re.search(r'\b(u16|s16|short)\b', t):
            ir.append(rng.randrange(0, 64))
        elif rng.random() < 0.5:   # s32 / u32 parameters are often pointers in the drafts
            ir.append(rng.randrange(HEAP[0], HEAP[1]) & ~3)
        else:
            ir.append(rng.choice([0, 1, 2, 3, 4, 7, rng.randrange(0, 64), rng.randrange(-8, 8) & MASK]))
    return ir, fr


def run_one(entry, base_pages, seed, ir, fr, syms, stubs, limit):
    mem = Memory(seed, base_pages)
    cpu = CPU(mem, syms, stubs, limit)
    cpu.r[1] = STACK_TOP - 0x100
    cpu.r[2] = SDA2_BASE
    cpu.r[13] = SDA_BASE
    for i, v in enumerate(ir[:8]):
        cpu.r[3 + i] = v & MASK
    for i, v in enumerate(fr[:8]):
        cpu.f[1 + i] = v
    status = 'ok'
    try:
        cpu.call(entry)
    except Timeout:
        status = 'timeout'
    except Unimpl as e:
        status = 'unimpl: %s' % e
    except (IndexError, KeyError, ValueError, OverflowError, ZeroDivisionError) as e:
        status = 'error: %s' % e
    return status, cpu, mem


def stub_table(symaddr):
    """original functions that are not run (hardware / OS / output): return 0"""
    st = {}
    for nm, a in symaddr.items():
        if re.match(r'(OS(Report|Panic|DisableInterrupts|EnableInterrupts|RestoreInterrupts|GetTime|GetTick|'
                    r'WaitVBlank|Sleep|YieldThread|LockMutex|UnlockMutex)|GX|VI|PAD|DVD|AR[QS]?|AI[A-Z]|DSP|CARD|'
                    r'DC[A-Z]|IC[A-Z]|ConsolePrintf)', nm):
            def zero(cpu):
                cpu.r[3] = 0
            st[a] = zero
    return st


def compare(fn, n, src=None, verbose=False, limit=2_000_000):
    symaddr, symname, sec = load_symbols()
    sel = load_selection()
    defs = load_defs()
    if fn not in symaddr:
        return 'no symbol'
    cls, path = sel.get(fn, ('?', None))
    path = src or path
    if not path or path == '-':
        return 'no source'
    params = defs.get(fn, ('?', []))[1]
    base = load_dol(os.path.join(ROOT, 'orig/GFEE01/sys/main.dol'))
    tmp = tempfile.mkdtemp(prefix='ppcdiff_')
    obj = os.path.join(tmp, 'tu.o')
    try:
        compile_ppc(path, obj)
    except RuntimeError as e:
        return 'compile: %s' % str(e)[:300]
    pages_b = dict(base)
    try:
        hnames, hstubs = make_helpers()
        defined = load_elf(obj, pages_b, OBJ_BASE, symaddr, hnames, keep=(fn,))
    except Unimpl as e:
        return 'link: %s' % e
    if fn not in defined:
        return 'not in object'
    stubs = stub_table(symaddr)
    stubs.update(hstubs)
    res = {'same': 0, 'diff': 0, 'skip': 0}
    first = None
    for t in range(n):
        rng = random.Random(t * 7919 + 1)
        ir, fr = gen_args(rng, params)
        sa, ca, ma = run_one(symaddr[fn], base, t, ir, fr, symname, stubs, limit)
        sb, cb, mb = run_one(defined[fn], pages_b, t, ir, fr, symname, stubs, limit)
        if sa != 'ok' or sb != 'ok':
            res['skip'] += 1
            if sa != sb and (sa == 'ok' or sb == 'ok'):
                res['diff'] += 1    # one version finished, the other did not
            if verbose: print('  seed %d: A %s / B %s' % (t, sa, sb))
            continue
        ret_a = (ca.r[3], ca.r[4], f2s(ca.f[1]))
        ret_b = (cb.r[3], cb.r[4], f2s(cb.f[1]))
        wa = {a: v for a, v in ma.written.items() if not OBJ_BASE <= a < OBJ_BASE + 0xC0000}
        wb = {a: v for a, v in mb.written.items() if not OBJ_BASE <= a < OBJ_BASE + 0xC0000}
        mdiff = sorted(a for a in set(wa) | set(wb) if wa.get(a, ma.u8(a)) != wb.get(a, mb.u8(a)))
        rtype = defs.get(fn, ('?', []))[0]
        retdiff = False
        if rtype not in ('void', '?'):
            if re.search(r'\b(f32|f64|float|double)\b', rtype):
                x, y = ret_a[2], ret_b[2]
                retdiff = not (x == y or (math.isnan(x) and math.isnan(y)) or
                               (math.isfinite(x) and math.isfinite(y) and abs(x - y) <= 1e-5 * max(1.0, abs(x))))
            elif 'u64' in rtype or 's64' in rtype:
                retdiff = ret_a[:2] != ret_b[:2]
            else:
                w = 0xFF if rtype in ('u8', 's8', 'bool') else 0xFFFF if rtype in ('u16', 's16') else MASK
                retdiff = (ret_a[0] & w) != (ret_b[0] & w)
        if mdiff or retdiff:
            res['diff'] += 1
            if first is None:
                first = (t, ir, fr, ret_a, ret_b, mdiff[:16], {a: (wa.get(a), wb.get(a)) for a in mdiff[:16]})
        else:
            res['same'] += 1
    out = '%s [%s] %s: same %d diff %d skip %d' % (fn, cls, path, res['same'], res['diff'], res['skip'])
    if first:
        t, ir, fr, ra, rb, md, vals = first
        out += '\n  first diff seed %d args %s %s\n  ret A %s B %s\n  mem %s' % (
            t, [hex(x) for x in ir], fr, [hex(x) if isinstance(x, int) else x for x in ra],
            [hex(x) if isinstance(x, int) else x for x in rb],
            ' '.join('%08x:%s/%s' % (a, '%02x' % v[0] if v[0] is not None else '--', '%02x' % v[1] if v[1] is not None else '--') for a, v in vals.items()))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('fns', nargs='*')
    ap.add_argument('-n', type=int, default=100)
    ap.add_argument('--src')
    ap.add_argument('--limit', type=int, default=2_000_000)
    ap.add_argument('-v', action='store_true')
    ap.add_argument('--list', help='regex over function names: draft / equiv functions to test')
    a = ap.parse_args()
    fns = list(a.fns)
    if a.list:
        sel = load_selection()
        fns += sorted(f for f, (c, p) in sel.items() if c in ('draft', 'equiv') and re.search(a.list, f))
    for f in fns:
        r = compare(f, a.n, a.src, a.v, a.limit)
        print(r if r.startswith(f) else '%s ERROR %s' % (f, r), flush=True)


if __name__ == '__main__':
    main()
