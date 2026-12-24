#include "m2c_prelude.h"

struct Base0 { s32 x0; };
struct Inner : Base0 { virtual void w00(); virtual void w01(); virtual void w02(); virtual void w03(); virtual void w04(); virtual void w05(); virtual void w06(); virtual void w07(); virtual void w08(); virtual void w09(); virtual void w10(); virtual void w11(); virtual void w12(); virtual void w13(); virtual void w14(); virtual void w15(); virtual void w16(); virtual void w17(); virtual void w18(); virtual void w19(); virtual s16 w20(); virtual s32 GetX(); virtual s32 GetY(); };
struct A { u8 pad[0x3c]; Inner *x3c; };
struct B { u8 pad[0x30]; s16 x30, x32; u8 pad2[5]; u8 x39; };
struct Glob { u8 pad[0x10]; u8 x10; u8 pad2[0x60]; };
struct Cur { u8 pad[8]; u8 x8; u8 pad2[0x10]; };
extern "C" {
extern Glob lbl_80330708;
extern Cur lbl_802EF4C8;
extern u32 lbl_80367110;
extern char lbl_80274508[];
extern u8 lbl_80331FB8[];
void fn_80176888(const char *, A *, f32, f32);
u8 fn_801E3620(void *);
s32 fn_8011BBA4(void *self, A *a, B *b) {
    if (b->x39 == 2) {
#if TARGET_PC /* r4 (the menu) passes through to this virtual, see WIN64_ABI.md */
        s32 gx = fe9_vcall<s16>((void *)a->x3c, 0x4, 0x5C, (void *)a); f32 x = gx + b->x30;
#else
        s32 gx = (s16)a->x3c->GetX(); f32 x = gx + b->x30;
#endif
        s32 gy = (s16)a->x3c->GetY(); f32 y = gy + b->x32;
        if (lbl_80330708.x10 > 0x1f) {
            fn_80176888(lbl_80274508 + 0x398, a, x, y);
        } else if (!(lbl_80367110 & 0x10) && !fn_801E3620(lbl_80331FB8)) {
            fn_80176888(lbl_80274508 + 0x3ad, a, x, y);
        }
        return 0;
    }
    lbl_802EF4C8.x8 = 0x87;
    return 5;
}
}
