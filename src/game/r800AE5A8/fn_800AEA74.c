#include "m2c_prelude.h"
#include "game/protos.h"

typedef struct { u8 r, g, b, a; } GXColor;
void fn_80009B8C(u8);
void fn_80007870(f32);
void fn_800075D8(void);
void fn_800072B0(const u8 *a, const u8 *b, const u8 *c, const u8 *d);
void fn_80009B28(void);
void fn_800AEA74(u8 *self) {
    s32 alpha = *(s32 *)(self + 0x34);
    fn_8000A258();
    fn_80009D74(0.0f, 0.0f, 1.0f, 1.0f);
    fn_8000A174(0, 0x12);
    fn_80009B8C(alpha);
    fn_8000A248();
    fn_80007898(3);
    fn_80007870(1.0f);
    fn_800077D8(0.0f, -80.0f, 640.0f, 240.0f);
    fn_800075D8();
    {
        GXColor a = { 0, 0, 0, 0 };
        GXColor b = { 0, 0, 0, 0 };
        GXColor c = { 0, 0, 0, 0xff };
        GXColor d = { 0, 0, 0, 0xff };
        {
            GXColor t0, t1, t2, t3;
            t3 = d; t2 = c; t1 = b; t0 = a;
            fn_800072B0((const u8 *)&t0, (const u8 *)&t1, (const u8 *)&t2, (const u8 *)&t3);
        }
    }
    fn_80007884();
    fn_80007898(3);
    fn_80007870(1.0f);
    fn_800077D8(0.0f, 160.0f, 640.0f, 240.0f);
    fn_800075D8();
    {
        GXColor a = { 0, 0, 0, 0xff };
        GXColor b = { 0, 0, 0, 0xff };
        GXColor c = { 0, 0, 0, 0 };
        GXColor d = { 0, 0, 0, 0 };
        {
            GXColor t0, t1, t2, t3;
            t3 = d; t2 = c; t1 = b; t0 = a;
            fn_800072B0((const u8 *)&t0, (const u8 *)&t1, (const u8 *)&t2, (const u8 *)&t3);
        }
    }
    fn_80007884();
    fn_80009B28();
}
