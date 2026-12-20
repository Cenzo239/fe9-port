#!/usr/bin/env python3
"""tools/fnscore.py OBJ fn...: words of each function in OBJ that line up with main.dol
(same metric as obj_baseline.py check)."""
import sys, importlib.util, os
spec = importlib.util.spec_from_file_location("ob", os.path.join(os.path.dirname(os.path.abspath(__file__)), "obj_baseline.py"))
src = open(spec.origin).read().replace("\nmain()\n", "\n")
ns = {"__name__": "ob", "__file__": spec.origin}
exec(compile(src, spec.origin, "exec"), ns)
o = ns["load"](sys.argv[1]); f = ns["funcs"](o)
for n in sys.argv[2:]:
    print(n, "%d/%d" % ns["score"](*f[n], ns["orig_words"](n)))
