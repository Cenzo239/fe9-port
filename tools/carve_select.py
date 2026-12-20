#!/usr/bin/env python3
"""Pick the carved units that can be linked (after a build of the carved tree).

A unit qualifies when every function matches 100% in report.json, its object
has no data besides .text (or .sdata2, which tools/sdata2_fit.py must then
place), it references no symbol the DOL doesn't name, and its functions come
out in DOL order.

usage: tools/carve_select.py [--sdata2] safe_list.txt > candidates.txt
"""
import json
import re
import struct
import sys

exec(open("tools/resolve_externs.py").read().split("\ndef main")[0])

ALLOW_SDATA2 = "--sdata2" in sys.argv  # leave .sdata2 units for tools/sdata2_fit.py
safe = open([a for a in sys.argv[1:] if not a.startswith("--")][0]).read().split()
r = json.load(open(f"build/{VERSION}/report.json"))
rep = {}
for u in r["units"]:
    fs = u.get("functions", [])
    rep[u["name"].split("/", 1)[1]] = bool(fs) and all(f.get("fuzzy_match_percent", 0) == 100 for f in fs)
names_all = set(re.findall(r"^(\S+) = ", open(SYMBOLS).read(), re.M))
addr = {}
for l in open(SYMBOLS):
    m = re.match(r"(\S+) = \.text:0x([0-9A-F]+);", l)
    if m:
        addr[m.group(1)] = int(m.group(2), 16)


def sec_sizes(path):
    d = open(path, "rb").read()
    shoff = struct.unpack(">I", d[0x20:0x24])[0]
    shentsize, shnum, shstrndx = struct.unpack(">HHH", d[0x2E:0x34])
    ss = [struct.unpack(">10I", d[shoff + i * shentsize : shoff + i * shentsize + 40]) for i in range(shnum)]
    cstr = lambda o: d[o : d.index(b"\0", o)].decode()
    return {cstr(ss[shstrndx][4] + s[0]): s[5] for s in ss if s[1] in (1, 8)}


for u in safe:
    if not rep.get(u):
        print(f"# {u}: not 100%", file=sys.stderr)
        continue
    path = f"build/{VERSION}/src/{u}.o"
    extra = {k for k, v in sec_sizes(path).items() if v and k not in (".text", ".comment") and not k.startswith(".mwcats")}
    if extra - ({".sdata2"} if ALLOW_SDATA2 else set()):
        print(f"# {u}: data {sorted(extra)}", file=sys.stderr)
        continue
    n, s, rl = read_elf(path)
    used = {si for sec in rl.values() for off, si, rt, add in sec}
    und = [s[i][0] for i in used if s[i][4] == 0 and s[i][0] and s[i][0] not in names_all]
    if und:
        print(f"# {u}: undefined {und[:3]}", file=sys.stderr)
        continue
    ti = n.index(".text")
    fs = sorted((v, re.sub(r"__F.*", "", nm)) for nm, v, sz, info, sh in s if sh == ti and (info & 0xF) == 2)
    a = [addr.get(nm, -1) for v, nm in fs]
    if a != sorted(a) or -1 in a:
        print(f"# {u}: order", file=sys.stderr)
        continue
    print(u)
