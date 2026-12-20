// Segment 0x8008a32c-0x8008a56c of fepor unit text_80089A28 (tools/carve.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC
/* the fade colour at +0x40 is a GXColor {r, g, b, a}: the console's word store puts r first
   (0xFF -> black, -1 -> white); fe9_st32 writes the same bytes on the host */
#define FADE_COLOR(o, v) fe9_st32((o) + 0x40, (u32)(v))
#else
#define FADE_COLOR(o, v) (*(u32 *)((o) + 0x40) = (v))
#endif
#include "global.h"
typedef struct {
    f32 x, y;
    u8 unk8[4];
    s8 next;
    u8 type;
    u8 unkE[6];
} Menu888Entry;
extern void* lbl_803674E8;
extern f64 lbl_80369688;
extern const f32 lbl_803696C8;
typedef struct { u16 a, b, c; } Fn89980Struct;
typedef struct { f32 a, b; } FloatPair892E8;

extern s32 lbl_803682F0;
extern u8 lbl_8026CC58[];
extern u8 lbl_80289998[];
extern const f32 lbl_80369690;
extern f32 lbl_803696A8;
extern f32 lbl_803696AC;
extern f64 lbl_803696C0;

extern void* lbl_80367488;
extern s32 lbl_803693C0;
extern s32 lbl_803693C4;
extern f64 lbl_803693C8;
extern f32 lbl_803693D4;
extern f32 lbl_803693D8;
extern f32 lbl_803693E4;

extern u8 lbl_80330708[1400];

extern u16 *lbl_803674E0;

#pragma inline

extern f32 lbl_8036A118;
extern f32 lbl_8036A120;
extern f32 lbl_8036A130;
extern f32 lbl_8036A154;

extern f32 lbl_80369768;
extern u16 lbl_80289A60[];

extern u8 lbl_80289B00[16];

extern void* fn_800980D4(s32 arg0);
extern void fn_8017E394(void* arg0, void* arg1, void* arg2, s32 arg3);

extern u8 lbl_80289EB8[16];

extern f32 lbl_803697E0;
extern f32 lbl_803697E4;

/* Draw the unit info panel: child widgets, gradient bar, and status text. */

#pragma use_lmw_stmw on

#pragma optimization_level 3
#pragma opt_strength_reduction off

#pragma optimization_level reset

#pragma scheduling on

#pragma scheduling reset

void fn_8000BFEC(void (*arg0)(void *));
void fn_80089490(void *);

#pragma optimization_level 2

#pragma optimization_level reset

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma global_optimizer reset
#pragma peephole off

#pragma peephole on

void fn_80089A28(void *arg0);


s32 fn_80089ED8(void);


void fn_80089F00(u8 arg0,u8 arg1,u8 arg2,s32 arg3,s32 arg4);


/* Ease fullscreen fade alpha and draw a colored ortho quad when alpha is non-zero. */
void fn_80089FA8(void *fade);


void fn_8008A290(s32 arg0, s32 arg1);


void fn_8008A32C(void *arg0, s32 arg1, s32 arg2)
{
    s32 GXGetTexBufferSize(s32, s32, s32, s32, s32);
    void *fn_800C45B8(s32, void *, s32);
    void DCInvalidateRange(void *, s32);
    void GXInitTexObj(void *, void *, s32, s32, s32, s32, s32, s32);
    void GXInitTexObjLOD(void *, s32, s32, s32, s32, s32, f32, f32, f32);
    void *fn_8000CAF0(void *, s32);

    extern const f32 lbl_803696B0;
    extern const f32 lbl_803696C8;
    extern const f32 lbl_80369690;

    u8 *obj;
    void *proc;
    s32 size;

    obj = (u8 *)arg0;

    if ((*(u16 *)(obj + 0x32) & 1) == 0) {
        obj[0x30] = arg1;

        *(u16 *)(obj + 0x32) = 1;
        *(u16 *)(obj + 0x34) = 0;

        *(s16 *)(obj + 0x36) =
            (s32)((f32)arg2 / lbl_803696C8);

        *(u32 *)(obj + 0x48) = 0;

        switch (obj[0x30]) {
        case 0:
            *(u16 *)(obj + 0x32) = 2;
            *(f32 *)(obj + 0x3C) = lbl_80369690;
            FADE_COLOR(obj, 0);
            break;

        case 1:
            *(u16 *)(obj + 0x32) = 6;
            *(f32 *)(obj + 0x3C) = lbl_803696B0;
            FADE_COLOR(obj, 0xFF);
            break;

        case 2:
            *(f32 *)(obj + 0x38) = lbl_803696B0;
            *(f32 *)(obj + 0x3C) = lbl_80369690;
            FADE_COLOR(obj, 0xFF);
            break;

        case 3:
            *(u16 *)(obj + 0x32) |= 4;
            *(f32 *)(obj + 0x38) = lbl_80369690;
            *(f32 *)(obj + 0x3C) = lbl_803696B0;
            FADE_COLOR(obj, 0xFF);
            break;

        case 4:
            *(u16 *)(obj + 0x32) = 0xA;
            *(f32 *)(obj + 0x3C) = lbl_803696B0;
            FADE_COLOR(obj, -1);
            break;

        case 5:
            *(f32 *)(obj + 0x38) = lbl_803696B0;
            *(f32 *)(obj + 0x3C) = lbl_80369690;
            FADE_COLOR(obj, -1);
            break;

        case 6:
            *(u16 *)(obj + 0x32) |= 8;
            *(f32 *)(obj + 0x38) = lbl_80369690;
            *(f32 *)(obj + 0x3C) = lbl_803696B0;
            FADE_COLOR(obj, -1);
            break;

        case 7:
            *(f32 *)(obj + 0x38) = lbl_803696B0;
            *(f32 *)(obj + 0x3C) = lbl_80369690;
            FADE_COLOR(obj, -1);

            size = GXGetTexBufferSize(
                0x260,
                0x1C0,
                4,
                0,
                0
            );

            *(void **)(obj + 0x48) =
                fn_800C45B8(
                    -size,
                    lbl_8026CC58 + 0x2A,
                    0
                );

            DCInvalidateRange(
                *(void **)(obj + 0x48),
                size
            );

            GXInitTexObj(
                obj + 0x4C,
                *(void **)(obj + 0x48),
                0x260,
                0x1C0,
                4,
                0,
                0,
                0
            );

            GXInitTexObjLOD(
                obj + 0x4C,
                0,
                0,
                0,
                0,
                0,
                lbl_80369690,
                lbl_80369690,
                lbl_80369690
            );

            proc = fn_8000CAF0(
                lbl_80289998,
                6
            );

            *(void **)((u8 *)proc + 0x54) = obj;
            break;
        }
    }
}

u16 fn_8008A56C(void);


s32 fn_8008A578(void);


u32 fn_8008A59C(void);


void fn_8008A5AC(void *arg0);
#pragma optimization_level 3
void fn_8008A998(s32 x, s32 y, s32 width);
#pragma global_optimizer off
void fn_8008AB7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

u16 fn_8008AF9C(s32 x, s32 y);


u16 fn_8008B09C(s32 arg0, s32 arg1, s32 arg2, s32 arg3);


u16 fn_8008B1B0(s32 x, s32 y);
#pragma global_optimizer off
void fn_8008B2B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
#pragma global_optimizer reset
void fn_8008B464(void *self, s32 x, s32 y);

void fn_8008BA50(s32 unused, s32 arg1);
#pragma optimization_level 3
void fn_8008BA80(void *arg0, s32 arg1, s32 arg2, u8 arg3);
#pragma optimization_level reset
void fn_8008BBF8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);


void fn_8008BC94(s32 x, s32 y, u8 flipV);


void fn_8008BD90(s32 x, s32 y, u8 noFlipV);


/* Draw route.tpl atlas tile 0x13 centered near (x, y). */
void fn_8008BE84(s32 x, s32 y);


void fn_8008BF68(s32 arg0, s32 arg1, u8 arg2);


void fn_8008C1D8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);


void fn_8008CD34(void);


void fn_8008CD64(f32 farg0);
#pragma scheduling reset
#include "common.h"
#include "unit.h"

extern s32 lbl_803674F4;
extern f32 lbl_80369704;
extern f32 lbl_80369708;
extern f64 lbl_803696E8;
extern f64 lbl_803696F0;
extern f32 lbl_803696E0;
extern f32 lbl_803696F8;
extern f32 lbl_803696FC;
extern f32 lbl_80369700;
extern u16 lbl_802899C0[256];
