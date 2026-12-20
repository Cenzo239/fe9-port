#!/usr/bin/env python3
"""Write a .cpp draft for a function that only makes one virtual call:
   lwz r12, VPTR(r3); lwz r12, SLOT(r12); mtctr r12; bctrl.
Usage: tools/gen_vcall.py fn_X vptr_offset slot_offset out_dir
"""
import sys

name, vptr, slot, out = sys.argv[1], int(sys.argv[2], 0), int(sys.argv[3], 0), sys.argv[4]
n = (slot - 8) // 4
vs = " ".join(f"virtual void v{i:02d}();" for i in range(n + 1))
base = f"struct Base0 {{ u8 pad[{vptr:#x}]; }};\nstruct Obj : Base0" if vptr else "struct Obj"
code = f'''#include "m2c_prelude.h"
{base} {{ {vs} }};
extern "C" void {name}(Obj *o) {{ o->v{n:02d}(); }}
'''
open(f"{out}/{name}.cpp", "w").write(code)
