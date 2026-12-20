#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* wip draft (hand, written from asm): fn_8006CAD4. Not built; remat (4 words differ). Fixes the m2c draft's recursion argument (o->x8c, not 0). */
#define SET(n) b = n; c = n; a = b;

u8 *fn_80060638(void *);
void fn_80067708(s32, u8, void *, void *);
void fn_8014E824(void *);
void fn_8006C944(void);
void fn_8006C9E8(void);
void fn_8006CA68(void);
void fn_8006CA8C(void);
void fn_8006CAB0(void);

void fn_8006CAD4(u8 *o) {
    u8 *m;
    if (*(void **)(o + 0x8c) != NULL) fn_8006CAD4(*(u8 **)(o + 0x8c));
    m = fn_80060638(o);
    if (o[0xb] != 0) {
        u32 f = *(u32 *)o;
        s32 a = 0, b = 1, c = 2;
        u8 k = o[0x87];
        if (f & 0x380020) {
            if (f & 0x80000) { SET(0) }
            if (f & 0x100000) { SET(1) }
            if (f & 0x200020) { SET(2) }
        }
        if ((f & 0x20) && (f & 0x70000000) == 0x60000000) {
            if (*(void **)(m + 0x3c) != NULL) fn_80067708(2, k, fn_8006C9E8, o);
            if (*(void **)(m + 0x40) != NULL) fn_80067708(2, k, fn_8006C944, o);
        }
        if (*(void **)(m + 0x3c) != NULL) fn_80067708(a, k, fn_8006CAB0, o);
        if (*(void **)(m + 0x40) != NULL) fn_80067708(b, k, fn_8006CA8C, o);
        if (*(void **)(m + 0x44) != NULL) fn_80067708(c, k, fn_8006CA68, o);
        if (*(void **)(o + 0x54) != NULL) fn_8014E824(o);
    }
}
#pragma use_lmw_stmw reset
