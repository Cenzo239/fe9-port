#include "m2c_prelude.h"

/* wip draft: fn_80060060, rewritten from the asm in port-prep round 8; byte-exact since
   equivalent-to-exact round 3 (const lbl_803691D8, the key scan as an inline).
   The m2c draft recursed with NULL instead of the child at +0x74. Not built; compiles with
   cflags_game. */

void fn_80064FC4(u16 *dst, u16 *src, u16 *out);
s32 fn_800651FC(u8 *anim, u16 *out, f32 from, f32 to);
s32 fn_8006555C(u8 *anim, s32 frame, s32 mode);
extern const f32 lbl_803691D8;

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

static inline u8 HasKey4(u8 *obj) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (*(u16 *)(obj + 0x7C + i * 2) == 4) {
            return 1;
        }
    }
    return 0;
}

void fn_80060060(u8 *obj) {
    u16 keys[4];
    f32 step;
    f32 from;
    f32 to;
    f32 tmp;
    f32 frame;
    u8 *anim;
    u8 hit;
    u8 wrap;
    s32 i;

    step = *(f32 *)(obj + 0x5C);
    anim = FindInherited(obj, 0x44);
    if (anim == NULL) {
        return;
    }
    *(u32 *)obj &= ~0x10;
    if (*(u32 *)obj & 0x40) {
        return;
    }
    if (*(u8 **)(obj + 0x74) != NULL) {
        fn_80060060(*(u8 **)(obj + 0x74));
    }
    from = *(f32 *)(obj + 0x58);
    to = from + step;
    *(f32 *)(obj + 0x58) = to;
    if (*(u32 *)obj & 0x80) {
        hit = HasKey4(obj);
        if (hit) {
            *(f32 *)(obj + 0x58) = fn_8006555C(FindInherited(obj, 0x44), (s32)to, 3);
        }
    }
    if (from > to) {
        tmp = from;
        from = to;
        to = tmp;
    }
    fn_800651FC(anim, (u16 *)(obj + 0x7C), from, to);
    frame = *(f32 *)(obj + 0x58);
    if (frame >= *(s32 *)(anim + 0x18) || frame <= *(s32 *)(anim + 0x14)) {
        wrap = 0;
        switch (*(u32 *)obj & 0x300) {
        case 0x200:
            break;
        case 0x100:
            wrap = 1;
            break;
        default:
            if (*(s32 *)(anim + 0x10) != 0) {
                wrap = 1;
            }
            break;
        }
        if (wrap) {
            if (frame >= *(s32 *)(anim + 0x18)) {
                *(f32 *)(obj + 0x58) -= (*(s32 *)(anim + 0x18) - *(s32 *)(anim + 0x14));
                to = *(f32 *)(obj + 0x58);
                from = *(s32 *)(anim + 0x14) - 1;
            } else if (frame <= *(s32 *)(anim + 0x14)) {
                *(f32 *)(obj + 0x58) += (*(s32 *)(anim + 0x18) - *(s32 *)(anim + 0x14));
                from = *(f32 *)(obj + 0x58) - lbl_803691D8;
                to = *(s32 *)(anim + 0x18);
            }
            if (from > to) {
                tmp = from;
                from = to;
                to = tmp;
            }
            if (fn_800651FC(anim, keys, from, to) > 0) {
                fn_80064FC4((u16 *)(obj + 0x7C), keys, (u16 *)(obj + 0x7C));
            }
        } else {
            if (frame >= *(s32 *)(anim + 0x18)) {
                *(f32 *)(obj + 0x58) = *(s32 *)(anim + 0x18);
            } else if (frame <= *(s32 *)(anim + 0x14)) {
                *(f32 *)(obj + 0x58) = *(s32 *)(anim + 0x14);
            }
        }
        *(u32 *)obj |= 0x10;
    }
}
