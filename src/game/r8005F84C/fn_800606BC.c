#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* wip draft: fn_800606BC (rewritten from the asm in port-prep round 8; check_regs: renamed).
   Not built; compiles with cflags_game. */

void PSMTXCopy(const void *src, void *dst);
void fn_80061A08(u8 *obj);
void fn_80065AF8(u8 *obj, void *bones, void *mtx, void *env);
void fn_8006CAD4(u8 *obj);
void fn_8006CF60(u8 *obj);
void fn_8006D378(u8 *obj);
void fn_8006DA64(u8 *file, s32 line, u8 *expr);
void fn_801506AC(u8 *obj);
extern u8 lbl_8026B590[0xc8];

static inline u8 *FindInherited(u8 *node, s32 off) {
    u8 *v;
    while (node != NULL) {
        v = *(u8 **)(node + off);
        if (v != NULL) {
            return v;
        }
        node = *(u8 **)(node + 4);
    }
    return NULL;
}

void fn_800606BC(u8 *obj) {
    u8 *model;
    u8 *anim;
    u8 *shape;
    u8 *mtx;
    u8 *env;
    u8 *bone;
    u8 *dst;
    s32 i;

    if (obj == NULL) {
        fn_8006DA64(lbl_8026B590 + 0x28, 0x16C, lbl_8026B590 + 0xAB);
    }
    if (obj == NULL) {
        fn_8006DA64(lbl_8026B590 + 0x28, 0x120, lbl_8026B590 + 0xAB);
    }
    if (*(void **)(obj + 0x60) != NULL) {
        model = FindInherited(obj, 0x40);
        FindInherited(obj, 0x44);
        anim = FindInherited(obj, 0x48);
        shape = FindInherited(obj, 0x50);
        mtx = FindInherited(obj, 0x60);
        env = FindInherited(obj, 0x64);
        bone = *(u8 **)(model + 0xC);
        dst = mtx;
        i = 0;
        while (i < *(s32 *)(model + 8)) {
            PSMTXCopy(bone + 0xBC, dst);
            dst += 0x30;
            i++;
            bone += 0xF4;
        }
        fn_80061A08(obj);
        fn_80065AF8(obj, *(void **)(model + 0xC), mtx, env);
        if (shape != NULL) {
            fn_8006CF60(obj);
        }
        if (anim != NULL && *(void **)(anim + 0x48) != NULL) {
            fn_8006D378(obj);
        }
        if (*(void **)(obj + 0x54) != NULL) {
            fn_801506AC(obj);
        }
    }
    fn_8006CAD4(obj);
}
#pragma use_lmw_stmw reset
