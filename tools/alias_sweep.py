#!/usr/bin/env python3
"""Drop locals that only copy a parameter (`self = arg0;`) in equivalent functions.

  tools/alias_sweep.py [--apply] [FN ...]

m2c drafts often start with `T *self; ... self = arg0;` (or `T *self = (T *)arg0;`) and never
use arg0 again. MWCC treats the copy as a separate variable: it can get another saved
register, and the colouring of the other locals shifts. For each
such pair the parameter is renamed to the local (its type becomes the local's type; the
prototypes of the function in the same file get the same parameter type), the declaration
and the copy are removed. Scored with eqperm, checked with classdiff (OK/BAD), --apply writes
the OK ones that do not score worse. Second shape: a local that only holds a global
(`p = lbl_X;`, never reassigned) is replaced by the global itself at every use ("index the
global, don't copy it", port-prep rounds 8/9).
"""
import sys, os, re, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
import eqperm  # noqa: E402
import classdiff  # noqa: E402
import arity_check as ac  # noqa: E402

apply = "--apply" in sys.argv
only = set(x for x in sys.argv[1:] if not x.startswith("--"))


def params(head):
    i = head.find("("); j = head.rfind(")")
    out = []
    for p in ac.split(head[i + 1:j]):
        m = re.match(r"^\s*(.*?)\b([A-Za-z_]\w*)\s*$", p.strip())
        if not m: out.append(None); continue
        out.append((m.group(1).strip(), m.group(2)))
    return out, i, j


def variants(t, fn):
    d = eqperm.find_def(t, fn)
    if not d: return
    a, b = d; s = t[a:b]
    k = s.find("{"); head, body = s[:k], s[k:]
    ps, i, j = params(head)
    names = [p[1] for p in ps if p]
    for idx, p in enumerate(ps):
        if not p: continue
        ptype, pname = p
        uses = len(re.findall(r"\b%s\b" % re.escape(pname), body))
        if uses != 1: continue
        # `[T] name = [(cast)] pname;`
        m = re.search(r"\n([ \t]*)(?:([A-Za-z_][\w \t\*]*?)\s*\b)?([A-Za-z_]\w*)\s*=\s*(\([^()]*\)\s*)?%s\s*;[ \t]*" % re.escape(pname), body)
        if not m: continue
        ltype, lname = m.group(2), m.group(3)
        if lname in names: continue
        nb = body[:m.start()] + body[m.end():]
        if not ltype or ltype.strip() in ("return",):
            dm = re.search(r"\n[ \t]*([A-Za-z_][\w \t\*]*?[\s\*])%s\s*;[ \t]*" % re.escape(lname), nb)
            if not dm: continue
            ltype = dm.group(1).strip()
            nb = nb[:dm.start()] + nb[dm.end():]
        ltype = " ".join(ltype.split())
        # same type, or pointer to pointer (an integer copy may convert)
        if ltype.replace(" ", "") != ptype.replace(" ", "") and not (ltype.endswith("*") and ptype.endswith("*")):
            continue
        if re.search(r"\b(static|register|volatile|const)\b", ltype) or "[" in ltype: continue
        # the local must not be assigned again
        if re.search(r"\b%s\s*(=[^=]|\+=|-=|\+\+|--)" % re.escape(lname), nb) or re.search(r"(\+\+|--)\s*%s\b" % re.escape(lname), nb):
            continue
        newp = "%s %s" % (ltype, lname) if not ltype.endswith("*") else "%s%s" % (ltype, lname)
        pl = ac.split(head[i + 1:j])
        pl[idx] = (" " if idx else "") + newp
        nh = head[:i + 1] + ",".join(pl) + head[j:]
        new = t[:a] + nh + nb + t[b:]
        # prototypes of fn in this file: same parameter position gets the local's type
        if ltype.replace(" ", "") != ptype.replace(" ", ""):
            out = []; pos = 0
            for pm in re.finditer(r"\b%s\s*\(([^;{}()]*)\)\s*;" % re.escape(fn), new):
                pp = ac.split(pm.group(1))
                if len(pp) != len(ps): continue
                q = pp[idx].strip()
                qm = re.match(r"^(.*?)\b([A-Za-z_]\w*)$", q)
                if qm and qm.group(1).strip() and not qm.group(1).strip().endswith(("struct", "unsigned", "signed")) and qm.group(2) not in ("void", "int", "char"):
                    pp[idx] = (" " if idx else "") + ltype + " " + qm.group(2)
                else:
                    pp[idx] = (" " if idx else "") + ltype
                out.append((pm.start(1), pm.end(1), ",".join(pp)))
            for s0, e0, rep in reversed(out):
                new = new[:s0] + rep + new[e0:]
        yield "%s -> %s %s" % (pname, ltype, lname), new
    # locals that only hold a global's address: `p = [(T)]lbl_X;` -> use `((T)lbl_X)` directly
    for m in re.finditer(r"\n[ \t]*(?:([A-Za-z_][\w \t\*]*?[\s\*]))?([A-Za-z_]\w*)\s*=\s*(\([^()]*\)\s*)?(&?\s*lbl_[0-9A-F]{8})\s*;[ \t]*", body):
        lname, glob = m.group(2), m.group(4).replace(" ", "")
        if lname in names: continue
        nb = body[:m.start()] + body[m.end():]
        ltype = m.group(1)
        if not ltype:
            dm = re.search(r"\n[ \t]*([A-Za-z_][\w \t\*]*?[\s\*])%s\s*;[ \t]*" % re.escape(lname), nb)
            if not dm: continue
            ltype = dm.group(1)
            nb = nb[:dm.start()] + nb[dm.end():]
        ltype = " ".join(ltype.split())
        if not ltype.endswith("*") or re.search(r"\b(static|register|volatile|const|extern|return)\b", ltype): continue
        if re.search(r"\b%s\s*(=[^=]|\+=|-=|\+\+|--)" % re.escape(lname), nb) or re.search(r"(\+\+|--)\s*%s\b" % re.escape(lname), nb) or re.search(r"&\s*%s\b" % re.escape(lname), nb):
            continue
        nb2 = re.sub(r"\b%s\b" % re.escape(lname), "((%s)%s)" % (ltype, glob), nb)
        yield "local %s = %s -> global" % (lname, glob), t[:a] + head + nb2 + t[b:]


for l in open("docs/EQUIVALENT.tsv"):
    if l.startswith("#"): continue
    fn, cls, w, sz, src = l.rstrip("\n").split("\t")
    if cls == "unplaced" or "/wip/" in src: continue
    if only and fn not in only: continue
    try: t = open(src).read()
    except Exception: continue
    for desc, new in list(variants(t, fn)):
        with tempfile.TemporaryDirectory(dir="build/tmp") as td:
            s0 = eqperm.score_fns(eqperm.compile_text(src, t, td), fn)
            s1 = eqperm.score_fns(eqperm.compile_text(src, new, td), fn)
        res = "%s %s %s: %s; score %s -> %s" % (fn, cls, w, desc, s0, s1)
        if s1 <= s0 and s1 < 9999:
            dd = os.path.join(ROOT, "build/match/alias_sweep", fn)
            os.makedirs(dd, exist_ok=True); p = os.path.join(dd, os.path.basename(src)); open(p, "w").write(new)
            try:
                ok, lines = classdiff.compare(src, p, fn)
            except Exception:
                ok, lines = False, ["compile failed"]
            # the function itself: exact, or the same class with fewer words
            mine = [x for x in lines if x.startswith(fn + " ")]
            if ok and mine and "'exact'" not in mine[0].split("->")[1]:
                m0 = re.findall(r"\('(\w+)', (\d+),", mine[0])
                if len(m0) == 2 and (m0[0][0] != m0[1][0] or int(m0[1][1]) > int(m0[0][1])):
                    ok = False
            res += " " + ("OK" if ok else "BAD") + " " + " ; ".join(lines)
            if ok and apply and s1 < s0:
                open(src, "w").write(new); t = new; res += " APPLIED"
        print(res, flush=True)
        if res.endswith("APPLIED"): break  # later variants were built from the old text
