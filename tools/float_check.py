#!/usr/bin/env python3
"""Compare the float constants a function loads with the original's, by value.

  tools/float_check.py [--all] [fn ...]

For every draft function (build/c_coverage.json; --all: every function with C, exact ones
included; or the listed functions) the multiset of values loaded by lfs/lfd/lfsu/lfdu from
named data (sdata2/rodata/data symbols, original values from main.dol) or from the object's
own literals (@N, values from the object) is compared with the original asm's. Pairing is by
value, not by position, so a misaligned draft does not report noise. A line is printed for
each function whose multisets differ:

  fn_X  src  VALUES  ours-only: [lfs 500]  orig-only: [lfs 0]

VALUES: some value is loaded only by one side (the strong lead); SWAP: both sides load values
the other loads fewer times (a literal replaced by another one the function also uses);
counts: one side loads a value more often (often only a reload / rematerialisation).

Built objects (build/GFEE01/src/...) are used for files in the build; wip files and files
without an object are compiled like tools/eqperm.py does. A difference is a lead: a wrong
literal (fn_80098E9C stored 0.0f where the original stores 500.0f), a missing or extra
statement, or a constant the compiler folded differently (x * 0.5f vs x / 2.0f). Integer
conversion constants (0x43300000_80000000 and 0x43300000_00000000) are ignored.
"""
import collections
import json
import os
import re
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import draft_triage as dt  # noqa: E402
import eqperm  # noqa: E402

ROOT = dt.ROOT
os.chdir(ROOT)
DOL = os.path.join(ROOT, "orig/GFEE01/sys/main.dol")
MAGIC = {0x4330000080000000, 0x4330000000000000}


def dol_reader():
    data = open(DOL, "rb").read()
    offs = struct.unpack(">18I", data[0:0x48])
    addrs = struct.unpack(">18I", data[0x48:0x90])
    sizes = struct.unpack(">18I", data[0x90:0xD8])

    def read(addr, size):
        for o, a, s in zip(offs, addrs, sizes):
            if s and a <= addr and addr + size <= a + s:
                return data[o + addr - a:o + addr - a + size]
        return None
    return read


READ = dol_reader()
SYMS = {}
for line in open(os.path.join(ROOT, "config/GFEE01/symbols.txt")):
    m = re.match(r"\s*(\S+)\s*=\s*\.?[\w.]+:0x([0-9A-Fa-f]+);", line)
    if m:
        SYMS[m.group(1)] = int(m.group(2), 16)

LOAD = re.compile(r"^(lfsu?|lfdu?)\s+f\d+,\s*\"?([@\w$.]+?)\"?(?:\+0x([0-9A-Fa-f]+))?@(sda21|l)\(")


def val(kind, raw):
    if raw is None:
        return None
    if kind.startswith("lfs"):
        f = struct.unpack(">f", raw)[0]
        return "%g" % f if f == f else "nan:" + raw.hex()
    if struct.unpack(">Q", raw)[0] in MAGIC:
        return None
    f = struct.unpack(">d", raw)[0]
    return "%.12g" % f if f == f else "nan:" + raw.hex()


def local_objects(text):
    """{name: bytes} for the data objects of a dtk disassembly."""
    out = {}
    name, buf = None, b""
    for line in text.splitlines():
        line = line.strip()
        if line.startswith(".obj "):
            name = line[5:].split(",")[0].strip().strip('"')
            buf = b""
        elif line.startswith(".endobj"):
            if name is not None:
                out[name] = buf
            name = None
        elif name is not None:
            sk = re.match(r"\.(?:skip|zero|space)\s+(0x[0-9A-Fa-f]+|\d+)", line)
            if sk:
                buf += b"\0" * int(sk.group(1), 0)
            m = re.match(r"\.(4byte|8byte|2byte|byte|float|double)\s+(.*)", line)
            if m:
                k, vs = m.groups()
                for v in vs.split("#")[0].split(","):
                    v = v.strip()
                    if not v:
                        continue
                    try:
                        if k == "float":
                            buf += struct.pack(">f", float(v))
                        elif k == "double":
                            buf += struct.pack(">d", float(v))
                        else:
                            n = {"4byte": 4, "8byte": 8, "2byte": 2, "byte": 1}[k]
                            buf += (int(v, 0) & ((1 << (8 * n)) - 1)).to_bytes(n, "big")
                    except ValueError:
                        buf += b"\0" * {"float": 4, "double": 8, "4byte": 4, "8byte": 8, "2byte": 2, "byte": 1}[k]
    return out


def loads(ins, objs):
    c = collections.Counter()
    for _pc, i in ins:
        m = LOAD.match(i)
        if not m:
            continue
        kind, sym, add, _ = m.groups()
        add = int(add, 16) if add else 0
        n = 4 if kind.startswith("lfs") else 8
        if objs is not None and sym in objs:
            raw = objs[sym][add:add + n]
            raw = raw if len(raw) == n else None
        elif sym in SYMS:
            raw = READ(SYMS[sym] + add, n)
        elif re.match(r"lbl_[0-9A-F]{8}$", sym):
            raw = READ(int(sym[4:], 16) + add, n)
        else:
            raw = None
        v = val(kind, raw)
        c[(kind[:3], v if raw is not None else "?" + sym)] += 1 if v is not None or raw is None else 0
    return +c


def object_text(src, cache={}):
    if src in cache:
        return cache[src]
    rel = os.path.splitext(os.path.relpath(src, "src"))[0] + ".o"
    obj = os.path.join(ROOT, "build/GFEE01/src", rel)
    text = None
    if "/wip/" not in src and os.path.exists(obj) and os.path.getmtime(obj) >= os.path.getmtime(src):
        with tempfile.TemporaryDirectory(dir=os.path.join(ROOT, "build/tmp")) as td:
            s = os.path.join(td, "o.s")
            subprocess.run([dt.DTK, "elf", "disasm", obj, s], capture_output=True, stdin=subprocess.DEVNULL)
            if os.path.exists(s):
                text = open(s, errors="replace").read()
    if text is None:
        with tempfile.TemporaryDirectory(dir=os.path.join(ROOT, "build/tmp")) as td:
            if eqperm.compile_text(src, open(src).read(), td) is not None:
                text = open(os.path.join(td, "out.s"), errors="replace").read()
    cache[src] = text
    return text


def fmt(c):
    return "[" + ", ".join("%s %s%s" % (k, v, " x%d" % n if n > 1 else "") for (k, v), n in sorted(c.items(), key=str)) + "]"


def main():
    cov = json.load(open("build/c_coverage.json"))
    names = [a for a in sys.argv[1:] if not a.startswith("--")]
    if not names:
        names = cov["functions"]["draft"] + (cov["functions"]["equiv"] + cov["functions"]["exact"] if "--all" in sys.argv else [])
    idx = dt.asm_index()
    n = bad = 0
    for fn in names:
        src = cov["files"].get(fn)
        if not src or fn not in idx or not os.path.exists(src):
            continue
        text = object_text(src)
        if text is None:
            print("%s\t%s\tCOMPILE FAIL" % (fn, src))
            continue
        fns = dt.parse_fns(text)
        if fn not in fns:
            continue
        n += 1
        ours = loads(fns[fn], local_objects(text))
        orig = loads(idx[fn], None)
        if ours != orig:
            bad += 1
            tag = "VALUES" if set(ours) != set(orig) else "SWAP" if (ours - orig) and (orig - ours) else "counts"
            print("%s\t%s\t%s\tours-only: %s\torig-only: %s" % (fn, src, tag, fmt(ours - orig), fmt(orig - ours)), flush=True)
    print("# %d functions checked, %d differ" % (n, bad), file=sys.stderr)


if __name__ == "__main__":
    main()
