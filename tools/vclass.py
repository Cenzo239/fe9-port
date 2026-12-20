#!/usr/bin/env python3
"""tools/vclass.py NAME N [slot:decl ...]: print a C++ class NAME with N+1 dummy virtuals
v0..vN (void), replacing the listed slots, e.g. `vclass.py O 34 "34:s16 v34()"`.
Slot n of a vtable sits at offset 8 + 4n."""
import sys
name, n = sys.argv[1], int(sys.argv[2])
over = dict((int(a.split(":", 1)[0]), a.split(":", 1)[1]) for a in sys.argv[3:])
print(" ".join("virtual %s;" % over.get(i, "void v%d()" % i) for i in range(n + 1)))
