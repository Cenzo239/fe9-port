#!/usr/bin/env python3
"""Mechanical clean-ups of m2c wip drafts, kept only when they don't make the
code worse (check_regs class and draft_triage distance).

Transforms:
  argcopy   `var = argN;` copies at the top of the function are folded into the
            parameter itself (m2c introduces them when the parameter is
            reassigned; the copy changes register allocation: `mr.` vs
            `cmplwi` + `mr`).

Usage: tools/wip_transform.py [--only argcopy] FILE... [-j N] [--dry]
"""
import argparse
import concurrent.futures
import os
import re
import shlex
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_regs  # noqa: E402
import draft_triage  # noqa: E402
from pragma_search import RANK  # noqa: E402

ROOT = draft_triage.ROOT


def argcopy(code):
    """Fold `var = argN;` copies into the parameter when argN isn't used again."""
    out = code
    for m in re.finditer(r"^    (var_\w+) = (arg\d+);\n", code, re.M):
        var, arg = m.group(1), m.group(2)
        if re.search(r"\b%s\b" % arg, out[out.index(m.group(0)) + len(m.group(0)):]):
            continue
        dm = re.search(r"^    ([^;\n=]*?)\b%s;\n" % re.escape(var), out, re.M)
        sm = None
        for sm in re.finditer(r"^\w[^\n;]*?\b\w+\(([^)]*)\) \{$", out[:out.index(m.group(0))], re.M):
            pass
        if not dm or not sm:
            continue
        params = [x.strip() for x in sm.group(1).split(",")]
        idx = [i for i, x in enumerate(params) if re.search(r"\b%s$" % arg, x)]
        if len(idx) != 1:
            continue
        vtype = dm.group(1).strip()
        params[idx[0]] = f"{vtype} {arg}" if not vtype.endswith("*") else f"{vtype}{arg}"
        sig = sm.group(0).replace("(" + sm.group(1) + ")", "(" + ", ".join(params) + ")")
        new = out.replace(m.group(0), "", 1).replace(dm.group(0), "", 1).replace(sm.group(0), sig, 1)
        new = re.sub(r"\b%s\b" % re.escape(var), arg, new)
        out = new
    return out


def _block_end(code, i):
    """Index of the `}` matching the `{` at code[i]."""
    depth = 0
    for j in range(i, len(code)):
        if code[j] == "{":
            depth += 1
        elif code[j] == "}":
            depth -= 1
            if depth == 0:
                return j
    return None


def gotoloop(code):
    """`loop_N:\n if (c) { body; goto loop_N; }` -> `while (c) { body }` when the
    label has no other use."""
    while True:
        changed = False
        for m in re.finditer(r"^ *(loop_\d+):\n( *)if \((.*)\) \{\n", code, re.M):
            label, ind, cond = m.group(1), m.group(2), m.group(3)
            if len(re.findall(r"\b%s\b" % label, code)) != 2:
                continue
            ob = m.end() - 2
            cb = _block_end(code, ob)
            if cb is None:
                continue
            body = code[m.end():cb]
            tail = "%s    goto %s;\n%s" % (ind, label, ind)
            if not body.endswith(tail) and not (body + ind).endswith(tail):
                continue
            body = body[:len(body) - len(tail)] if body.endswith(tail) else body[:len(body) - len(tail) + len(ind)]
            if body.endswith(ind) is False and not body.endswith("\n"):
                continue
            new = "%swhile (%s) {\n%s%s}" % (ind, cond, body if body.endswith("\n") else body + "\n", ind)
            code = code[:m.start()] + new + code[cb + 1:]
            changed = True
            break
        if not changed:
            return code


TRANSFORMS = {"argcopy": argcopy, "gotoloop": gotoloop}


def score(path):
    res = check_regs.check_file(path, f"-i {shlex.quote(os.path.dirname(path))}")
    if res is None:
        return None
    tri = draft_triage.triage(path)[1] or {}
    s = {}
    for name, (cls, _diff, _size) in res.items():
        t = tri.get(name)
        s[name] = (RANK.get(cls, 9), (t[0] + t[1]) if t else 999, cls)
    return s


def worse(a, b):
    """b worse than a for any function?"""
    for name, (ra, da, _) in a.items():
        rb, db, _ = b.get(name, (99, 999, None))
        if (rb, db) > (ra, da):
            return True
    return False


def run(path, names, dry):
    code = open(path).read()
    new = code
    for n in names:
        new = TRANSFORMS[n](new)
    if new == code:
        return path, None
    before = score(path)
    tmp = os.path.join(os.path.dirname(path), ".wt_" + os.path.basename(path))
    open(tmp, "w").write(new)
    try:
        after = score(tmp)
    finally:
        os.remove(tmp)
    if before is None or after is None or worse(before, after):
        return path, ("rejected", before, after)
    if not dry:
        open(path, "w").write(new)
    return path, ("applied", before, after)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("files", nargs="+")
    ap.add_argument("--only", default=",".join(TRANSFORMS))
    ap.add_argument("-j", type=int, default=8)
    ap.add_argument("--dry", action="store_true")
    a = ap.parse_args()
    os.chdir(ROOT)
    draft_triage.asm_index()
    names = a.only.split(",")
    with concurrent.futures.ThreadPoolExecutor(a.j) as ex:
        for path, r in ex.map(lambda f: run(f, names, a.dry), a.files):
            if r is None:
                continue
            st, b, af = r
            ch = ""
            if b and af:
                ch = " ".join(f"{n}:{b[n][2]}->{af.get(n, (0, 0, '?'))[2]}({b[n][1]}->{af.get(n, (0, 999))[1]})"
                              for n in b)
            print(f"{st} {path} {ch}")


if __name__ == "__main__":
    main()
