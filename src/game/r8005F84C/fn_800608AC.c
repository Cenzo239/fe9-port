#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* wip draft: fn_800608AC (rewritten from the asm in port-prep round 8, like fn_800606BC).
   Not built; compiles with cflags_game. */

void PSMTXCopy(const void *src, void *dst);
void fn_80061A08(u8 *obj);
void fn_80065AF8(u8 *obj, void *bones, void *mtx, void *env);
void fn_8006DA64(u8 *file, s32 line, u8 *expr);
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

void fn_800608AC(u8 *obj) {
    u8 *dst;
    u8 *model;
    u8 *mtx;
    s32 i;
    u8 *bone;

    if (obj == NULL) {
        fn_8006DA64(lbl_8026B590 + 0x28, 0x150, lbl_8026B590 + 0xAB);
    }
    if (*(void **)(obj + 0x60) != NULL) {
        model = FindInherited(obj, 0x40);
        FindInherited(obj, 0x44);
        FindInherited(obj, 0x48);
        mtx = FindInherited(obj, 0x60);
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
        fn_80065AF8(obj, *(void **)(model + 0xC), mtx, NULL);
    }
}
#pragma use_lmw_stmw reset
