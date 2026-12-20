#!/usr/bin/env python3
"""Cut a fepor unit into segments so its matching functions can be linked.

A fepor unit usually spans many functions, some of which don't match yet, so
the unit as a whole can't be linked. This tool splits the unit's .text range
into segments: runs of functions that match 100% and only reference external
symbols (no compiler-generated data such as float constants, string literals or
switch tables, no calls to static functions) become their own units; the
remaining runs become NonMatching units. Each segment gets a source file with
every top-level declaration of the original file (in the original order, so
pragmas keep working) plus its own function definitions; the functions of other
segments are reduced to prototypes.

Needs a current build (object + report.json). Without --apply it only prints
the plan. With --apply it writes the segment sources, splits.txt and
configure.py entries (all NonMatching; use tools/try_link.sh on the printed
safe units afterwards).

usage: tools/carve.py [--apply] [--min N] unit...   (unit = e.g. text_801F196C)
"""
import json
import re
import sys

exec(open("tools/resolve_externs.py").read().split("\ndef main")[0])

APPLY = "--apply" in sys.argv
SDATA2 = "--sdata2" in sys.argv
SINGLE = "--single" in sys.argv  # one segment per function
HOIST = "// hoisted\n"
ALT = None
MIN = 0
args = []
it = iter(sys.argv[1:])
for a in it:
    if a in ("--apply", "--sdata2", "--single"):
        continue
    if a == "--alt":
        ALT = next(it)
        continue
    if a == "--min":
        MIN = int(next(it))
        continue
    args.append(a)

SRC = "src/fepor/auto"


def chunks(text):
    """Split C source into top-level chunks: (kind, text, name)."""
    out = []
    i, n = 0, len(text)
    start = 0
    depth = 0
    externc = 0
    first_brace = None

    def flush(end, kind=None):
        nonlocal start, first_brace
        t = text[start:end]
        if not t.strip() and out:
            out[-1] = (out[-1][0], out[-1][1] + t, out[-1][2])
        elif t.strip():
            name = None
            if kind is None:
                kind = "decl"
                if first_brace is not None:
                    head = text[start:first_brace]
                    hs = re.sub(r"//.*|/\*.*?\*/", "", head, flags=re.S)
                    if "(" in hs and "=" not in hs and not re.match(r"\s*(typedef|struct|union|enum|class)\b", hs):
                        m = re.search(r"([A-Za-z_]\w*)\s*\(", hs)
                        # skip a leading return type made of a function pointer etc.
                        if m:
                            kind = "func"
                            name = m.group(1)
            out.append((kind, t, name))
        start = end
        first_brace = None

    at_line_start = True
    while i < n:
        c = text[i]
        if text.startswith("//", i):
            j = text.find("\n", i)
            i = n if j < 0 else j
            continue
        if text.startswith("/*", i):
            j = text.find("*/", i + 2)
            i = n if j < 0 else j + 2
            continue
        if c in "\"'":
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == "\\" else 1
            i = j + 1
            continue
        if c == "#" and (i == 0 or text[i - 1] == "\n"):
            j = i
            while True:
                k = text.find("\n", j)
                if k < 0:
                    k = n
                    break
                if text[k - 1] == "\\":
                    j = k + 1
                    continue
                break
            if depth == 0 and re.sub(r"//[^\n]*|/\*.*?\*/", "", text[start:i], flags=re.S).strip() == "":
                flush(i)
                flush(min(k + 1, n), "pp")
            i = min(k + 1, n)
            continue
        if depth == 0 and c == "e":
            m = re.compile(r'extern\s+"C"\s*\{').match(text, i)
            if m and text[start:i].strip() == "":
                flush(m.end(), "pp")
                externc += 1
                i = m.end()
                continue
        if c == "{":
            if depth == 0 and first_brace is None:
                first_brace = i
            depth += 1
        elif c == "}":
            if depth == 0 and externc:
                flush(i)
                externc -= 1
                flush(i + 1, "pp")
                i += 1
                continue
            depth -= 1
            if depth == 0:
                head = text[start:first_brace]
                hs = re.sub(r"//.*|/\*.*?\*/", "", head, flags=re.S)
                if ("(" in hs and "=" not in hs and not re.match(r"\s*(typedef|struct|union|enum|class)\b", hs)) or not hs.strip():
                    # function definition ends here; take the rest of the line
                    j = i + 1
                    flush(j)
                    i = j
                    continue
        elif c == ";" and depth == 0:
            flush(i + 1)
        i += 1
    flush(n)
    # K&R definitions: "f(a, b) T a; T b; { ... }" arrive as several chunks
    res = []
    for kind, t, name in out:
        if kind == "decl" and t.lstrip().startswith("{"):
            for back in range(1, 8):
                if len(res) < back or res[-back][0] != "decl":
                    break
                m = re.search(r"(?:^|\n)[^\n;]*?\b(\w+)\s*\(([\w\s,]*)\)\s*\n", res[-back][1])
                if m:
                    merged = "".join(x[1] for x in res[-back:]) + t
                    del res[-back:]
                    kind, t, name = "func", merged, m.group(1)
                    break
        res.append((kind, t, name))
    return res


LOCAL_DECL = re.compile(
    r"^[ \t]*((?:extern\s+)?(?:const\s+)?(?:(?:unsigned|signed|struct)\s+)?([A-Za-z_]\w*)[\s\*]+([A-Za-z_]\w*)\s*\((?:[^;{}()]|\([^()]*\))*\)\s*;)",
    re.M,
)


import functools


@functools.lru_cache(maxsize=None)
def prototype(t):
    head = t[: t.index("{")]
    head = re.sub(r"\bstatic\b|\binline\b|\b__inline\b", "", head)
    if ";" in re.sub(r"//.*|/\*.*?\*/", "", head, flags=re.S):
        # K&R definition: declare without parameters
        m = re.search(r"(?:^|\n)([^\n;]*?)\b(\w+)\s*\(([\w\s,]*)\)\s*\n", head)
        head = (m.group(1).strip() or "int") + " " + m.group(2) + "()"
    out = head.rstrip() + ";\n"
    # block-scope function declarations stay visible to later functions in
    # MWCC's C mode; return them so needed ones can be kept at file scope
    body = t[t.index("{") + 1 :]
    hoist = []
    for m in LOCAL_DECL.finditer(body):
        if m.group(2) in ("return", "else", "goto", "case", "do", "sizeof"):
            continue
        params = m.group(1)[m.group(1).index("(") + 1 : m.group(1).rindex(")")]
        if not re.match(r"\s*(void)?\s*$", params) and not re.search(
            r"\*|\.\.\.|\b(const|[us](8|16|32|64)|f32|f64|int|char|long|short|float|double|unsigned|signed|struct|bool|BOOL|M2C_UNK)\b", params
        ):
            continue  # an object constructed with arguments, not a function
        hoist.append((m.group(3), m.group(1)))
    # pragmas inside the body still change the state for later code
    for m in re.finditer(r"^[ \t]*#[ \t]*pragma\b.*$", body, re.M):
        out += m.group(0).strip() + "\n"
    return out, tuple(hoist)


DATA_DEF = re.compile(
    r"^(\s*(?:/\*.*?\*/\s*|//[^\n]*\n\s*)*)(?:__declspec\([^)]*\)\s*)?(?:static\s+)?((?:const\s+|volatile\s+)*(?:(?:unsigned|signed|struct|union|enum)\s+)?[A-Za-z_]\w*(?:\s+const)?[\s\*]+)([A-Za-z_]\w*)\s*((?:\[[^\]]*\])*)\s*(?:=[^;]*)?;(\s*)$",
    re.S,
)


def externize(t):
    """Turn a file-scope data definition into an extern declaration, so a
    linked segment doesn't emit data that belongs elsewhere."""
    m = DATA_DEF.match(t)
    if not m or m.group(2).split()[0] in ("extern", "typedef", "return"):
        return t
    u = re.sub(r"__declspec\([^)]*\)", "", t)
    if "(" in u[: u.find("=")] if "=" in u else "(" in u:
        return t
    return f"{m.group(1)}extern {m.group(2)}{m.group(3)}{m.group(4)};{m.group(5)}"


def load_report():
    r = json.load(open(f"build/{VERSION}/report.json"))
    out = {}
    for u in r["units"]:
        out[u["name"].split("/")[-1]] = {f["name"]: f.get("fuzzy_match_percent", 0) for f in u.get("functions", [])}
    return out


def find_split(lines, unit):
    for i, l in enumerate(lines):
        if re.match(rf"fepor/auto/{unit}\.(c|cpp):", l):
            j = i + 1
            secs = {}
            while j < len(lines) and lines[j].strip():
                m = re.match(r"\s+(\S+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", lines[j])
                secs[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
                j += 1
            return i, j, secs
    return None


def main():
    report = load_report()
    syms = load_symbols()
    addr_of = {n: a for n, s, a in syms if s == ".text"}
    lines = open(SPLITS).read().split("\n")
    cfg = open("configure.py").read()
    safe_units = []
    for unit in args:
        ext = "cpp" if os.path.exists(f"{SRC}/{unit}.cpp") else "c"
        sp = find_split(lines, unit)
        if not sp or list(sp[2]) != [".text"]:
            print(f"{unit}: skipped (not a .text-only split)")
            continue
        lo, hi = sp[2][".text"]
        names, osyms, rels = read_elf(f"build/{VERSION}/src/fepor/auto/{unit}.o")
        ti = names.index(".text")
        funcs = [(v, sz, n, info >> 4) for n, v, sz, info, sh in osyms if sh == ti and (info & 0xF) == 2]
        funcs.sort()
        rep = report.get(unit, {})
        info = {}
        for v, sz, n, bind in funcs:
            m = re.match(r"(\w+?)__F", n)
            if m:  # C++-mangled plain function
                n = m.group(1)
            a = addr_of.get(n)
            ok = rep.get(n, 0) == 100.0 and a is not None and lo <= a < hi
            why = "" if ok else "nomatch"
            for off, si, rt, add in rels.get(ti, []):
                if not (v <= off < v + sz) or not ok:
                    continue
                tn, tv, tsz, tinfo, tsh = osyms[si]
                if tsh == 0:
                    continue
                if tsh == ti:
                    if tn == n or (tinfo >> 4) == 1:
                        continue
                    ok, why = False, f"static call {tn}"
                elif tsh < len(names) and names[tsh] == ".sdata2" and SDATA2:
                    ok, why = "sd2", ""  # may link with its .sdata2 range (tools/sdata2_fit.py)
                elif tsh >= len(names) or names[tsh] != ".text":
                    ok, why = False, f"local data {names[tsh] if tsh < len(names) else tsh}"
            info[n] = (a, sz, ok, why)
        dolfuncs = sorted((a, n) for n, (a, sz, ok, why) in info.items() if a is not None and lo <= a < hi)
        if not dolfuncs or dolfuncs[0][0] != lo:
            print(f"{unit}: first function not at unit start; skipped")
            continue
        segs = []  # [start, safe, [names]]
        for a, n in dolfuncs:
            ok = info[n][2]
            if segs and segs[-1][1] == ok and not SINGLE:
                segs[-1][2].append(n)
            else:
                segs.append([a, ok, [n]])
        # merge tiny safe runs back if below MIN bytes
        merged = []
        for i, s in enumerate(segs):
            end = segs[i + 1][0] if i + 1 < len(segs) else hi
            if s[1] and end - s[0] < MIN:
                s[1] = False
            if merged and merged[-1][1] == s[1] and not SINGLE:
                merged[-1][2] += s[2]
            else:
                merged.append(s)
        segs = merged
        nsafe = sum(1 for s in segs if s[1])
        tot = sum((segs[i + 1][0] if i + 1 < len(segs) else hi) - s[0] for i, s in enumerate(segs) if s[1])
        print(f"{unit}: {len(dolfuncs)} functions, {len(segs)} segments, {nsafe} linkable ({tot:#x} bytes)")
        for n, (a, sz, ok, why) in sorted(info.items(), key=lambda x: x[1][0] or 0):
            if why and why != "nomatch":
                print(f"    {n}: {why}")
        if not APPLY or nsafe == 0 or len(segs) == 1 and segs[0][1] is False:
            continue
        if len(segs) == 1:
            safe_units.append(f"fepor/auto/{unit}")
            continue
        text = open(f"{SRC}/{unit}.{ext}", encoding="latin1").read()
        ch = chunks(text)
        if "".join(t for k, t, nm in ch).strip() != text.strip():
            print(f"{unit}: chunking lost text; skipped")
            continue
        emitted = set(info)
        newsplit = []
        objlines = []
        m = re.search(rf'( *)Object\(NonMatching, "fepor/auto/{unit}\.{ext}"(.*?)\),\n', cfg)
        indent, kw = m.group(1), m.group(2)
        for i, (start, ok, fn) in enumerate(segs):
            end = segs[i + 1][0] if i + 1 < len(segs) else hi
            sname = f"text_{start:08X}"
            mine = set(fn)
            out = [f"// Segment {start:#010x}-{end:#010x} of fepor unit {unit} (tools/carve.py).\n"]
            kept = "".join(t for kind, t, name in ch if not (kind == "func" and name in emitted and name not in mine))
            words = set(re.findall(r"\w+", kept))
            declared = {m.group(3) for m in LOCAL_DECL.finditer(kept)} | {name for kind, t, name in ch if kind == "func"}
            # MWCC emits functions in definition order: put this segment's
            # definitions into DOL order (fepor files sometimes differ)
            queue = sorted((info[name][0], i) for i, (kind, t, name) in enumerate(ch) if kind == "func" and name in mine)
            queue = [ch[i][1] for a, i in queue]
            for kind, t, name in ch:
                if kind == "func" and name in mine:
                    out.append(queue.pop(0))
                elif kind == "func" and name in emitted and name not in mine:
                    p, hoist = prototype(t)
                    out.append(p)
                    for nm, d in hoist:
                        if nm not in declared and nm in words and not re.search(
                            rf"(?:\b(?!return\b|else\b|case\b)[A-Za-z_]\w*|\*|\"C\")[\s\*]*\s\**\b{nm}\s*\(", kept
                        ):
                            declared.add(nm)
                            # declared where the original function was, which may
                            # have been C while this point is C++
                            out.append(HOIST + "#pragma cplusplus off\n" + d + "\n#pragma cplusplus reset\n")
                elif kind == "decl" and ok:
                    out.append(externize(t))
                else:
                    out.append(t)
            if sname != unit and os.path.exists(f"{SRC}/{sname}.{ext}"):
                raise SystemExit(f"{sname} exists")
            open(f"{SRC}/{sname}.{ext}", "w", encoding="latin1").write("".join(out))
            if ALT:  # variant without the hoisted declarations
                os.makedirs(ALT, exist_ok=True)
                alt = re.sub(re.escape(HOIST) + r"#pragma cplusplus off\n.*?\n#pragma cplusplus reset\n", "", "".join(out), flags=re.S)
                open(f"{ALT}/{sname}.{ext}", "w", encoding="latin1").write(alt)
            newsplit += [f"fepor/auto/{sname}.{ext}:", f"\t.text       start:0x{start:08X} end:0x{end:08X}", ""]
            objlines.append(f'{indent}Object(NonMatching, "fepor/auto/{sname}.{ext}"{kw}),\n')
            if ok:
                safe_units.append(f"fepor/auto/{sname}")
        i0, j0, _ = sp
        lines[i0 : j0 + 1] = newsplit
        cfg = cfg.replace(m.group(0), "".join(objlines))
    if APPLY:
        open(SPLITS, "w").write("\n".join(lines))
        open("configure.py", "w").write(cfg)
        print("safe:", " ".join(safe_units))


import os

main()
