// Cut from fepor-decomp unit auto__text_801FC634.c (tools/cut_fepor.py).
/* Functions from 0x801FC634 to 0x8022C1E8, found by decomp-toolkit. */
#include "common.h"

#include <dolphin/os.h>
extern s32 lbl_803682F0;
extern s32 fn_80013E50(s32);
extern s32 fn_80013E60(s32, s32);
extern s32 fn_80013E74(void*, s32);

/* From Dolphin SDK's vec.c, handwritten PSVECCrossProduct function*/
 void PSVECCrossProduct(f32 *a, f32 *b, f32 *out);



extern s32 PreCB;
extern void (*lbl_803685E8)(void);
extern void* PostCB;
extern void* PositionCallback;
extern void* encoderType;
extern void* displayOffsetH;
extern void* changeMode;
extern void* lbl_8036862C;
extern void* changed;
extern void* lbl_80368634;
extern void* shdwChangeMode;
extern void* lbl_8036863C;
extern void* shdwChanged;
extern void* lbl_80368644;
extern void* CurrTiming;
extern void* CurrTvMode;
extern void* NextBufAddr;
extern void* CurrBufAddr;

u8 ErrorCode2Num(s32);

extern u8 lbl_802820B8[];
extern u32 lbl_80368448;

#pragma force_active on
extern u32 lbl_803392E8[8];
extern u32 lbl_80339308[8];
extern s16 lbl_80339328[8];
extern s16 lbl_80339338[8];
#pragma force_active reset

void fn_801FC634(u32 arg0, f32 farg0);


void fn_801FC6E0(u32 arg0, f32 farg0);


void fn_801FC790(void *arg0);


void fn_801FC95C(void);


/* Create an extended falling-particle FX process (dual sprites) and load its texture. */
void fn_801FC980(u32 parent, f32 scale);
#pragma push
#pragma optimization_level 4
void fn_801FCA78(void *arg0);
#pragma pop
void fn_801FCC44(void);


void fn_801FCC68(s32 arg0);
#pragma use_lmw_stmw on
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
static inline void *Particle_FindFree(void **base) {
    s32 j;
    s32 offset;
    for (j = 0, offset = 0; j < 1024; j++, offset += 16) {
        if (*(s16 *)((u8 *)*base + offset + 12) == 0)
            return (u8 *)*base + j * 16;
    }
    return NULL;
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_801FCCA0(void *self);
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_common_subs on
void fn_801FD3B4(void *arg0);
#pragma pop

void fn_801FDA08(void *arg0);


extern s32 lbl_803679F0;
void fn_801FDA40(void);
#pragma global_optimizer off
#pragma use_lmw_stmw on
/* Create a falling-particle controller and fill free process slots with randomized 3-particle procs. */
void fn_801FDA70(void *parent);


void fn_801FDC78(void *arg0);
#pragma use_lmw_stmw reset
#pragma global_optimizer reset

void fn_801FDE64(void);


void fn_801FDE88(void);


void fn_801FDEB8(void *);


/* Draw and advance up to three falling Prim2D particles; unlink the process when none remain. */
void fn_801FDED8(void *proc);


extern u16 lbl_8029B634[10];
s32 fn_801FE32C(void);


void *fn_801FE360(void);


void fn_801FE3DC(void *arg0);


s32 fn_801FE430(void);


void fn_801FE444(void);
#pragma opt_common_subs off
void fn_801FE488(void *arg0);
#pragma opt_common_subs reset
void fn_801FE520(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_801FE5B0(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma global_optimizer on
#pragma opt_common_subs on
#pragma opt_propagation on
static inline s32 Ui_PanelOffset(s32 distance, s32 adjustment) {
    return distance + adjustment;
}


#pragma push
#pragma optimization_level 4
#pragma global_optimizer on
#pragma opt_common_subs on
void fn_801FE84C(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 *arg4);
#pragma pop

void fn_801FEF30(void *arg0);


void fn_801FEF44(void *arg0);


void fn_801FEF58(void *arg0);


s32 fn_801FEF6C(void);


void *fn_801FEFA0(void);


void fn_801FEFF8(void *arg0);


s32 fn_801FF04C(void);


void fn_801FF060(void *arg0);
#pragma global_optimizer off
void fn_801FF0F8(void *arg0);


void fn_801FF190(s32 arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma global_optimizer reset
void fn_801FF2D0(void);


void fn_801FF33C(void);


void *fn_801FF340(void *arg0, s16 arg1);


void fn_801FF3AC(void *arg0);
#pragma cplusplus on
extern "C" void fn_801FF3E8(void *arg0, void *arg1);

extern "C" void fn_801FF480(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma cplusplus on
extern "C" void fn_801FF50C(void *arg0);
#pragma cplusplus reset
#pragma cplusplus on
#pragma cplusplus reset
#pragma pop
    struct CursorTextObject {
        virtual void v0() = 0;
        virtual void *v1() = 0;
    };
    struct CursorWidget {
        u8 pad[4];
        virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
        virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
        virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
        virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
        virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
        virtual s16 v20() = 0;
        virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0;
        virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0;
        virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0;
        virtual void v33() = 0; virtual void v34() = 0;
        virtual s16 v35() = 0;
        virtual void v36() = 0; virtual void v37() = 0;
        virtual s16 v38() = 0;
    };
struct CursorTexture { u8 buf[0x20]; u16 w,h; };
#pragma push
#pragma optimization_level 4
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_propagation off
extern "C" void fn_801FF6B8(void *arg0, void *arg1);
#pragma pop
#pragma cplusplus off
s32 fn_801FFD00(const char *fmt, ...);


s32 fn_801FFD54(void);


s32 fn_801FFD5C(void);


s32 fn_801FFD64(void);


s32 fn_801FFD6C(void);


s32 fn_801FFD74(void);


void fn_801FFD7C(s32 arg0);


/* Draw a dim fullscreen overlay and the save-migration progress lines. */
void fn_801FFDA8(void);


void fn_801FFE8C(void);


void fn_801FFEB0(s32 arg0);


void fn_801FFF08(s32 arg0);
#pragma use_lmw_stmw on
#pragma optimization_level 2
/* Convert any 2004-12-16 saves (MDST layouts) to the current format; repeat until none left. */
void fn_801FFF30(void) {
    void fn_800C426C(void *);
    void *MemAlloc(s32, void *, s32);
    void *fn_801E2568(s32 *, s32);
    void *fn_801E2580(s32 *, s32);
    void fn_801E4194(void *);
    u8 fn_801E4268(void *);
    void *memcpy(void *, void *, u32);
    void *memset(void *, s32, u32);
    extern u8 lbl_80282008[];
    extern s32 lbl_803682F0;
    extern s32 lbl_80368440;

    s32 converted;
    s32 i;
    s32 j;
    void *largeSlot;
    void *smallBuf;
    u8 smallOk;
    void *largeBuf;
    u8 largeOk;

    lbl_80368440 = 0;
    do {
        converted = 0;
        i = 0;
        do {
            j = (s32)fn_801E2580(&lbl_803682F0, i);
            if ((void *)j != NULL && fn_801E4268((void *)j) != 0) {
                switch (*(s32 *)((u8 *)(void *)j + 0x44)) {
                case SAVE_VER_20041216:
                    smallOk = 0;
                    smallBuf = MemAlloc(0x4000, lbl_80282008 + 0x91, 0);
                    if ((s32)*(u8 *)((u8 *)(void *)j + 0x230) == 0x4D &&
                        (s32)*(u8 *)((u8 *)(void *)j + 0x231) == 0x44 &&
                        (s32)*(u8 *)((u8 *)(void *)j + 0x232) == 0x53 &&
                        (s32)*(u8 *)((u8 *)(void *)j + 0x233) == 0x54) {
                        memcpy(smallBuf, (void *)j, 0x170);
                        memset((u8 *)smallBuf + 0x170, 0, 0x140);
                        memcpy((u8 *)smallBuf + 0x2B0, (u8 *)(void *)j + 0x210, 0x3D50);
                        memcpy((void *)j, smallBuf, 0x4000);
                        fn_801E4194((void *)j);
                        smallOk = 1;
                    } else if ((s32)*(u8 *)((u8 *)(void *)j + 0x2D0) == 0x4D &&
                               (s32)*(u8 *)((u8 *)(void *)j + 0x2D1) == 0x44 &&
                               (s32)*(u8 *)((u8 *)(void *)j + 0x2D2) == 0x53 &&
                               (s32)*(u8 *)((u8 *)(void *)j + 0x2D3) == 0x54) {
                        fn_801E4194((void *)j);
                        smallOk = 1;
                    }
                    fn_800C426C(smallBuf);
                    break;
                default:
                    smallOk = 0;
                    break;
                }
                if (smallOk != 0) {
                    converted += 1;
                    lbl_80368440 += 1;
                }
            }
            i += 1;
        } while (i < 6);
        j = 0;
        do {
            largeSlot = fn_801E2568(&lbl_803682F0, j);
            if (largeSlot != NULL && fn_801E4268(largeSlot) != 0) {
                switch (*(s32 *)((u8 *)largeSlot + 0x44)) {
                case SAVE_VER_20041216:
                    largeOk = 0;
                    largeBuf = MemAlloc(0x6000, lbl_80282008 + 0x91, 0);
                    if ((s32)*(u8 *)((u8 *)largeSlot + 0x230) == 0x4D &&
                        (s32)*(u8 *)((u8 *)largeSlot + 0x231) == 0x44 &&
                        (s32)*(u8 *)((u8 *)largeSlot + 0x232) == 0x53 &&
                        (s32)*(u8 *)((u8 *)largeSlot + 0x233) == 0x54) {
                        memcpy(largeBuf, largeSlot, 0x170);
                        memset((u8 *)largeBuf + 0x170, 0, 0x140);
                        memcpy((u8 *)largeBuf + 0x2B0, (u8 *)largeSlot + 0x210, 0x5D50);
                        memcpy(largeSlot, largeBuf, 0x6000);
                        fn_801E4194(largeSlot);
                        largeOk = 1;
                    } else if ((s32)*(u8 *)((u8 *)largeSlot + 0x2D0) == 0x4D &&
                               (s32)*(u8 *)((u8 *)largeSlot + 0x2D1) == 0x44 &&
                               (s32)*(u8 *)((u8 *)largeSlot + 0x2D2) == 0x53 &&
                               (s32)*(u8 *)((u8 *)largeSlot + 0x2D3) == 0x54) {
                        fn_801E4194(largeSlot);
                        largeOk = 1;
                    }
                    fn_800C426C(largeBuf);
                    break;
                default:
                    largeOk = 0;
                    break;
                }
                if (largeOk != 0) {
                    converted += 1;
                    lbl_80368440 += 1;
                }
            }
            j += 1;
        } while (j < 2);
    } while (converted != 0);
}
#pragma optimization_level reset
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void fn_802001F8(u32 arg0, s32 arg1);
#pragma use_lmw_stmw reset

#pragma global_optimizer off
void fn_80200270(void *arg0);
#pragma global_optimizer reset
u32 fn_802002F0(void *arg0);
#pragma use_lmw_stmw on
void fn_802003FC(void);


M2C_UNK fn_8000CAF0(s32 *, s32, s16 *, s16 *, s32 *, s32 *);
void fn_80200494(void);
#pragma use_lmw_stmw reset

extern u16 lbl_8029B7FC[10];
s32 fn_8020055C(void);


void *fn_80200590(void);


void fn_8020060C(void *arg0);


s32 fn_80200660(void);


void fn_80200674(void);
#pragma opt_common_subs off
void fn_802006B8(void *arg0);
#pragma opt_common_subs reset
void fn_80200750(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_802007E0(void *arg0);
#pragma pop
void fn_80200A7C(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 *arg4);
#pragma use_lmw_stmw reset

void fn_80201160(void *arg0);


void fn_80201174(void *arg0);


void fn_80201188(void *arg0);


extern u16 lbl_8029B7A4[10];
s32 fn_8020119C(void);


void *fn_802011D0(void);


void fn_80201228(void *arg0);


s32 fn_8020127C(void);


void fn_80201290(void *arg0);
#pragma opt_common_subs off
void fn_80201328(void *arg0);
#pragma push
#pragma cplusplus on
extern "C" void fn_802013C0(s32 arg0);
#pragma cplusplus off
#pragma pop
void fn_80201534(void);
#pragma opt_common_subs reset

void fn_802015A0(void);


void *fn_802015A4(void *arg0, s16 arg1);


void fn_80201610(void *arg0);
#pragma cplusplus on
extern "C" void fn_8020164C(void *arg0, void *arg1);
#pragma cplusplus off
s32 fn_802016E4(void);
#pragma cplusplus on
extern "C" void fn_802016EC(void *arg0);
#pragma push
#pragma opt_strength_reduction off
extern "C" void fn_80201778(void *arg0);
#pragma pop
extern "C" void fn_8020197C(void *arg0, void *arg1);
#pragma global_optimizer reset
#pragma dont_inline reset

void PSMTXIdentity(f32 m[3][4]);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

typedef f32 Mtx[3][4];
asm void PSMTXCopy(const register Mtx src, register Mtx dst);


extern f32 Unit01[2];
asm void PSMTXConcat(const register Mtx a, const register Mtx b, register Mtx ab);


void PSMTXTranspose(f32 *src, f32 *dst);


asm u32 PSMTXInverse(const register Mtx src, register Mtx inv);


asm u32 PSMTXInvXpose(const register Mtx src, register Mtx invX);


extern void *IDShouldBe_8036859C;
extern void *cbForStateCheckID3;
extern void DVDLowAudioBufferConfig(u8, u32, void *);

extern u8 lbl_80289EB8[16];
#include "common.h"
#include <dolphin/os.h>
extern s32 lbl_803682F0;
extern s32 fn_80015A14(void);
#include "common.h"
#include <dolphin/os.h>
extern s32 lbl_8036841C;
extern s32 lbl_80368420;
extern s32 lbl_80368424;
extern s32 lbl_80368428;
extern s32 lbl_8036842C;
extern u8 lbl_80368430;
extern u8 lbl_80368431;
extern f32 lbl_8036BADC;
extern f32 lbl_8036BAE0;
#include "global.h"

extern u16 lbl_803682A4;

