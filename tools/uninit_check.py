#!/usr/bin/env python3
"""Uninitialized variables in the drafts, found with clang -Wuninitialized / -Wsometimes-uninitialized.

  tools/uninit_check.py [FILE...]     (default: every file with a draft, build/c_coverage.json)

clang rejects much of what MWCC accepts, so each file is massaged first (line numbers kept):
conflicting redeclarations are renamed (a file-scope one through #define + #line), block-scope
externs are repeated where clang needs them, unknown types are forward-declared, `extern "C"`
is dropped, #pragma cplusplus regions keep only plain declarations and a function that
switches to C++ inside its body is blanked, MWCC asm functions are blanked. Files that still
do not compile are listed as ERRORS (UD=1 prints the first errors and writes
build/match/uninit_debug.c). Each warning is tagged DRAFT or other (exact/equivalent code).
Port-prep round 11 found: fn_80099094 (permuter new_var), fn_800581A4 (context never set),
fn_801506AC (record read before set), fn_80264D88, and stack vectors whose other members
were separate scalars (fn_80083F08 sp28, fn_8025D328 sp20/sp24, fn_8004CACC). Copies of
empty tag structs (allocator / comparator objects passed by value) are harmless.
"""
import json, os, re, subprocess, sys, tempfile
os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, "tools")
import eqperm
cov = json.load(open("build/c_coverage.json"))
drafts = set(cov["functions"]["draft"])
files = sorted(set(cov["files"][f] for f in drafts))
if len(sys.argv) > 1: files = sys.argv[1:]
CL = ["clang", "-fsyntax-only", "-Wno-everything", "-Wuninitialized", "-Wsometimes-uninitialized",
      "-Wno-error=int-conversion", "-Wno-error=incompatible-function-pointer-types", "-Wno-error=implicit-function-declaration", "-Wno-error=incompatible-pointer-types",
      "-target", "powerpc-unknown-eabi", "-std=gnu99", "-ferror-limit=0", "-fms-extensions",
      "-Iinclude/fepor", "-Ibuild/GFEE01/include", "-Iinclude", "-Iinclude/libc", "-Isrc/game", "-Iinclude/fepor/auto", "-D__attribute__(x)="]
ERR = re.compile(r"^(.*?):(\d+):\d+: (error|warning): (.*)$")
for src in files:
    if src.endswith(".cpp"): continue
    text = open(src, errors="replace").read()
    lines = text.split("\n")
    # blank C++ regions and asm function bodies (MWCC extensions clang's C mode rejects), keep line numbers
    # a `#pragma cplusplus on` inside a function body: blank that whole function
    depth = 0; fstart = None; i = 0; kill = set()
    while i < len(lines):
        l = lines[i]
        if depth == 0 and "{" in l: fstart = i
        if depth > 0 and l.strip().startswith("#pragma cplusplus on"):
            j = i; d = depth
            while j + 1 < len(lines) and d > 0:
                j += 1; d += lines[j].count("{") - lines[j].count("}")
            for k in range(fstart if fstart is not None else i, j + 1): kill.add(k)
            depth = 0; i = j + 1; continue
        depth += l.count("{") - l.count("}")
        if depth < 0: depth = 0
        i += 1
    for k in kill:
        lines[k] = "#pragma cplusplus reset" if lines[k].strip().startswith("#pragma cplusplus reset") else ""
    cpp = False; asmdepth = None
    for i, l in enumerate(lines):
        l = re.sub(r'extern\s+"C"\s*\{', "", l); l = re.sub(r'extern\s+"C"\s*', "extern ", l); lines[i] = l
        st = l.strip()
        if st.startswith("#pragma cplusplus on"): cpp = True; lines[i] = ""; continue
        if st.startswith("#pragma cplusplus reset") or st.startswith("#pragma cplusplus off"): cpp = False; lines[i] = ""; continue
        if cpp:
            l2 = re.sub(r'^\s*extern\s+"C"\s*', "extern ", l)
            if re.match(r"^\s*(extern\s+)?[\w\s\*]+(\[[^\]]*\]|\([^(){};]*\))?\s*;\s*$", l2) and not re.search(r"\b(virtual|class|public|private|operator|template|namespace|return|break|continue|goto|case|default|delete|else|new)\b|::|&|=", l2) and not l2.startswith((" ", "\t")):
                lines[i] = l2
            else:
                lines[i] = ""
            continue
        if asmdepth is None and re.match(r"^\s*(static\s+)?(inline\s+)?asm\b", l):
            asmdepth = 0
        if asmdepth is not None:
            asmdepth += l.count("{") - l.count("}")
            started = "{" in l or asmdepth > 0
            lines[i] = ""
            if started and asmdepth <= 0 and "}" in l: asmdepth = None
    with tempfile.TemporaryDirectory(dir="build/tmp") as td:
        p = os.path.join(td, os.path.basename(src))
        dead = set()
        for it in range(80):
            open(p, "w").write("\n".join(lines))
            r = subprocess.run(CL + ["-I" + os.path.dirname(src), p], capture_output=True, text=True)
            errs = []; warns = []
            for l in r.stderr.splitlines():
                m = ERR.match(l)
                if not m or m.group(1) != p: continue
                (errs if m.group(3) == "error" else warns).append((int(m.group(2)) - 1, m.group(4)))
            if not errs: break
            ch = 0
            for ln, msg in errs:
                m = re.search(r"use of undeclared identifier '(\w+)'", msg)
                if m and ("U", m.group(1), ln) not in dead:
                    dm = re.search(r"^\s*(extern\s+[^;\n]*\b%s\b[^;\n]*;)" % m.group(1), text, re.M)
                    if dm:
                        dead.add(("U", m.group(1), ln)); ch += 1
                        lines[ln] = dm.group(1) + "\n#line %d\n" % (ln + 1) + lines[ln]
                        continue
                m = re.search(r"unknown type name '(\w+)'", msg)
                if m and ("T", m.group(1)) not in dead:
                    dead.add(("T", m.group(1))); ch += 1
                    lines[0] = "typedef struct %s %s;\n#line 1\n" % (m.group(1), m.group(1)) + lines[0]
                    continue
                m = re.search(r"(?:conflicting types for|redeclaration of|redefinition of) '(\w+)'", msg)
                if not m or (ln, m.group(1)) in dead: continue
                nm = re.sub(r"__dup\d+$", "", m.group(1))
                l2 = re.sub(r"\b%s\b" % nm, nm + "__dup%d" % ln, lines[ln], count=1)
                if l2 != lines[ln] and "{" in lines[ln] and not lines[ln][:1].isspace():
                    lines[ln] = l2; dead.add((ln, nm)); ch += 1; continue
                if l2 != lines[ln] and "{" not in lines[ln]:
                    if not lines[ln][:1].isspace():  # file scope: later uses must see this type
                        l2 += "\n#define %s %s__dup%d\n#line %d" % (nm, nm, ln, ln + 2)
                    lines[ln] = l2; dead.add((ln, nm)); ch += 1
            if not ch: break
        if errs and os.environ.get("UD"):
            open("build/match/uninit_debug.c", "w").write("\n".join(lines))
            for ln, msg in errs[:8]: print("  ", ln + 1, msg, "|", lines[ln][:100] if ln < len(lines) else "")
        if errs:
            print("ERRORS %s: %d (%s)" % (src, len(errs), errs[0][1][:80]), flush=True)
            continue
        for ln, msg in warns:
            # which function?
            off = sum(len(x) + 1 for x in lines[:ln])
            fn = None
            for m in re.finditer(r"^[A-Za-z_][^;\n{}]*?\b(fn_[0-9A-F]{8}|\w+)\s*\([^;{}]*\)\s*\{", text, re.M):
                if m.start() <= off: fn = m.group(1)
                else: break
            tag = "DRAFT" if fn in drafts else "other"
            print("%s %s:%d %s: %s" % (tag, src, ln + 1, fn, msg), flush=True)
