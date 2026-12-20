#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* wip draft (m2c, rewritten by hand from the asm: s16 point helpers, recursion through the parent chain): fn_8013F748. Not built; compiles with cflags_game but does not match. */

/* 2D s16 point; the helpers below are its copy constructor, operator+=, operator+ and assignment. */
typedef struct Pt { s16 x, y; } Pt;

u8 *fn_80138AB8(u8 *node);                   /* node->parent (0x38) */
Pt *fn_8013FBC0(u8 *node);                   /* &node->0x12 */
Pt *fn_8013FBC8(Pt *dst, Pt *src);           /* copy, returns dst */
Pt *fn_8013FBD4(u8 *node);                   /* &node->0xA */
Pt *fn_8013FBDC(Pt *a, Pt *b);               /* *a += *b, returns a */
void fn_8013FC00(Pt *dst, Pt *src);          /* *dst = *src */
void fn_8013FC14(Pt *dst, Pt *src);          /* *dst = *src */
void fn_8013FC28(Pt *out, Pt *a, Pt *b);     /* *out = *a + *b */
Pt *fn_8013FC64(Pt *p);                      /* identity */

/* Position of node (0xA) composed with the offsets (0x12) of its parents, plus node's own 0x12 and *off. */
Pt *fn_8013F748(u8 *node, Pt *out, Pt *off) {
    Pt pos;     /* sp3C */
    Pt s38;     /* sp38 */
    Pt s34;     /* sp34 */
    Pt s30;     /* sp30 */
    Pt t2C;     /* sp2C */
    Pt t28;     /* sp28 */
    Pt p1pos;   /* sp24 */
    Pt t20;     /* sp20 */
    Pt t1C;     /* sp1C */
    Pt p2pos;   /* sp18 */
    Pt t14;     /* sp14 */
    Pt t10;     /* sp10 */
    Pt p3pos;   /* sp0C */
    Pt t8;      /* sp08 */
    u8 *p3;
    u8 *p1;
    u8 *p2;

    pos = *(Pt *)(node + 0xA);
    p1 = *(u8 **)(node + 0x38);
    if (p1 != NULL) {
        p1pos = *fn_8013FC64((Pt *)(p1 + 0xA));
        p2 = *(u8 **)(p1 + 0x38);
        if (p2 != NULL) {
            p2pos = *fn_8013FBD4(p2);
            if (*(u8 **)(p2 + 0x38) != NULL) {
                p3 = fn_80138AB8(p2);
                fn_8013FBC8(&p3pos, fn_8013FBD4(p3));
                if (fn_80138AB8(p3) != NULL) {
                    fn_8013F748(fn_80138AB8(p3), &p3pos, &p3pos);
                }
                fn_8013FC28(&t14, &p3pos, fn_8013FBC0(p3));
                fn_8013FC28(&t10, &t14, &p2pos);
                fn_8013FC14(&p2pos, &t10);
            }
            fn_8013FC28(&t20, &p2pos, fn_8013FBC0(p2));
            fn_8013FC28(&t1C, &t20, &p1pos);
            fn_8013FC00(&p1pos, &t1C);
        }
        fn_8013FC28(&t2C, &p1pos, fn_8013FBC0(p1));
        fn_8013FBC8(&t28, fn_8013FBDC(fn_8013FBC8(&t8, &t2C), &pos));
        pos.x = t28.x;
        pos.y = t28.y;
    }
    s30 = pos;
    s30.x += *(s16 *)(node + 0x12);
    s30.y += *(s16 *)(node + 0x14);
    s34 = s30;
    s34.x += off->x;
    s34.y += off->y;
    s38 = s34;
    out->x = s38.x;
    out->y = s38.y;
    return out;
}
#pragma use_lmw_stmw reset
