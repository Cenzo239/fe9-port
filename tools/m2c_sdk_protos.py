#!/usr/bin/env python3
"""Replace unprototyped `M2C_UNK SDKfn();` declarations in m2c drafts by real
prototypes for SDK functions that take float arguments (so floats go in f1-f8,
not GPRs). Pointer arguments are `void *` to keep drafts compiling.

Usage: tools/m2c_sdk_protos.py files...   (prints what changed)
"""
import re
import sys

P = {
    "PSMTXRotRad": "void PSMTXRotRad(void *, s32, f32);",
    "PSMTXTrans": "void PSMTXTrans(void *, f32, f32, f32);",
    "PSMTXScale": "void PSMTXScale(void *, f32, f32, f32);",
    "PSVECScale": "void PSVECScale(void *, void *, f32);",
    "PSMTXRotAxisRad": "void PSMTXRotAxisRad(void *, void *, f32);",
    "PSMTXTransApply": "void PSMTXTransApply(void *, void *, f32, f32, f32);",
    "PSMTXScaleApply": "void PSMTXScaleApply(void *, void *, f32, f32, f32);",
    "GXSetViewport": "void GXSetViewport(f32, f32, f32, f32, f32, f32);",
    "GXInitLightSpot": "void GXInitLightSpot(void *, f32, s32);",
    "GXInitLightAttn": "void GXInitLightAttn(void *, f32, f32, f32, f32, f32, f32);",
    "GXInitLightDistAttn": "void GXInitLightDistAttn(void *, f32, f32, s32);",
    "GXInitLightPos": "void GXInitLightPos(void *, f32, f32, f32);",
    "GXInitLightDir": "void GXInitLightDir(void *, f32, f32, f32);",
    "GXInitSpecularDir": "void GXInitSpecularDir(void *, f32, f32, f32);",
    "GXInitTexObjLOD": "void GXInitTexObjLOD(void *, s32, s32, f32, f32, f32, s32, s32, s32);",
    "C_MTXPerspective": "void C_MTXPerspective(void *, f32, f32, f32, f32);",
    "C_MTXOrtho": "void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);",
    "C_MTXLightPerspective": "void C_MTXLightPerspective(void *, f32, f32, f32, f32, f32, f32);",
    "GXSetDispCopyYScale": "u32 GXSetDispCopyYScale(f32);",
    "PSVECDistance": "f32 PSVECDistance(void *, void *);",
    "PSVECMag": "f32 PSVECMag(void *);",
    "PSVECDotProduct": "f32 PSVECDotProduct(void *, void *);",
    "C_QUATSlerp": "void C_QUATSlerp(void *, void *, void *, f32);",
}

for path in sys.argv[1:]:
    s = open(path).read()
    n = 0
    for fn, proto in P.items():
        s2 = re.sub(r"^(?:M2C_UNK|f32|f64|s32) %s\(\);$" % fn, proto, s, flags=re.M)
        if s2 != s:
            n += 1
            s = s2
    if n:
        open(path, "w").write(s)
        print(f"{path}: {n}")
