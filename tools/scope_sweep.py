#!/usr/bin/env python3
"""Move top-level local declarations into the innermost block that holds all their uses.

  tools/scope_sweep.py [-j N] [FN ...]

m2c declares every local at the top of the function; the original often declared them in the
block that uses them, and MWCC's register colouring follows the scopes. For each name
declared without an initialiser at the start of the body (tools/decl_sweep.py's parser) whose
uses all sit inside one nested `{ ... }` block, the declaration moves to the start of that
block; each single move is tried, then all of them together. A variant must pass classdiff
(exact, or the same class with fewer words); it goes to build/match/scope_sweep/<fn>/.
"""
import sys, os, re, tempfile, concurrent.futures
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
import eqperm  # noqa: E402
import classdiff  # noqa: E402
import fnrows  # noqa: E402
DRAFTS = "--drafts" in sys.argv  # drafts of build/c_coverage.json, scored by objdiff fuzzy
if DRAFTS:
    fnrows.use_fuzzy(eqperm)
import decl_sweep  # noqa: E402


def blocks(s):
    """list of (open, close) indices of every brace block in s (strings/comments ignored roughly)."""
    st, out = [], []
    i = 0
    while i < len(s):
        c = s[i]
        if s.startswith("//", i):
            j = s.find("\n", i); i = len(s) if j < 0 else j; continue
        if s.startswith("/*", i):
            j = s.find("*/", i); i = len(s) if j < 0 else j + 2; continue
        if c in "\"'":
            j = i + 1
            while j < len(s) and s[j] != c:
                j += 2 if s[j] == "\\" else 1
            i = j + 1; continue
        if c == "{":
            st.append(i)
        elif c == "}" and st:
            out.append((st.pop(), i))
        i += 1
    return out


def name_of(d):
    return re.search(r"[A-Za-z_]\w*", d).group(0)


def variants(t, fn):
    df = eqperm.find_def(t, fn)
    if not df:
        return
    a, b = df
    body = t[a:b]
    try:
        pre, order, rest = decl_sweep.parse(body)
    except Exception:
        return
    decls = [(i, x) for i, (k, x) in enumerate(order) if k == "decl"]
    if not decls:
        return
    bl = blocks(rest)
    moves = []
    for i, (ind, ty, d) in decls:
        n = name_of(d)
        uses = [m.start() for m in re.finditer(r"(?<![\w.>])%s\b" % re.escape(n), rest)]
        if not uses:
            continue
        inner = [(o, c) for (o, c) in bl if all(o < u < c for u in uses)]
        if not inner:
            continue
        o, c = max(inner, key=lambda x: x[0])
        # a block that is the body of a loop runs the declaration per iteration: same for C
        moves.append((i, n, ty, d, o))
    head_len = len(body) - len(rest)

    def drop_decl(text, ty, d):
        """remove declarator d of type ty from its line in the declaration block (text = head part)."""
        for m in re.finditer(r"^([ \t]*)" + re.escape(ty) + r"\s+([^;(){}=]+?);[ \t]*\n", text, re.M):
            parts = [x.strip() for x in m.group(2).split(",")]
            if d not in parts:
                continue
            parts.remove(d)
            if not parts:
                return text[:m.start()] + text[m.end():]
            return text[:m.start()] + "%s%s %s;\n" % (m.group(1), ty, ", ".join(parts)) + text[m.end():]
        return None

    def build(sel):
        head, r = body[:head_len], rest
        for (i, n, ty, d, o) in sorted(sel, key=lambda m: -m[4]):
            nl = r.find("\n", o)
            nxt = r[nl + 1:nl + 200] if nl >= 0 else ""
            ind = re.match(r"[ \t]*", nxt).group(0)
            r = r[:o + 1] + "\n%s%s %s;" % (ind, ty, d) + r[o + 1:]
        for (i, n, ty, d, o) in sel:
            head = drop_decl(head, ty, d)
            if head is None:
                return None
        return t[:a] + head + r + t[b:]
    for m in moves:
        v = build([m])
        if v:
            yield "%s -> block@%d" % (m[1], m[4]), v
    if len(moves) > 1:
        v = build(moves)
        if v:
            yield "all %d" % len(moves), v


def work(job):
    fn, cls, w, src = job
    try:
        t = open(src).read()
    except Exception:
        return []
    vs = list(variants(t, fn))
    if not vs:
        return []
    out = []
    os.makedirs("build/tmp", exist_ok=True)
    with tempfile.TemporaryDirectory(dir="build/tmp") as td:
        cut = (lambda x: x) if DRAFTS else (lambda x: x[:eqperm.find_def(x, fn)[1]] + "\n")
        s0 = eqperm.score_fns(eqperm.compile_text(src, cut(t), td), fn)
        for k, (desc, new) in enumerate(vs):
            s1 = eqperm.score_fns(eqperm.compile_text(src, cut(new), td), fn)
            res = "%s %s %s: %s; score %s -> %s" % (fn, cls, w, desc, s0, s1)
            if s1 < s0:
                dd = os.path.join(ROOT, ("build/match/draft_scope" if DRAFTS else "build/match/scope_sweep"), fn)
                os.makedirs(dd, exist_ok=True)
                p = os.path.join(dd, "%d_%s" % (k, os.path.basename(src)))
                open(p, "w").write(new)
                try:
                    ok, lines = classdiff.compare(src, p, fn)
                except Exception:
                    ok, lines = False, ["compile failed"]
                ok = bool(ok) and (fnrows.better if DRAFTS else decl_sweep.better)(lines, fn)
                res += " " + ("OK" if ok else "BAD") + " " + " ; ".join(lines) + " FILE " + p
            out.append(res)
    return out


if __name__ == "__main__":
    args = sys.argv[1:]
    jn = 8
    if "-j" in args:
        k = args.index("-j"); jn = int(args[k + 1]); del args[k:k + 2]
    only = set(x for x in args if not x.startswith("--"))
    jobs = []
    for fn, cls, w, sz, src in fnrows.rows():
        if cls == "unplaced" or "/wip/" in src:
            continue
        if only and fn not in only:
            continue
        jobs.append((fn, cls, w, src))
    with concurrent.futures.ProcessPoolExecutor(jn) as ex:
        for out in ex.map(work, jobs):
            for r in out:
                print(r, flush=True)
