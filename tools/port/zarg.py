"""zarg.py: host_tu pass "zarg" (docs/port/P3_STUBS.md, round 17).

m2c writes a call whose argument MWCC left in r3 without the argument: `f();` where the
definition of f takes parameters. On the console the callee reads r3 as it stands at the `bl`;
on the host it reads whatever x0 holds (round 15: fn_8019C1B0's callback got its own address as
the process). The value r3 holds comes from the MWCC asm (tools/port/abiscan.py r3_at_calls,
a walk back over the caller's control flow from the `bl`):

  entry   the caller's own first integer argument, untouched -> pass the caller's first
          integer-class parameter (skipped when the C body assigns it before the call)
  ret:X   the result of the call X just before -> the preceding statement `X(..);` is folded
          into the call (`f(X(..));`), or `V = X(..);` passes V

Only calls whose asm walk gives one answer on every path are rewritten; the others (`set:`
values, `ret:indirect`, results tested in a condition, ...) are written by hand in the sources
under `#if TARGET_PC`. An integer passed for a pointer parameter goes through fe9_parg (the
window pointer). The pass runs on the TU text before the first compile; the callee's `()` /
`(void)` declarations in the TU get the definition's parameters, and a folded function declared
`void` gets the definition's result type. HTU_NO_ZARG=1 disables the pass; host_tu check
writes what it did to build/port-host/tu/zarg.tsv; `python3 tools/port/zarg.py FILE..` lists
what it would do.
"""
import os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
CALL = re.compile(r"\b(fn_[0-9A-F]{8})\s*\(\s*\)")
FLOATW = re.compile(r"\b(f32|f64|float|double)\b")
PTYPES = {}   # the parameter types gpr_params saw (name -> type text) of the current caller
_A = None


def _abiscan():
    global _A
    if _A is None:
        import importlib.util as ilu
        sp = ilu.spec_from_file_location("abiscan", os.path.join(HERE, "abiscan.py"))
        _A = ilu.module_from_spec(sp)
        sp.loader.exec_module(_A)
    return _A


def split_top(s, sep=","):
    out, d, a = [], 0, 0
    for k, ch in enumerate(s):
        if ch in "([{":
            d += 1
        elif ch in ")]}":
            d -= 1
        elif ch == sep and d == 0:
            out.append(s[a:k])
            a = k + 1
    out.append(s[a:])
    return out


def body_end(m, b0):
    dep = 0
    for j in range(b0, len(m)):
        if m[j] == "{":
            dep += 1
        elif m[j] == "}":
            dep -= 1
            if dep == 0:
                return j
    return None


def gpr_params(params):
    """names of the caller's parameters in r3, r4, .. order (floats go to f1..; a struct by
    value is passed as its address: the list stops there) -> (names, why-it-stopped)"""
    ps = params.strip()
    if ps in ("", "void"):
        return [], "caller has no parameters"
    out = []
    for p in split_top(ps):
        p = p.strip()
        if p == "...":
            return out, "variadic"
        if re.search(r"\(\s*\*", p):
            mm = re.search(r"\(\s*\*\s*([A-Za-z_]\w*)\s*\)", p)
            if not mm:
                return out, "unnamed function pointer"
            out.append(mm.group(1))
            PTYPES[mm.group(1)] = "fnptr *"
            continue
        mm = re.match(r"(.*?)\b([A-Za-z_]\w*)\s*(\[[^\]]*\])?$", p)
        if not mm or not mm.group(1).strip():
            return out, "unnamed parameter"
        typ = mm.group(1) + (mm.group(3) or "")
        if "*" not in typ and "[" not in typ and FLOATW.search(typ):
            continue
        if "*" not in typ and "[" not in typ and "&" not in typ and not re.fullmatch(
                r"\s*(const\s+|volatile\s+|unsigned\s+|signed\s+)*(s8|u8|s16|u16|s32|u32|int|char|short|long|"
                r"BOOL|bool|size_t|uintptr_t|intptr_t|M2C_UNK|unsigned|signed|enum\s+\w+)(\s+(int|long))?\s*", typ):
            return out, "parameter %r is not a scalar or pointer" % typ.strip()
        out.append(mm.group(2))
        PTYPES[mm.group(2)] = typ
    return out, None


def reg_at_calls(fn, callee, reg):
    """abiscan.r3_at_calls for any argument register: what `reg` holds at each `bl callee`
    ('entry', 'ret:X' for r3 / 'call:X' (clobbered) for r4.., 'set:<insn>')"""
    A = _abiscan()
    if reg == "r3":
        return A.r3_at_calls(fn, callee)
    if A.r3_at_calls(fn, callee) is None:   # (loads the asm)
        return None
    ins, lab = A._ASM[fn]
    preds = {}
    for i, x in enumerate(ins):
        mm = re.match(r"(b\w*)\s+(?:cr\d,\s*)?(\.L_\w+|lbl_\w+)$", x)
        if mm and mm.group(1) not in ("bl", "bla") and lab.get(mm.group(2)) is not None:
            preds.setdefault(lab[mm.group(2)], []).append(i)
        if i + 1 < len(ins) and not re.match(r"(b|blr|bctr)(\s|$)", x):
            preds.setdefault(i + 1, []).append(i)
    out = []
    for ci, x in enumerate(ins):
        if not re.match(r"bl %s$" % callee, x):
            continue
        seen, st, defs = set(), [ci], set()
        while st:
            p = st.pop()
            if p == 0 and p != ci:
                defs.add("entry")
                continue
            for q in preds.get(p, []):
                if q in seen:
                    continue
                seen.add(q)
                y = ins[q]
                mm = re.match(r"bl\s+(\w+)", y)
                if mm:
                    defs.add("call:" + mm.group(1))
                elif y.startswith(("bctrl", "blrl")):
                    defs.add("call:indirect")
                elif re.match(r"[\w.]+\s+%s," % reg, y) and not A.NOWR.match(y):
                    defs.add("set:" + y)
                elif q == 0:
                    defs.add("entry")
                else:
                    st.append(q)
        out.append(sorted(defs))
    return out


def stmt_bounds(m, a, lo):
    """start of the statement holding position a (after the previous ; { } at depth 0 of
    parentheses), searching back to lo"""
    d = 0
    k = a - 1
    while k >= lo:
        ch = m[k]
        if ch == ")":
            d += 1
        elif ch == "(":
            if d == 0:
                return k + 1, True    # inside a condition / argument list
            d -= 1
        elif ch in ";{}" and d == 0:
            return k + 1, False
        k -= 1
    return lo, False


def plan(text, m, src, proto_of, def_variants, n_params, DEF_RX):
    """-> (edits, notes): edits (a, b, repl) on text; notes (kind, name, line, msg)"""
    edits, notes, rewritten, folded = [], [], {}, {}
    line = lambda pos: text[:pos].count("\n") + 1
    for d in DEF_RX.finditer(m):
        caller = d.group(2)
        if not re.match(r"fn_[0-9A-F]{8}$", caller):
            continue
        b0 = d.end() - 1
        b1 = body_end(m, b0)
        if b1 is None:
            continue
        body = m[b0:b1]
        for c in CALL.finditer(body):
            callee = c.group(1)
            if _is_decl(body, c.start()):
                continue
            pr = proto_of(callee)
            if pr:
                ps = pr[1]
            else:
                vs = def_variants(callee)
                if not vs or any(n_params(v[1]) == 0 for v in vs):
                    continue
                ps = min((v[1] for v in vs), key=n_params)
            if n_params(ps) == 0:
                continue
            cps = [x.strip() for x in ps.split(",") if x.strip() != "..."]
            pos = b0 + c.start()
            ln = line(pos)
            st0, inparen = stmt_bounds(body, c.start(), 0)
            # this call's ordinal among the `bl callee` of the asm
            real = [x.start() for x in re.finditer(r"\b%s\s*\(" % callee, body) if not _is_decl(body, x.start())]
            idx = real.index(c.start())

            def reg_value(i):
                r = reg_at_calls(caller, callee, "r%d" % (3 + i))
                if r is None:
                    return None, "no asm"
                sets = [tuple(x) for x in r]
                if len(set(sets)) == 1:
                    v = list(sets[0])
                elif len(real) == len(sets):
                    v = list(sets[idx])
                else:
                    return None, "%d calls in C, %d in asm, the values differ" % (len(real), len(sets))
                if len(v) != 1:
                    return None, "%s" % (v or "not found")
                return v[0], None

            PTYPES.clear()
            names, nwhy = gpr_params(d.group(3))
            before = body[:c.start()]

            def changed(nm):
                return re.search(r"(?<![\w.>])%s\s*(?:[-+*/%%&|^]|<<|>>)?=(?!=)|(?:\+\+|--)\s*%s\b|\b%s\s*(?:\+\+|--)|&\s*%s\b"
                                 % ((nm,) * 4), before)

            def entry_arg(i):
                if i >= len(names):
                    return None, "entry, but the caller's C parameters end at %d (%s)" % (len(names), nwhy)
                if changed(names[i]):
                    return None, "entry, %s changes before the call" % names[i]
                return names[i], None

            what, why = reg_value(0)
            if what is None:
                notes.append(("zarg-skip", callee, ln, "%s: r3 %s" % (caller, why)))
                continue
            args, dels, how = [], [], ""
            if what == "entry":
                a, why = entry_arg(0)
                if a is None:
                    notes.append(("zarg-skip", callee, ln, "%s: r3 %s" % (caller, why)))
                    continue
                args.append(a)
                how = "r3 = %s's first argument %s" % (caller, a)
            elif what.startswith("ret:") and what != "ret:indirect":
                x = what[4:]
                cur = body[st0:c.start()].strip()
                p0, inp = (stmt_bounds(body, st0 - 1, 0) if st0 > 0 and body[st0 - 1] == ";" else (None, None))
                prev = body[p0:st0 - 1] if p0 is not None else ""
                ps_ = prev.strip()
                mm = re.fullmatch(r"(?:([A-Za-z_]\w*)\s*=\s*(?:\([\w\s\*]+\)\s*)?)?(%s\s*\((.*)\))" % x, ps_, re.S)
                if inparen or cur not in ("", "return") and not re.fullmatch(r"[A-Za-z_]\w*\s*=", cur) or \
                        p0 is None or inp or not mm or not _balanced(mm.group(3)):
                    notes.append(("zarg-skip", callee, ln, "%s: r3 = %s(), not the statement just before" % (caller, x)))
                    continue
                if mm.group(1):
                    args.append(mm.group(1))
                    how = "r3 = %s() result, kept in %s" % (x, mm.group(1))
                else:
                    xr = proto_of(x)
                    if not xr or xr[0] == "void":
                        notes.append(("zarg-skip", callee, ln, "%s: r3 = %s(), %s" %
                                      (caller, x, "defined void" if xr else "no unique definition")))
                        continue
                    folded[x] = xr[0]
                    a0 = b0 + p0 + (len(prev) - len(prev.lstrip()))
                    dels.append((a0, b0 + st0, ""))
                    args.append(text[a0:a0 + len(ps_)])
                    how = "r3 = %s() result, folded" % x
            else:
                notes.append(("zarg-skip", callee, ln, "%s: r3 %s" % (caller, what)))
                continue
            # the further parameters: r4.. passed through from the caller's own arguments
            rest = ""
            if any(FLOATW.search(t) and "*" not in t for t in cps):
                rest = "; callee has float parameters, only r3 checked"
            else:
                for i in range(1, len(cps)):
                    v, why = reg_value(i)
                    if v == "entry":
                        a, why = entry_arg(i)
                        if a is not None:
                            args.append(a)
                            continue
                    rest = "; r%d.. not passed (%s)" % (3 + i, v if why is None else why)
                    break
            # an integer for a pointer parameter: the window pointer (fe9_parg, as the parg pass);
            # the caller's pointer parameters go as they are
            for i, a in enumerate(args):
                t = PTYPES.get(a, "")
                if "*" in cps[i] and not ("*" in t or "[" in t):
                    args[i] = "fe9_parg(%s).p" % a
            k = b0 + c.end() - 1
            edits.extend(dels)
            edits.append((k, k, ", ".join(args)))
            rewritten[callee] = ps
            notes.append(("zarg" if not rest else "zarg-part", callee, ln, "%s: %s%s -> (%s)" %
                          (caller, how, rest, ", ".join(args))))
    # declarations in the TU: `()` / `(void)` ones of a rewritten callee get the definition's
    # parameters; a folded call's function declared `void` gets the definition's result type
    for nm, ps in list(rewritten.items()) + [(x, None) for x in folded]:
        for dm in DECL(nm).finditer(m):
            if dm.group(2) in ("return", "else", "case", "goto", "do"):
                continue
            if ps is not None and dm.group(4).strip() in ("", "void"):
                edits.append((dm.start(4), dm.end(4), ps))
            if ps is None and dm.group(2) == "void" and "*" not in dm.group(3):
                edits.append((dm.start(2), dm.end(3), folded[nm] + ("" if folded[nm].endswith("*") else " ")))
    return edits, notes


def DECL(nm):
    return re.compile(r"(?:(?<=[;{}])|^)(\s*(?:extern\s+\"[ C]*\"\s+)?(?:static\s+)?)((?:const\s+|struct\s+|unsigned\s+|"
                      r"signed\s+)*[A-Za-z_]\w*)(\s*\**\s*)\b%s\s*\(([^;{}()]*)\)\s*;" % nm, re.M)


def _is_decl(body, k):
    st0, inparen = stmt_bounds(body, k, 0)
    pre = body[st0:k]
    return not inparen and bool(re.fullmatch(r"\s*(extern\s+|static\s+)?(const\s+)?(struct\s+|unsigned\s+|signed\s+)?"
                                             r"[A-Za-z_]\w*(\s*\*+\s*|\s+)", pre)) and \
        pre.strip() not in ("return", "else", "do")


def _balanced(s):
    d = 0
    for ch in s:
        d += ch == "("
        d -= ch == ")"
        if d < 0:
            return False
    return d == 0


def live_text(text, pc_view):
    """text with the lines the host compiler does not see (`#if !TARGET_PC`, `#else` of
    `#if TARGET_PC`) blanked, positions kept"""
    v = pc_view(text).split("\n")
    out = []
    for o, n in zip(text.split("\n"), v):
        out.append(o if n or not o.strip() else (" " * len(o)))
    return "\n".join(out)


def apply(lines, src, lang, fixes, report, proto_of, def_variants, n_params, mask_text, pc_view, apply_edits, DEF_RX):
    text = "\n".join(lines)
    if not CALL.search(text):
        return lines
    m = mask_text(live_text(text, pc_view))
    edits, notes = plan(text, m, src, proto_of, def_variants, n_params, DEF_RX)
    report.extend(notes)
    if not edits:
        return lines
    new = apply_edits(text, edits)
    fixes["zarg"] += sum(1 for n in notes if n[0] == "zarg")
    out = new.split("\n")
    assert len(out) == len(lines), "zarg changed the line count of " + src
    return out


if __name__ == "__main__":
    sys.path.insert(0, HERE)
    import host_tu as H
    for f in sys.argv[1:]:
        rel = os.path.relpath(os.path.abspath(f), H.ROOT)
        t = open(f, errors="replace").read()
        e, n = plan(t, H.mask_text(live_text(t, H.pc_view)), rel, H.proto_of, H.def_variants, H.n_params, H.DEF_RX)
        for x in n:
            print("%s:%d\t%s\t%s\t%s" % (rel, x[2], x[0], x[1], x[3]))
