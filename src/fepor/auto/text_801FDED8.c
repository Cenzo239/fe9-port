// Cut from fepor-decomp unit auto__text_801FC634.c (tools/cut_fepor.py).
/* Functions from 0x801FC634 to 0x8022C1E8, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC
#include "fe9/calm.h"   /* weather at normal tempo in turbo */
#else
#define CALM_SPEED(x) x
#endif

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
static u32 lbl_803392E8[8];
static u32 lbl_80339308[8];
#if TARGET_PC
/* inside the .bss object lbl_80339308 (FaceResMan): one shared object on the host too,
   defined in src/game/r801FC634 (a private copy per TU kept the face cache refcounts from dropping) */
extern s16 lbl_80339328[8];
#else
static s16 lbl_80339328[8];
#endif
#if TARGET_PC
/* inside the .bss object lbl_80339308 (FaceResMan): one shared object on the host too,
   defined in src/game/r801FC634 (a private copy per TU kept the face cache refcounts from dropping) */
extern s16 lbl_80339338[8];
#else
static s16 lbl_80339338[8];
#endif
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
void fn_801FDED8(void *proc)
{
    void fn_80007698(u8);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009F90(s32, s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void fn_8000C60C(void *);
    extern s32 lbl_80368418;
    extern f32 lbl_8036BADC;
    extern f32 lbl_8036BAE0;

    s32 active;
    s32 z;
    void *self;
    s8 size;

    active = 0;
    self = proc;
    if (*(s16 *)((u8 *)proc + 0x30) >= 0) {
        z = 0x50;
        active = 1;
        if (*(s8 *)((u8 *)self + 0x32) < 8) {
            z = 0x6E;
        }
        fn_8000A258();
        fn_80009D74(lbl_8036BADC, lbl_8036BADC, (f32)z, lbl_8036BAE0);
        fn_80009F90(lbl_80368418, 7, 0x10);
        fn_8000A248();
        fn_80007898(1);
        size = *(s8 *)((u8 *)self + 0x32);
        fn_800077D8((f32)(*(s32 *)((u8 *)self + 0x34) >> 16),
                       (f32)(*(s32 *)((u8 *)self + 0x38) >> 16), (f32)size, (f32)size);
        fn_80007698(*(u8 *)((u8 *)self + 0x33));
        fn_80007884();
        *(s32 *)((u8 *)self + 0x34) = *(s32 *)((u8 *)self + 0x34) + CALM_SPEED(*(s32 *)((u8 *)self + 0x3C));
        *(s32 *)((u8 *)self + 0x38) = *(s32 *)((u8 *)self + 0x38) + CALM_SPEED(*(s32 *)((u8 *)self + 0x40));
        if (*(s32 *)((u8 *)self + 0x34) < (s32)0xFFF80000) {
            *(s32 *)((u8 *)self + 0x34) = 0x02600000;
        }
        if (*(s32 *)((u8 *)self + 0x34) > (s32)0x02610000) {
            *(s32 *)((u8 *)self + 0x34) = (s32)0xFFF90000;
        }
        if (*(s32 *)((u8 *)self + 0x38) > (s32)0x01220000) {
            *(s16 *)((u8 *)self + 0x30) = -1;
        }
    }
    if (*(s16 *)((u8 *)self + 0x44) >= 0) {
        z = 0x50;
        active += 1;
        if (*(s8 *)((u8 *)self + 0x46) < 8) {
            z = 0x6E;
        }
        fn_8000A258();
        fn_80009D74(lbl_8036BADC, lbl_8036BADC, (f32)z, lbl_8036BAE0);
        fn_80009F90(lbl_80368418, 7, 0x10);
        fn_8000A248();
        fn_80007898(1);
        size = *(s8 *)((u8 *)self + 0x46);
        fn_800077D8((f32)(*(s32 *)((u8 *)self + 0x48) >> 16),
                       (f32)(*(s32 *)((u8 *)self + 0x4C) >> 16), (f32)size, (f32)size);
        fn_80007698(*(u8 *)((u8 *)self + 0x47));
        fn_80007884();
        *(s32 *)((u8 *)self + 0x48) = *(s32 *)((u8 *)self + 0x48) + CALM_SPEED(*(s32 *)((u8 *)self + 0x50));
        *(s32 *)((u8 *)self + 0x4C) = *(s32 *)((u8 *)self + 0x4C) + CALM_SPEED(*(s32 *)((u8 *)self + 0x54));
        if (*(s32 *)((u8 *)self + 0x48) < (s32)0xFFF80000) {
            *(s32 *)((u8 *)self + 0x48) = 0x02600000;
        }
        if (*(s32 *)((u8 *)self + 0x48) > (s32)0x02610000) {
            *(s32 *)((u8 *)self + 0x48) = (s32)0xFFF90000;
        }
        if (*(s32 *)((u8 *)self + 0x4C) > (s32)0x01220000) {
            *(s16 *)((u8 *)self + 0x44) = -1;
        }
    }
    if (*(s16 *)((u8 *)self + 0x58) >= 0) {
        z = 0x50;
        active += 1;
        if (*(s8 *)((u8 *)self + 0x5A) < 8) {
            z = 0x6E;
        }
        fn_8000A258();
        fn_80009D74(lbl_8036BADC, lbl_8036BADC, (f32)z, lbl_8036BAE0);
        fn_80009F90(lbl_80368418, 7, 0x10);
        fn_8000A248();
        fn_80007898(1);
        size = *(s8 *)((u8 *)self + 0x5A);
        fn_800077D8((f32)(*(s32 *)((u8 *)self + 0x5C) >> 16),
                       (f32)(*(s32 *)((u8 *)self + 0x60) >> 16), (f32)size, (f32)size);
        fn_80007698(*(u8 *)((u8 *)self + 0x5B));
        fn_80007884();
        *(s32 *)((u8 *)self + 0x5C) = *(s32 *)((u8 *)self + 0x5C) + CALM_SPEED(*(s32 *)((u8 *)self + 0x64));
        *(s32 *)((u8 *)self + 0x60) = *(s32 *)((u8 *)self + 0x60) + CALM_SPEED(*(s32 *)((u8 *)self + 0x68));
        if (*(s32 *)((u8 *)self + 0x5C) < (s32)0xFFF80000) {
            *(s32 *)((u8 *)self + 0x5C) = 0x02600000;
        }
        if (*(s32 *)((u8 *)self + 0x5C) > (s32)0x02610000) {
            *(s32 *)((u8 *)self + 0x5C) = (s32)0xFFF90000;
        }
        if (*(s32 *)((u8 *)self + 0x60) > (s32)0x01220000) {
            *(s16 *)((u8 *)self + 0x58) = -1;
        }
    }
    if (active == 0) {
        fn_8000C60C(self);
    }
}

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
void fn_801FFF30(void);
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


static f32 Unit01[2] = {
    0.0f,
    1.0f};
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

