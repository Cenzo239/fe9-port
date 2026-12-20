#!/usr/bin/env python3
"""Turn a MWCC source that switches language with `#pragma cplusplus on/off/reset` into one
C++ translation unit for clang: C regions go inside `extern "C" { }` (C linkage, as MWCC
gives them), C++ regions stay as they are. Line numbers are kept (#line).

This is the plain wrap of tools/port/host_tu.py (no host rewrites); `host_tu.py gen` makes
the TU the host build uses.

    python3 -I tools/port/cxx_wrap.py SRC DST
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import host_tu  # noqa: E402

if __name__ == "__main__":
    src, dst = sys.argv[1:3]
    lines, _lang, _creg = host_tu.wrap_lines(open(src, errors="replace").read(), raw=True, src=src)
    text = '#line 1 "%s"\n' % src.replace('\\', '/') + "\n".join(lines) + "\n"
    open(dst, "w").write(text.replace(host_tu.SEP, "\n"))
