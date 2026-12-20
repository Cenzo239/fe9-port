#!/usr/bin/env python3
"""Give callees inside equivalent functions the prototype of their exact definition.

  tools/sig_sweep.py [--apply] [FN ...]

For each equivalent function (docs/EQUIVALENT.tsv, wip files skipped) and each callee that has a
block-scope prototype in it, the callee's definition is looked up in its own unit (report.json);
when that function is 100 % there and the definition's parameter / return types differ from
the prototype, the prototype is replaced by the definition's signature (parameter names
dropped). Scored like arg_sweep.py (eqperm score before -> after, then classdiff OK/BAD);
--apply writes the OK ones that do not score worse. Drafts declare callees with m2c's guessed
types (u8 for s32 modes, s8 for s16 coordinates, void for results); a type that differs from
the real definition changes extension instructions and can move one instruction.
"""
import sys, os, re, json, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
import eqperm  # noqa: E402
import classdiff  # noqa: E402
import arity_check as ac  # noqa: E402

apply = "--apply" in sys.argv
only = set(x for x in sys.argv[1:] if not x.startswith("--"))
rep = json.load(open("build/GFEE01/report.json"))
unit_of = {}; pct = {}
for u in rep["units"]:
    n = u["name"].split("/", 1)[1]
    for f in u.get("functions", []):
        nm = f["name"]
        p = f.get("fuzzy_match_percent", 0)
        if p >= 100.0 and (nm not in pct or pct[nm] < 100):
            unit_of[nm] = n; pct[nm] = p
_src = {}
def unit_src(n):
    for ext in (".c", ".cpp", ".cp"):
        p = os.path.join("src", n + ext)
        if os.path.exists(p): return p
    return None
DEF = r"(?:^|\n)[ \t]*(?:extern\s+\"C\"\s+)?(?:static\s+)?(?:inline\s+)?([A-Za-z_][\w \t\*]*?)\b%s\s*\(([^;{}()]*)\)\s*\{"
def norm_param(p):
    p = " ".join(p.split())
    p = re.sub(r"\s*\*\s*", " *", p)
    # drop the name
    m = re.match(r"^(.*?[\s\*])([A-Za-z_]\w*)$", p)
    if m and m.group(1).strip() not in ("", "struct", "const", "unsigned", "signed"):
        p = m.group(1)
    return " ".join(p.replace("*", " * ").split()).replace(" *", "*").strip()
def sig(fn):
    if fn not in unit_of: return None
    s = unit_src(unit_of[fn])
    if not s: return None
    if s not in _src: _src[s] = open(s).read()
    m = re.search(DEF % re.escape(fn), _src[s])
    if not m: return None
    ret = " ".join(m.group(1).replace('extern "C"', "").split())
    ps = [norm_param(p) for p in ac.split(m.group(2))]
    if ps == ["void"]: ps = []
    if any("..." in p or "(" in p for p in ps): return None
    return ret, ps
BASIC = re.compile(r"^(const )?(volatile )?(unsigned |signed )?(s8|u8|s16|u16|s32|u32|s64|u64|f32|f64|int|char|short|long|float|double|void|BOOL|bool)(\*+)?$")
INT = re.compile(r"^(unsigned |signed )?(s8|u8|s16|u16|s32|u32|int|char|short|long|BOOL|bool)$")
def basic(t): return bool(BASIC.match(t.replace(" ", " ").strip()))

FILE = "--file" in sys.argv
PROTO = r"(\n[ \t]*(?:extern\s+(?:\"C\"\s+)?)?)([A-Za-z_][\w \t\*]*?)\b(%s)\s*\(([^;{}()]*)\)\s*;"

def candidates(t, a, b):
    """(callee, list of (start2, end, group2, group4) prototype spans in t) to rewrite."""
    body = t[a:b]
    out = []
    if not FILE:
        for m in re.finditer(PROTO % r"fn_[0-9A-F]{8}", body):
            out.append((m.group(3), [(a + m.start(2), a + m.end(), m.group(2), m.group(4))]))
        return out
    blk = set(m.group(3) for m in re.finditer(PROTO % r"fn_[0-9A-F]{8}", body))
    used = set(re.findall(r"\b(fn_[0-9A-F]{8})\s*\(", body[body.find("{"):]))
    for callee in sorted(used - blk):
        if re.search(DEF % re.escape(callee), t): continue  # defined in this unit
        spans = [(m.start(2), m.end(), m.group(2), m.group(4)) for m in re.finditer(PROTO % re.escape(callee), t)]
        # only file-scope ones (line starts at column 0)
        spans = [s for s in spans if t[t.rfind("\n", 0, s[0]) + 1:s[0]].strip() in ("", "extern", 'extern "C"')]
        if spans and spans[0][0] < a: out.append((callee, spans))
    return out

for l in open("docs/EQUIVALENT.tsv"):
    if l.startswith("#"): continue
    fn, cls, w, sz, src = l.rstrip("\n").split("\t")
    if cls == "unplaced" or "/wip/" in src: continue
    if only and fn not in only: continue
    try: t = open(src).read()
    except Exception: continue
    d = eqperm.find_def(t, fn)
    if not d: continue
    a, b = d
    if os.environ.get("SS_DEBUG"): print(fn, candidates(t, a, b))
    for callee, spans in candidates(t, a, b):
        s = sig(callee)
        if not s: continue
        ret, ps = s
        g2, g4 = spans[0][2], spans[0][3]
        cur = [norm_param(p) for p in ac.split(g4)]
        if cur == ["void"]: cur = []
        cret = " ".join(g2.split())
        if len(cur) != len(ps): continue
        isint = lambda x: bool(INT.match(x.strip()))
        nps = [p if (isint(p) and isint(c)) else c for p, c in zip(ps, cur)]
        nret = ret if (isint(ret) and isint(cret)) else cret
        if [x.replace(" ", "") for x in cur] == [x.replace(" ", "") for x in nps] and cret.replace(" ", "") == nret.replace(" ", ""):
            continue
        newproto = "%s %s(%s);" % (nret, callee, ", ".join(nps) or "void")
        new = t
        for s0_, e_, _, _ in sorted(spans, reverse=True):
            new = new[:s0_] + newproto + new[e_:]
        with tempfile.TemporaryDirectory(dir="build/tmp") as td:
            s0 = eqperm.score_fns(eqperm.compile_text(src, t, td), fn)
            s1 = eqperm.score_fns(eqperm.compile_text(src, new, td), fn)
        res = "%s %s %s: %s %s(%s) -> %s [%d]; score %s -> %s" % (fn, cls, w, cret, callee, ", ".join(cur), newproto, len(spans), s0, s1)
        if s1 <= s0 and s1 < 9999:
            dd = os.path.join(ROOT, "build/match/sig_sweep", fn)
            os.makedirs(dd, exist_ok=True); p = os.path.join(dd, os.path.basename(src)); open(p, "w").write(new)
            try:
                ok, lines = classdiff.compare(src, p, fn)
            except Exception:
                ok, lines = False, ["compile failed"]
            res += " " + ("OK" if ok else "BAD") + " " + " ; ".join(lines)
            if ok and apply:
                open(src, "w").write(new); t = new; res += " APPLIED"
                d = eqperm.find_def(t, fn); a, b = d
        print(res, flush=True)
