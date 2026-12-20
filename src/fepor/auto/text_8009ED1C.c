// Cut from fepor-decomp unit auto__text_8009ECF4.c (tools/cut_fepor.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
extern u8 lbl_8026D8D8[];
extern void* lbl_803674E8;
extern f32 lbl_803696C8;

extern s32 lbl_803682F0;
extern void *lbl_8026CC58;
extern void *lbl_80289998;
extern f32 lbl_80369690;
extern f32 lbl_803696A8;
extern f32 lbl_803696AC;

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

#pragma scheduling reset

void fn_8009ECF4(s32 arg0);
#pragma global_optimizer off
void fn_8009ED1C(void) {
    s32 ConsolePrintf(const char *, ...);
    s32 fn_800EB774(void);
    void *fn_801E2324(void *, s32);
    s32 fn_801E2458(void *);
    void *fn_801E2568(void *, s32);
    void *fn_801E2580(void *, s32);
    void fn_801E2594(void *);
    void *fn_801E417C(void *);
    u8 fn_801E434C(void *);
    extern s32 lbl_803682F0;

    if (fn_800EB774() == 0 || fn_800EB774() == -0x42) {
        s32 b;
        {
            s32 b;
            s32 i;
            void *obj;
            u8 *base;
            ConsolePrintf((const char *)(lbl_8026D8D8 + 0x198));
            base = lbl_8026D8D8;
            i = 0;
            do {
                ConsolePrintf((const char *)(base + 0x1C6), i);
                obj = fn_801E2580(&lbl_803682F0, i);
                if (fn_801E434C(obj) == 0) {
                    b = *((u8 *)obj + 0x62);
                    ConsolePrintf((const char *)(lbl_8026D8D8 + 0x1CD), b, fn_801E417C(obj), lbl_8026D8D8);
                } else if (*((u8 *)obj + 0x60) == 1) {
                    b = *((u8 *)obj + 0x62);
                    ConsolePrintf((const char *)(lbl_8026D8D8 + 0x1EC), b, fn_801E417C(obj), lbl_8026D8D8);
                } else {
                    b = *((u8 *)obj + 0x62);
                    ConsolePrintf((const char *)(lbl_8026D8D8 + 0x209), b, fn_801E417C(obj), lbl_8026D8D8);
                }
                i += 1;
            } while (i < 6);
        }
        {
            s32 i;
            void *obj;
            u8 *base;
            ConsolePrintf((const char *)(lbl_8026D8D8 + 0x198));
            base = lbl_8026D8D8;
            i = 0;
            do {
                ConsolePrintf((const char *)(base + 0x220), i);
                obj = fn_801E2324(&lbl_803682F0, i);
                if (!obj) {
                    ConsolePrintf((const char *)(lbl_8026D8D8 + 0x227));
                } else {
                    b = *((u8 *)obj + 0x62);
                    ConsolePrintf((const char *)(lbl_8026D8D8 + 0x209), b, fn_801E417C(obj), lbl_8026D8D8);
                }
                i += 1;
            } while (i < 5);
        }
        {
            s32 i;
            void *obj;
            s32 b;
            u8 *base;
            ConsolePrintf((const char *)(lbl_8026D8D8 + 0x198));
            base = lbl_8026D8D8;
            i = 0;
            do {
                ConsolePrintf((const char *)(base + 0x23D), i);
                obj = fn_801E2568(&lbl_803682F0, i);
                if (fn_801E434C(obj) == 0) {
                    b = *((u8 *)obj + 0x63);
                    ConsolePrintf((const char *)(lbl_8026D8D8 + 0x1CD), b, fn_801E417C(obj), lbl_8026D8D8);
                } else if (*((u8 *)obj + 0x60) == 1) {
                    b = *((u8 *)obj + 0x63);
                    ConsolePrintf((const char *)(lbl_8026D8D8 + 0x1EC), b, fn_801E417C(obj), lbl_8026D8D8);
                } else {
                    b = *((u8 *)obj + 0x63);
                    ConsolePrintf((const char *)(lbl_8026D8D8 + 0x244), b, fn_801E417C(obj), lbl_8026D8D8);
                }
                i += 1;
            } while (i < 2);
        }
        ConsolePrintf((const char *)(lbl_8026D8D8 + 0x198));
        ConsolePrintf((const char *)(lbl_8026D8D8 + 0x25B), fn_801E2458(&lbl_803682F0), lbl_8026D8D8);
    }
    fn_801E2594(&lbl_803682F0);
}
#pragma global_optimizer on
void fn_8009F000(s32 arg0);


void fn_8009F02C(s32 arg0);


void fn_8009F054(s32 arg0);
