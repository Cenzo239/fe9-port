// Segment 0x80014790-0x80014e70 of fepor unit text_800119C0 (tools/carve.py).
/* Functions from 0x800119C0 to 0x80016EE8, found by decomp-toolkit. */
#include "common.h"
extern const f32 lbl_80368C4C;
extern const f32 lbl_80368C50;
extern const f32 lbl_80368C54;
extern const f32 lbl_80368C58;
extern const f32 lbl_80368C5C;
extern const f32 lbl_80368C60;
extern const f32 lbl_80368C64;
extern const f32 lbl_80368C70;
extern const f32 lbl_80368C74;

u16 *fn_800119C0(void);


s32 fn_800119D0(void);


s32 fn_800119D8(void);


void *fn_800119E0(void *arg0, s16 arg1);


void fn_80011A5C(void *arg0);


void fn_80011D20(void);


void fn_80011EDC(void *arg0);
#pragma global_optimizer off
#pragma scheduling off
void fn_80013778(void *arg0, u8 *arg1);
#pragma scheduling reset
#pragma global_optimizer on
void fn_80013864(void);


void fn_80013874(void *arg0);


s32 fn_80013880(void);


s32 fn_800138BC(void *arg0);


u32 fn_800138F4(void);
#pragma dont_inline on
#pragma scheduling off
void fn_80013A6C(s32 arg0);
#pragma scheduling reset
s32 fn_80013A90(void *arg0);
#pragma global_optimizer off
s32 fn_80013AE8(void *arg0, void *arg1, u8 arg2);
#pragma global_optimizer on
u32 fn_80013B60(void *arg0);


void fn_80013BD4(void);


s32 fn_80013C78(char *name);


s32 fn_80013D4C(void);


s32 fn_80013E24(s32 arg0);


void fn_80013F48(void *arg0);


s32 fn_80013F6C(void *arg0, s32 arg1);


s32 fn_80014000(s32 arg0, s32 arg1);


void fn_800140B4(void *arg0, u8 arg1);


void fn_800142B0(s32 arg0);


s32 fn_800142B8(void);


void fn_800142C0(s32 *arg0, s16 *arg1);


s32 fn_800142D4(s32 arg0);


void fn_800142E4(void);


s32 fn_80014310(void *arg0);


s32 fn_8001434C(void *arg0);


s32 fn_80014398(void *arg0);


s32 fn_80014400(void *arg0);


s32 fn_80014468(void *arg0);


s32 fn_800144D0(void *arg0);


s32 fn_8001451C(void *arg0);


s32 fn_80014558(void *arg0);


s32 fn_80014594(void *arg0);


s32 fn_800145E0(void *arg0);


s32 fn_8001462C(void *arg0);


s32 fn_80014690(void *arg0);


extern s32 fn_8006785C(s16, s32, void *);
s32 fn_800146E8(void *arg0);


s32 fn_8001473C(void *arg0);


#pragma push
#pragma opt_common_subs off
void fn_80014790(void) {
    s32 DVDGetDriveStatus(void);
    s32 DVDCheckDisk(void);
    void PADControlMotor(s32, s32);
    void fn_800B28DC(void);
    void fn_800B27BC(void);
    void OSSuspendThread(s32);
    s32 fn_801FBC30(s32);
    s32 fn_801FBAD4(s8 *arg0);
    s32 fn_801FB9E0(s32);
    void fn_8006E748(void);
    void GXSetFog(s32, void *, f32, f32, f32, f32);
    void GXSetColorUpdate(s32);
    void GXSetAlphaUpdate(s32);
    void GXSetZMode(s32, s32, s32);
    void GXSetZCompLoc(s32);
    void GXSetAlphaCompare(s32, s32, s32, s32, s32);
    void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
    void GXSetProjection(void *, s32);
    void GXSetCullMode(s32);
    void PSMTXIdentity(void *);
    void GXLoadPosMtxImm(void *, s32);
    void GXLoadNrmMtxImm(void *, s32);
    void GXSetCurrentMtx(s32);
    void GXSetBlendMode(s32, s32, s32, s32);
    void GXClearVtxDesc(void);
    void GXSetVtxDesc(s32, s32);
    void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
    void GXSetNumChans(s32);
    void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
    void GXSetChanMatColor(s32, void *);
    void GXSetNumTevStages(s32);
    void GXSetTevOrder(s32, s32, s32, s32);
    void GXSetTevOp(s32, s32);
    void GXSetNumTexGens(s32);
    void GXSetTexCoordGen2(s32, s32, s32, s32, s32, s32);
    void GXBegin(s32, s32, s32);
    u32 *fn_8018D900(s32);
    void fn_801FB5D8(void *, s32, f32, f32, f32, f32);
    void fn_8006E660(void);
    void VIWaitForRetrace(void);
    void fn_80025970(void);
    void fn_8005AE78(void);
    extern u8 *lbl_80367240;
    extern u8 lbl_803671B0;
    extern u32 lbl_80367110;
    extern s32 lbl_803671B4;
    extern u32 lbl_8036C400;
    extern u32 lbl_80368C48;
    extern f64 lbl_80368C68;

    f32 ortho[4][4];
    f32 mtx[3][4];
    u32 clearColor;
    u32 uiColor;
    u32 matColor;
    s32 code;
    s32 status;
    s32 tmp28;
    s32 tmp29;
    s32 tmp30;
    f32 fw;
    f32 fh;
    f32 scale;
    f32 a60;
    f32 a64;

    for (;;) {
        code = -1;
        status = DVDGetDriveStatus();
        switch (status + 1) {
        case 6: code = 0; break;
        case 5: code = 1; break;
        case 7: code = 2; break;
        case 12: code = 3; break;
        case 0: code = 4; break;
        }

        if (code >= 0) {
            if (DVDCheckDisk() == 0) {
                lbl_803671B0 = 1;
                PADControlMotor(lbl_80367240[0x1C], 2);
                goto after_ka;
            }
        }
        if (code < 0) {
            if (DVDCheckDisk() != 0) {
                lbl_803671B0 = 0;
            }
        }
    after_ka:

        if (code >= 0) {
            fn_800B28DC();
        } else {
            fn_800B27BC();
        }

        if (lbl_80367110 & 0x100) {
            lbl_803671B0 = 0;
        }

        if (lbl_803671B0 != 0 && code >= 0) {
            if (status == -1) {
                OSSuspendThread(lbl_803671B4);
            }
            tmp28 = fn_801FBC30(code);
            tmp29 = fn_801FBAD4((s8 *)tmp28);
            tmp30 = fn_801FB9E0(tmp28);
            fn_8006E748();
            {
                f32 z = (lbl_80368C4C);
                clearColor = lbl_8036C400;
                GXSetFog(0, &clearColor, z, z, z, z);
            }
            GXSetColorUpdate(1);
            GXSetAlphaUpdate(1);
            GXSetZMode(1, 3, 1);
            GXSetZCompLoc(1);
            GXSetAlphaCompare(7, 0, 1, 7, 0);
            C_MTXOrtho(ortho, (lbl_80368C4C), (lbl_80368C50), (lbl_80368C4C), (lbl_80368C54), (lbl_80368C4C), (lbl_80368C58));
            GXSetProjection(ortho, 1);
            GXSetCullMode(0);
            PSMTXIdentity(mtx);
            GXLoadPosMtxImm(mtx, 0);
            GXLoadNrmMtxImm(mtx, 0);
            GXSetCurrentMtx(0);
            GXSetBlendMode(1, 4, 5, 0);
            GXClearVtxDesc();
            GXSetVtxDesc(9, 1);
            GXSetVtxAttrFmt(0, 9, 1, 3, 0);
            GXSetNumChans(1);
            GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
            matColor = lbl_80368C48;
            GXSetChanMatColor(4, &matColor);
            GXSetNumTevStages(1);
            GXSetTevOrder(0, 0, 0, 4);
            GXSetTevOp(0, 4);
            GXSetNumTexGens(1);
            GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
            GXBegin(0x80, 0, 4);
            {
#if TARGET_PC
                volatile s16 *fifo = (volatile s16 *)0xCC008000;   /* every store counts */
#else
                s16 *fifo = (s16 *)0xCC008000;
#endif
                s16 z = 0;
                s16 a = 0x5A;
                s16 b = 0x260;
                s16 c = 0x1C0;
                *fifo = z;
                *fifo = z;
                *fifo = a;
                *fifo = b;
                *fifo = z;
                *fifo = a;
                *fifo = b;
                *fifo = c;
                *fifo = a;
                *fifo = z;
                *fifo = c;
                *fifo = a;
            }
            uiColor = *fn_8018D900(1);
            fn_801FB5D8(&uiColor, tmp28,
                        (f32)(s32)(0x260 - tmp29) * lbl_80368C5C,
                        (f32)(s32)(0x1C0 - tmp30) * lbl_80368C5C,
                        lbl_80368C60,
                        lbl_80368C64);
            fn_8006E660();
            if (status == -1) {
                /* suspended the main thread above: hang here (the draft ran fn_80025970 only
                   in this case and returned to the loop) */
                for (;;) {
                    VIWaitForRetrace();
                }
            }
            fn_80025970();
            fn_8005AE78();
        } else {
            if (lbl_803671B0 != 0) {
                fn_8005AE78();
            }
            VIWaitForRetrace();
        }
    }
}
#pragma pop

#pragma global_optimizer off
void main(void) {
    u32 OSGetTick(void);
    void ConsolePrintf(char *, ...);
    void ConsoleClear(void);
    void ConsoleSetWindow(s32, s32, s32, s32, s32);
    void ConsoleInit(s32, s32);
    void fn_80005C18(void);
    void fn_80005C60(void);
    void fn_80006314(void);
    void fn_80006754(void);
    void fn_80007B04(void);
    void fn_80008B94(void);
    void fn_8000A280(void);
    void fn_8000A284(f32, f32, f32, f32);
    void fn_8000A2A8(u32);
    void fn_8000A860(s32, s32, s32);
    void fn_8000C194(s32);
    void fn_8000CC88(void);
    void fn_8000CD80(s32);
    void fn_8000CF4C(u32);
    void fn_8000D5C8(void);
    void fn_80010FF0(void);
    void fn_800142E4(void);
    void fn_80014790(void);
    void fn_80014EA8(void);
    void fn_80025970(void);
    void fn_80025BA0(void);
    void fn_8005AE78(void);
    void fn_8005BCF0(void);
    void fn_80066124(s32);
    void fn_800675E8(s32);
    void fn_80067DA4(s32);
    void fn_80067EDC(s32);
    void fn_8006E568(u32);
    void fn_8006E660(void);
    void fn_8006E748(void);
    void fn_80078DF8(void);
    void fn_800895B8(void);
    void fn_8009B738(s32, s32);
    void fn_8009B900(s32, s32);
    void fn_8009CF28(void);
    void fn_8009D0E8(s32, s32);
    void fn_8009D95C(s32, s32);
    void fn_8009E588(void);
    void fn_8009E5B4(void);
    void fn_8009E5F8(void);
    void fn_8009E6B4(void);
    void fn_8009E6F0(void);
    void fn_8009E71C(void);
    void fn_8009E774(void);
    void fn_8009E7A0(void);
    void fn_8009E7DC(void);
    void fn_8009E808(void);
    void fn_8009E844(void);
    void fn_8009E9A0(void);
    void fn_8009E9D0(void);
    void fn_8014702C(u8);
    void fn_801C9460(void);
    void fn_801ED52C(s32);
    void fn_801FBC48(void);
    void LCEnable(void);
    s32 OSGetCurrentThread(void);
    void OSYieldThread(void);
    void OSCreateThread(void *, void *, s32, void *, s32, s32, s32);
    void OSResumeThread(void *);
    void GXSetAlphaUpdate(s32);
    void strcpy(void *, void *);
    void EXIGetType(s32, s32, void *);
    extern u8 lbl_802AEE40[];
    extern char lbl_80268000[];
    extern s32 lbl_803671B4;
    extern u8 lbl_803671B8;
    extern u8 lbl_803671B0;
    extern s32 lbl_803682A4;
    extern u8 lbl_80367700;
    extern u8 lbl_80367701;
    extern u8 lbl_80367702;
    extern u8 lbl_80367704;
    extern u8 lbl_80367705;
    extern u8 lbl_80367706;

    s32 sp8;
    s32 tmp;
    u8 *stack;
    u8 *base = lbl_802AEE40;

    lbl_803671B4 = OSGetCurrentThread();
    LCEnable();
    fn_80025BA0();
    fn_801C9460();
    fn_8006E568(5);
    fn_801FBC48();
    stack = base + 0x1698;
    OSCreateThread(base + 0x1380, fn_80014790, 0, (u8 *)((u32)stack + 0x1000), 0x1000, 0x10, 1);
    OSResumeThread(base + 0x1380);
    fn_8000D5C8();
    fn_8005BCF0();
    fn_80006314();
    ConsoleInit(0, 0x800);
    ConsoleSetWindow(0x10, 0x20, 0x240, 0x1A0, 0x10);
    ConsoleClear();
    base[0x1320] = 0;
    strcpy(base + 0x1360, lbl_80268000);
    ConsolePrintf(lbl_80268000 + 7,
                *(s8 *)0x80000000, *(s8 *)0x80000001, *(s8 *)0x80000002,
                *(s8 *)0x80000003, *(s8 *)0x80000004, *(s8 *)0x80000005);
    EXIGetType(0, 2, &sp8);
#if TARGET_PC /* FE9_RNG_SEED=N: a fixed seed for both random generators (test runs; the console
   seeds them from OSGetTick, so generic units' biorhythm phases differ per boot) */
    {
        char *getenv(const char *);
        unsigned long strtoul(const char *, char **, int);
        const char *seed = getenv("FE9_RNG_SEED");
        u32 tick = seed ? (u32)strtoul(seed, 0, 0) : OSGetTick();
        fn_8000CF4C(tick);
        fn_8000CD80(seed ? tick : OSGetTick());
    }
#else
    fn_8000CF4C(OSGetTick());
    fn_8000CD80(OSGetTick());
#endif
    fn_8000CC88();
    fn_800142E4();
    fn_80078DF8();
    fn_800895B8();
    fn_80005C18();
    fn_8000A2A8(0);
    fn_8000A284((lbl_80368C64), (lbl_80368C70), (lbl_80368C74), (lbl_80368C4C));
    fn_80010FF0();
    fn_8000A280();
    lbl_803671B8 = 0;
    fn_8014702C(0);
    stack = base + 0x318;
    OSCreateThread(base + 0, fn_80014EA8, 0, (u8 *)((u32)stack + 0x1000), 0x1000, 0x10, 1);
    OSResumeThread(base + 0);
    OSYieldThread();
    fn_801ED52C(0);
    fn_80005C60();
    fn_80008B94();
    for (;;) {
        while (lbl_803671B0) {
            OSYieldThread();
        }
        tmp = lbl_803682A4;
        if (tmp & 2) {
            lbl_803682A4 = tmp & ~2;
            fn_80066124(0);
        } else {
            fn_8009E9D0();
            fn_8006E748();
            fn_8000C194(5);
            GXSetAlphaUpdate(0);
            fn_8009E7DC();
            fn_800675E8(0);
            fn_8009E7A0();
            if (lbl_80367701) {
                fn_8009D95C(0x10, 0x188);
            }
            if (lbl_80367702) {
                fn_8009D0E8(0x160, 0x10);
            }
            if (lbl_80367704) {
                fn_8009CF28();
            }
            if (lbl_80367705) {
                fn_8009B900(0x100, 0x10);
            }
            if (lbl_80367700) {
                fn_8000A860(0x10, 0x10, 0xC);
            }
            if (lbl_80367706) {
                fn_8009B738(0xB8, 0x188);
            }
            fn_8009E5F8();
            fn_80067EDC(0);
            fn_8009E774();
            fn_80007B04();
            fn_8009E71C();
            fn_80067DA4(0);
            fn_8000C194(6);
            fn_8000C194(7);
            fn_8009E6F0();
            fn_8009E6B4();
            tmp = lbl_803682A4;
            if (tmp & 4) {
                lbl_803682A4 = tmp & ~4;
                lbl_803682A4 = lbl_803682A4 | 2;
            }
        }
        fn_8009E5B4();
        fn_80025970();
        fn_80008B94();
        fn_8009E844();
#if TARGET_PC /* checkpoints (port/dol-extra/restart.cpp) */
        {
            void fe9_restart_tick(void);
            fe9_restart_tick();
        }
#endif
        fn_8000C194(2);
        fn_8000C194(3);
        fn_8000C194(4);
        fn_8009E808();
        fn_8009E9A0();
        fn_8009E588();
        GXSetAlphaUpdate(1);
        if (!(lbl_803682A4 & 2)) {
            fn_8006E660();
        }
        fn_80006754();
        fn_8005AE78();
    }
}
u8 fn_80014E70(void);


void fn_80014E78(void);


extern u8 lbl_803671B8;
extern s32 lbl_803671B4;
void fn_80014EA8(void);
#pragma optimization_level 3
s32 fn_80014EDC(u32 arg0);
#pragma optimization_level reset
void fn_80014F30(void *arg0, s32 arg1);


void fn_80014F94(void *arg0, s32 arg1);


void *fn_80014FF8(void *ctrl);


/* True if this unit-list command can run: phase 0, and the allegiance list is large enough. */
s32 fn_8001512C(u8 *cmd);


void fn_8001520C(void *arg0, u8 arg1);


/* Walk a unit list and grant support points to same-faction partners under the rank cap. */
void fn_80015234(void **listHead);


void fn_800152F8(s8 arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4, s8 arg5, s8 arg6, s8 arg7, void *arg_sp8);
#pragma global_optimizer off
/* Clear an 8-byte allegiance mask, then set bits by mode vs the current phase allegiance (0=self, 1=hostile/rel==1, 2=non-hostile, 3=0-3, 4=0+5, 5=all). */
void fn_80015320(u8 mode, u8 *mask);


char *fn_80015574(s32 arg0);
#pragma global_optimizer reset
s32 fn_80015610(void *arg0, void *arg1);


s32 fn_80015648(u8 arg0, u8 arg1);


s32 fn_80015680(void **arg0);


void fn_800156A0(void *arg0, void *arg1);


void fn_80015718(void *arg0, void *arg1);
#pragma optimization_level 3
void fn_800157DC(void *arg0, void *arg1);
#pragma optimization_level reset
void fn_800158A0(void *arg0);


void fn_8001594C(void *arg0, s8 arg1);


void fn_80015960(s32 arg0);


void fn_8001598C(void);


/* Tick E_DispLoadWhole: clear when all units' display resources are ready, or after timeout. */
void fn_80015A2C(void *proc);


void fn_80015B00(void *arg0);


void fn_80015C18(void);


void fn_80015CBC(void);


void fn_80015D54(void);


void fn_80015DEC(void);


/* Draw map units (shadows/models/icons) for allegiances 0-3 unless suppressed by game flags. */
void fn_80015ED4(void);


void fn_80015FA4(void);


void fn_800160D4(void);


void fn_80016180(void);


void fn_8001621C(void);


void fn_800162B8(void);


void fn_80016358(void);


void fn_800163F8(void);


void fn_80016498(void);
#pragma global_optimizer off
#pragma use_lmw_stmw on
void fn_80016538(void);
#pragma global_optimizer on
#pragma use_lmw_stmw off
void fn_80016628(s32 arg0);
#pragma use_lmw_stmw reset
void fn_800167E4(void *arg0);


void *fn_800169A8(void *arg0, s16 arg1);
#pragma opt_lifetimes off
void fn_80016A3C(s32 arg0);
#pragma opt_lifetimes on
s32 fn_80016A9C(s32 arg0);


void fn_80016ADC(void);


void *fn_80016B7C(u32 arg0);


void *fn_80016BDC(const char *name);
#pragma optimization_level 3
void fn_80016C58(void);
#pragma optimization_level reset
void fn_80016DE0(void);
#pragma dont_inline on
#pragma global_optimizer off
#include "common.h"
#include "common.h"

extern void* lbl_80367190;
extern u16 lbl_80367196;
extern s32 lbl_803671A8;
#include "common.h"
extern u32 lbl_802CA264[];
extern u32 lbl_80330708[];
#include "global.h"
#include "common.h"
extern s32 lbl_80367184;
extern s32 lbl_8036718C;
extern void *lbl_80367180;
extern s32 lbl_803671A4;
extern s32 lbl_80367198;
