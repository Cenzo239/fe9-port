#!/usr/bin/env python3
"""Scriptable RAM dumps and breakpoint traces from Dolphin through its GDB stub.

From RD's tools/port/oracle/dolphin_gdb.py (stdlib only); the RD-specific hooks (battle struct,
heap, RNG addresses) are replaced by generic ones. Driven by `dolphin_ref.py run --gdb`
(docs/port/P4_DOLPHIN.md, "RAM oracle"), or by hand:

usage: dolphin_gdb.py PORT CMDFILE

Dolphin.ini [General] GDBPort = PORT makes Dolphin wait for a debugger before the first
instruction. Start this right after Dolphin; it connects, then runs the lines appended to
CMDFILE (polled, so a shell or another script drives it while the game runs):
  cont                     resume emulation
  brk                      stop emulation (Ctrl-C)
  waitframe DIR N          wait until DIR holds framedump_M.png with M >= N (Dolphin's frame
                           dump folder; emulation keeps running)
  sleep S                  wait S seconds (emulation keeps running)
  read ADDR LEN            print LEN bytes at ADDR (hex)
  write ADDR HEX           write bytes
  dump ADDR LEN PATH       write memory to PATH (unmapped tail is zero-filled);
                           MEM1: dump 80000000 1800000 mem1.raw
  raw PACKET               send one GDB packet, print the reply
  trace OUT [nMAX] [@N] ADDR...  breakpoints (Dolphin -d): one line per hit to OUT with pc lr
                           r3..r10 f1..f8, until 'untrace', MAX hits or frame N (in the folder
                           of the last waitframe)
  watch OUT ADDR...        write watchpoints (1 byte each, Dolphin -d): 'pc lr stop-packet bytes'
                           per hit, until 'untrace'
  hook DIR [nMAX] [@N] ADDR rN:LEN...  at each entry of ADDR and at its return, LEN bytes at the
                           entry value of register rN to DIR/NNN_{in,out}_rN.bin, registers to
                           DIR/NNN_regs.txt (Dolphin -d); until 'untrace', MAX calls or frame N
  regs                     print the 'g' reply
  quit                     close the connection and exit
Dolphin's stub stops listening when the connection closes, so this keeps running (and the
connection open) after errors; while CMDFILE.hold exists it also stays after it ends.
"""
import os, shlex, socket, sys, time

def cs(b): return sum(b) & 0xFF

class G:
    def __init__(s, port):
        for _ in range(600):
            try:
                s.s = socket.create_connection(('127.0.0.1', port)); break
            except OSError:
                time.sleep(0.5)
        s.s.settimeout(None)
        s.buf = b''
    def _recv(s):
        while True:
            i = s.buf.find(b'$')
            if i >= 0:
                j = s.buf.find(b'#', i)
                if j >= 0 and len(s.buf) >= j + 3:
                    data = s.buf[i + 1:j]
                    s.buf = s.buf[j + 3:]
                    s.s.sendall(b'+')
                    return data
            d = s.s.recv(65536)
            if not d: raise EOFError
            s.buf += d
    def drain(s):
        s.s.settimeout(0.2)
        try:
            while True:
                d = s.s.recv(65536)
                if not d: break
                s.buf += d
        except (socket.timeout, BlockingIOError):
            pass
        s.s.settimeout(None)
        while b'$' in s.buf and b'#' in s.buf[s.buf.find(b'$'):]:
            i = s.buf.find(b'$'); j = s.buf.find(b'#', i)
            if len(s.buf) < j + 3: break
            print('stale packet', s.buf[i:j + 3][:80], flush=True)
            s.buf = s.buf[j + 3:]
        s.buf = s.buf.replace(b'+', b'')
    def mem(s, a, n):
        for _ in range(2):
            r = s.cmd('m%x,%x' % (a, n))
            if len(r) == 2 * n:
                try: return bytes.fromhex(r.decode())
                except ValueError: pass
            print('bad m reply', hex(a), r[:40], flush=True)
            s.drain()
        raise RuntimeError('m failed')
    def cmd(s, c, reply=True):
        c = c.encode()
        s.s.sendall(b'$' + c + b'#%02x' % cs(c))
        if reply:
            r = s._recv()
            return r
    def drain_acks(s):
        s.buf = s.buf.replace(b'+', b'')

def main():
    port, cf = int(sys.argv[1]), sys.argv[2]
    global G0
    g = G0 = G(port)
    print('connected', flush=True)
    print('stop:', g.cmd('?'), flush=True)
    done = 0
    while True:
        lines = open(cf).read().splitlines() if os.path.exists(cf) else []
        for ln in lines[done:]:
            done += 1
            p = shlex.split(ln)   # paths may be quoted (spaces)
            if not p: continue
            t0 = time.time()
            try:
                run1(g, p, t0)
            except Exception as e:
                print('command failed', p, repr(e), flush=True)
        time.sleep(0.2)

def run1(g, p, t0):
            if p[0] == 'cont':
                g.cmd('c', reply=False); print('continued', flush=True)
            elif p[0] == 'brk':
                g.s.sendall(b'\x03'); print('break:', g._recv(), flush=True)
            elif p[0] == 'read':
                a, n = int(p[1], 16), int(p[2], 16)
                g.drain(); print('read', g.mem(a, n).hex(), flush=True)
            elif p[0] == 'dump':
                a, n, path = int(p[1], 16), int(p[2], 16), p[3]
                g.drain(); out = bytearray(); step = 0x800
                while len(out) < n:
                    k = min(step, n - len(out))
                    try:
                        out += g.mem(a + len(out), k)
                    except RuntimeError:
                        print('unmapped from', hex(a + len(out)), '-> zero fill', flush=True)
                        out += bytes(n - len(out))
                open(path, 'wb').write(out)
                print('dumped', path, len(out), '%.1fs' % (time.time() - t0), flush=True)
            elif p[0] == 'write':
                a, h = int(p[1], 16), p[2]
                g.drain(); print('write', p[1], h, g.cmd('M%x,%x:%s' % (a, len(h) // 2, h)), flush=True)
            elif p[0] == 'watch':
                watch(g, p[1], [int(x, 16) for x in p[2:]])
            elif p[0] == 'waitframe':
                waitframe(p[1], int(p[2]))
            elif p[0] == 'sleep':
                time.sleep(float(p[1])); print('slept', p[1], flush=True)
            elif p[0] == 'hook':
                mx, rest = _max(p[2:])
                hook(g, p[1], int(rest[0], 16), [(int(x.split(':')[0][1:]), int(x.split(':')[1], 16)) for x in rest[1:]], mx)
            elif p[0] == 'trace':
                mx, rest = _max(p[2:])
                trace(g, [int(x, 16) for x in rest], p[1], mx)
            elif p[0] == 'raw':
                g.drain(); print('raw', p[1], g.cmd(p[1])[:200], flush=True)
            elif p[0] == 'regs':
                print('regs', g.cmd('g')[:200], flush=True)
            elif p[0] == 'quit':
                print('quit', flush=True); sys.exit(0)

UNTIL = None   # (frame dump folder, frame): set by a trace / hook token @N after a waitframe

def _max(args):
    """leading options of trace / hook: nMAX (stop after MAX hits / calls) and @N (stop once
    frame N is in the folder of the last waitframe)"""
    global UNTIL
    mx = 0; UNTIL = None
    while args and (args[0].startswith('n') or args[0].startswith('@')):
        if args[0][0] == 'n': mx = int(args[0][1:])
        else: UNTIL = (FRAMEDIR, int(args[0][1:]))
        args = args[1:]
    return mx, args

FRAMEDIR = None

def _reached(d, n):
    import re
    try: names = os.listdir(d)
    except OSError: return False
    return any(int(m.group(1)) >= n for m in (re.match(r'framedump_(\d+)\.png$', x) for x in names) if m)

def waitframe(d, n):
    global FRAMEDIR
    FRAMEDIR = d
    while not _reached(d, n):
        time.sleep(0.01)
    print('frame', n, 'reached', flush=True)

def _reg(g, n): return int(g.cmd('p%x' % n), 16)
def _freg(g, n):   # f0..f31 are GDB registers 32..63, sent as the 64-bit double (ps0)
    import struct
    v = g.cmd('p%x' % (32 + n))
    try: return struct.unpack('>d', bytes.fromhex(v.decode()))[0]
    except Exception: return float('nan')

def _stops(g, cf, base):
    """next stop packet's pc, or None once an 'untrace' line follows line `base` of CMDFILE"""
    import select
    while True:
        r, _, _ = select.select([g.s], [], [], 0.3)
        if r or b'$' in g.buf:
            pkt = g._recv()
            if not pkt.startswith(b'T') and not pkt.startswith(b'S'):
                continue
            regs = dict(kv.split(b':') for kv in pkt[3:].split(b';') if b':' in kv)
            return int(regs.get(b'40', b'0'), 16)
        lines = open(cf).read().splitlines()
        if any(l.strip() == 'untrace' for l in lines[base:]) or (UNTIL and UNTIL[0] and _reached(*UNTIL)):
            g.s.sendall(b'\x03'); g._recv()
            return None

def _stepover(g, pc):
    g.cmd('z0,%x,4' % pc)
    g.s.sendall(b'$s#73'); g._recv()
    g.cmd('Z0,%x,4' % pc)

def trace(g, addrs, out, mx=0):
    """trace OUT [nMAX] ADDR...: breakpoints on ADDR, per hit 'pc lr r3..r10 f1..f8 #hit' to OUT
    until 'untrace' or MAX hits. Needs Dolphin started with -d (debug mode), otherwise the JIT does
    not check breakpoints and nothing is logged. Each hit stops the CPU: slow with hot functions.
    Leaves the CPU running."""
    cf = sys.argv[2]
    base = len(open(cf).read().splitlines())
    g.drain()
    for a in addrs:
        print('Z0', hex(a), g.cmd('Z0,%x,4' % a), flush=True)
    f = open(out, 'a')
    hits = 0
    g.cmd('c', reply=False)
    while True:
        pc = _stops(g, cf, base)
        if pc is not None:
            lr = _reg(g, 0x43)
            r = [_reg(g, n) for n in range(3, 11)]
            fl = [_freg(g, n) for n in range(1, 9)]
            hits += 1
            f.write('%08x %08x %s %s #%d\n' % (pc, lr, ' '.join('%08x' % x for x in r),
                                               ' '.join('%g' % x for x in fl), hits)); f.flush()
            _stepover(g, pc)
            if not (mx and hits >= mx):
                g.cmd('c', reply=False)
                continue
            g.s.sendall(b'\x03')
            try: g._recv()
            except Exception: pass
        for a in addrs:
            g.cmd('z0,%x,4' % a)
        g.cmd('c', reply=False)
        print('trace ended,', hits, 'hits', flush=True)
        return

def watch(g, out, addrs):
    """watch OUT ADDR...: write watchpoints (Z2, 1 byte; Dolphin -d), per hit 'pc lr r3 val' to OUT, until 'untrace'"""
    import select
    cf = sys.argv[2]
    base = len(open(cf).read().splitlines())
    g.drain()
    for a in addrs:
        print('Z2', hex(a), g.cmd('Z2,%x,1' % a), flush=True)
    f = open(out, 'a'); hits = 0
    g.cmd('c', reply=False)
    while True:
        r, _, _ = select.select([g.s], [], [], 0.3)
        if r or b'$' in g.buf:
            pkt = g._recv()
            if not pkt.startswith(b'T') and not pkt.startswith(b'S'):
                continue
            regs = dict(kv.split(b':') for kv in pkt[3:].split(b';') if b':' in kv)
            pc = int(regs.get(b'40', b'0'), 16)
            lr = int(g.cmd('p43'), 16)
            vals = ' '.join(g.mem(a, 1).hex() for a in addrs)
            f.write('%08x %08x %s %s\n' % (pc, lr, pkt[:40].decode(errors='replace'), vals)); f.flush()
            hits += 1
            g.cmd('c', reply=False)
            continue
        lines = open(cf).read().splitlines()
        if any(l.strip() == 'untrace' for l in lines[base:]):
            g.s.sendall(b'\x03'); g._recv()
            for a in addrs:
                g.cmd('z2,%x,1' % a)
            print('watch ended,', hits, 'hits', flush=True)
            return

def hook(g, outdir, addr, spec, mx=0):
    """hook DIR [nMAX] ADDR rN:LEN...: at each entry of ADDR and at its return (LR at entry)
    write LEN bytes at the entry value of rN to DIR/NNN_{in,out}_rN.bin and the registers to
    DIR/NNN_regs.txt; until 'untrace' or MAX calls (Dolphin -d). Leaves the CPU running."""
    os.makedirs(outdir, exist_ok=True)
    cf = sys.argv[2]
    base = len(open(cf).read().splitlines())
    g.drain()
    print('Z0', hex(addr), g.cmd('Z0,%x,4' % addr), flush=True)
    n = 0; ret = None; idx = 0; ptrs = {}
    def rd(a, k):
        o = b''
        while len(o) < k:
            c = min(0x400, k - len(o)); o += g.mem(a + len(o), c)
        return o
    def snap(tag):
        for rn, ln in spec:
            a = ptrs.get(rn, 0)
            if 0x80000000 <= a < 0x81800000:
                open(os.path.join(outdir, '%03d_%s_r%d.bin' % (idx, tag, rn)), 'wb').write(rd(a, ln))
    g.cmd('c', reply=False)
    while True:
        pc = _stops(g, cf, base)
        if pc is None:
            break
        if pc == addr:
            idx = n; n += 1
            r = [_reg(g, k) for k in range(3, 11)]
            fl = [_freg(g, k) for k in range(1, 9)]
            ret = _reg(g, 0x43)
            ptrs = {k: r[k - 3] for k in range(3, 11)}
            open(os.path.join(outdir, '%03d_regs.txt' % idx), 'w').write(
                'lr %08x %s %s\n' % (ret, ' '.join('r%d %08x' % (k, r[k - 3]) for k in range(3, 11)),
                                    ' '.join('f%d %g' % (k + 1, fl[k]) for k in range(8))))
            snap('in')
            _stepover(g, addr)
            g.cmd('Z0,%x,4' % ret)
        elif ret is not None and pc == ret:
            snap('out')
            g.cmd('z0,%x,4' % ret); ret = None
            if mx and n >= mx:
                g.s.sendall(b'\x03')
                try: g._recv()
                except Exception: pass
                break
        g.cmd('c', reply=False)
    g.cmd('z0,%x,4' % addr)
    if ret: g.cmd('z0,%x,4' % ret)
    g.cmd('c', reply=False)
    print('hook ended,', n, 'calls', flush=True)

try:
    main()
finally:
    import traceback; traceback.print_exc()
    print('exiting (Dolphin stub closes on disconnect)', flush=True)
    while os.path.exists(sys.argv[2] + '.hold'):
        time.sleep(1)
