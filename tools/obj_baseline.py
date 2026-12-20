#!/usr/bin/env python3
"""Compare every built object with a saved baseline (for C-only cleanups that must not change code).

usage:
  tools/obj_baseline.py save DIR        copy build/GFEE01/src/**/*.o and report.json to DIR
  tools/obj_baseline.py check DIR       compare the current build with DIR

check compares per object the .text bytes and relocations (targets by name; compiler-numbered
locals @N / $N / ...N and section symbols are normalised) and per function (FUNC symbols in
.text): a function that was 100 % in the baseline report must be byte- and reloc-identical; any
other function may change only if its report score did not drop. It also lists every report
function whose fuzzy score dropped. Exit status 1 on any violation.

Equivalence beats the fuzzy score (decision of 2026-11-29): a drop (report score or word
count) is accepted, and printed as "(equiv, accepted)", for a function that docs/EQUIVALENT.tsv
now lists with an equivalent class (tools/c_coverage.py EQUIV_CLASSES). Run
tools/classify_equiv.py on the file first so the TSV reflects the current C.

  tools/obj_baseline.py check DIR --accept fn_X,fn_Y
also accepts drops of the named non-exact functions (printed "(accepted)"): for draft bug fixes
whose correct control flow scores lower than the buggy draft. Exact functions are never accepted.
"""
import json
import os
import re
import shutil
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build/GFEE01"


def load(p):
    d = Path(p).read_bytes()
    shoff, = struct.unpack(">I", d[32:36])
    shentsize, shnum, shstrndx = struct.unpack(">HHH", d[46:52])
    sh = [struct.unpack(">IIIIIIIIII", d[shoff + i * shentsize: shoff + i * shentsize + 40]) for i in range(shnum)]

    def nm(tab, off):
        b = sh[tab][4] + off
        return d[b: d.index(b"\0", b)].decode("latin1")
    secname = [nm(shstrndx, s[0]) for s in sh]
    syms = []
    for symi, s in enumerate(sh):
        if s[1] == 2:
            for i in range(s[5] // 16):
                o = s[4] + i * 16
                n, val, size, info, oth, shn = struct.unpack(">IIIBBH", d[o: o + 16])
                syms.append(dict(name=nm(s[6], n), val=val, size=size, bind=info >> 4, type=info & 15, shn=shn))
            break
    rel = {}
    for s in sh:
        if s[1] == 4:
            for j in range(s[5] // 12):
                off, info, add = struct.unpack(">IIi", d[s[4] + j * 12: s[4] + j * 12 + 12])
                rel.setdefault(s[7], []).append((off, info & 255, syms[info >> 8], add))
    data = {i: d[s[4]: s[4] + s[5]] if s[1] != 8 else b"" for i, s in enumerate(sh)}
    return dict(sh=sh, sec=secname, syms=syms, rel=rel, data=data)


def norm(o, s, add):
    n = s["name"]
    if s["type"] == 3 or n == "":
        sec = o["sec"][s["shn"]] if s["shn"] < len(o["sec"]) else "?"
        return "<%s>+%x" % (sec, s["val"] + add)
    n = re.sub(r"^@\d+$", "@N", n)
    n = re.sub(r"\$\d+", "$N", n)
    n = re.sub(r"^\.\.\.(.*)\$?\d*$", r"...\1", n)
    n = re.sub(r"@\d+$", "@N", n)
    return n + ("+%x" % add if add else "")


def funcs(o):
    """{name: (bytes, relocs)} for FUNC symbols in .text sections."""
    out = {}
    for si, nm in enumerate(o["sec"]):
        if not nm.startswith(".text"):
            continue
        fs = sorted((s for s in o["syms"] if s["shn"] == si and s["type"] == 2), key=lambda s: s["val"])
        rels = o["rel"].get(si, [])
        for s in fs:
            a, b = s["val"], s["val"] + s["size"]
            r = tuple((off - a, t, norm(o, sy, add)) for off, t, sy, add in rels if a <= off < b)
            # compiler-numbered local class names (Mid$5844text_X) renumber when an earlier
            # function changes; key them without the number (in address order on collisions)
            k = re.sub(r"\$\d+", "$N", s["name"])
            while k in out:
                k += "'"
            out[k] = (o["data"][si][a:b], r)
    return out


def text_sig(o):
    out = []
    for si, nm in enumerate(o["sec"]):
        if nm.startswith(".text"):
            out.append((nm, o["data"][si], tuple((off, t, norm(o, sy, add)) for off, t, sy, add in o["rel"].get(si, []))))
    return out


_SYMS = None


def orig_words(name):
    """Original words of a function from main.dol (symbols.txt address and size), or None."""
    global _SYMS
    if _SYMS is None:
        _SYMS = {}
        for ln in open(ROOT / "config/GFEE01/symbols.txt"):
            m = re.match(r"(\S+) = \.text:0x([0-9A-Fa-f]+); // type:function size:0x([0-9A-Fa-f]+)", ln)
            if m:
                _SYMS[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
    if name not in _SYMS:
        return None
    sys.path.insert(0, str(ROOT / "tools"))
    import dolread
    a, n = _SYMS[name]
    return dolread.rd(a, n)


def score(code, relocs, orig):
    """Words of code that line up with the original (difflib on words with relocated fields
    masked; register fields kept), out of the longer of the two."""
    import difflib
    rw = {off // 4 for off, t, _ in relocs}

    def words(c, masked):
        out = []
        for i in range(len(c) // 4):
            w = int.from_bytes(c[4 * i:4 * i + 4], "big")
            if i in masked:
                w &= 0xFC000003 if (w >> 26) == 18 else 0xFFFF0000
            out.append(w)
        return out
    x = words(code, rw)
    y = words(orig, rw)
    sm = difflib.SequenceMatcher(None, x, y, autojunk=False)
    return sum(m.size for m in sm.get_matching_blocks()), max(len(x), len(y))


def report(p):
    out = {}
    for u in json.load(open(p))["units"]:
        for f in u.get("functions", []):
            out[(u["name"], f["name"])] = f.get("fuzzy_match_percent", 0)
    return out


def equiv_now():
    sys.path.insert(0, str(ROOT / "tools"))
    from c_coverage import equiv_list
    return set(equiv_list())


def main():
    cmd, d = sys.argv[1], Path(sys.argv[2])
    if cmd == "save":
        if d.exists():
            shutil.rmtree(d)
        for p in (BUILD / "src").rglob("*.o"):
            q = d / "src" / p.relative_to(BUILD / "src")
            q.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(p, q)
        shutil.copy2(BUILD / "report.json", d / "report.json")
        return
    old_r, new_r = report(d / "report.json"), report(BUILD / "report.json")
    eq = equiv_now()
    if "--accept" in sys.argv:
        eq |= set(sys.argv[sys.argv.index("--accept") + 1].split(","))
    byname_old = {}
    for (u, f), v in old_r.items():
        byname_old.setdefault(u.split("/", 1)[1], {})[f] = v
    bad = 0
    changed = 0
    improved = []
    for p in sorted((d / "src").rglob("*.o")):
        rel = p.relative_to(d / "src")
        q = BUILD / "src" / rel
        if not q.exists():
            print("MISSING", rel)
            bad += 1
            continue
        if p.read_bytes() == q.read_bytes():
            continue
        a, b = load(p), load(q)
        if text_sig(a) == text_sig(b):
            continue
        changed += 1
        unit = str(rel.with_suffix(""))
        scores = byname_old.get(unit, {})
        fa, fb = funcs(a), funcs(b)
        for n in sorted(set(fa) | set(fb)):
            if fa.get(n) == fb.get(n):
                continue
            if n not in fa or n not in fb:
                print("SYMBOL", rel, n, "added" if n in fb else "removed")
                bad += 1
                continue
            sc = scores.get(n)
            if sc == 100:
                print("EXACT CHANGED", rel, n)
                bad += 1
            else:
                o = orig_words(n)
                if o is None:
                    print("NONMATCH CHANGED", rel, n, "baseline score", sc, "(no original)")
                    continue
                so, sn = score(*fa[n], o), score(*fb[n], o)
                verdict = "same" if so[0] * sn[1] == sn[0] * so[1] else ("better" if sn[0] * so[1] > so[0] * sn[1] else "WORSE")
                print("NONMATCH CHANGED %s %s report %s words %d/%d -> %d/%d %s" % (rel, n, sc, so[0], so[1], sn[0], sn[1], verdict))
                if verdict == "WORSE":
                    if n in eq:
                        print("  (equiv, accepted)")
                    else:
                        bad += 1
    for k, v in old_r.items():
        nv = new_r.get(k)
        if nv is None:
            print("REPORT MISSING", *k)
            bad += 1
        elif nv < v:
            if k[1] in eq:
                print("REPORT DROP", *k, v, "->", nv, "(equiv, accepted)")
            else:
                print("REPORT DROP", *k, v, "->", nv)
                bad += 1
        elif nv > v:
            improved.append((k, v, nv))
    for k, v, nv in improved:
        print("REPORT IMPROVED", *k, v, "->", nv)
    print("objects with changed .text:", changed, " violations:", bad, " improved:", len(improved))
    sys.exit(1 if bad else 0)


main()
