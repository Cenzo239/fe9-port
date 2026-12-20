#include "m2c_prelude.h"

#pragma use_lmw_stmw on

void OSYieldThread(void);
void fn_80258D74(void *cb, s32 size);
void fn_80258D94(void *, u8, s32, void *, void *);
void fn_800B2DE4(void);
void fn_800B33FC(void);

typedef struct SoundSys_800B47F0 {
    u8 pad00[0x04];
    void *x04;
    void *x08;
    u8 pad0C[0x18];
    void *x24;
    void *x28;
    u8 pad2C[0x18];
    void *x44;
    void *x48;
    u8 pad4C[0x78];
    s32 xC4;
    u8 padC8[0x37C];
    void *x444;
    void *x448;
    u8 pad44C[0x2294];
} SoundSys_800B47F0;

#if TARGET_PC
/* Host: the static block is game memory shared with fn_800B412C.c and the other sound units (they queue
   streams into sQueueA / sQueueB at the game addresses gen_data places the .bss at), not TU-private copies */
#define lbl_80312BD0 ((u8 *)fe9_p32(0x80312BD0u))
#define sSoundSys (*(SoundSys_800B47F0 *)fe9_p32(0x80317338u))
#define sQueueA ((s32 *)fe9_p32(0x80319A18u))
#define sPad6E88 ((u8 *)fe9_p32(0x80319A58u))
#define sQueueB ((s32 *)fe9_p32(0x80319A68u))
#else
static u8 lbl_80312BD0[0x4768];
static SoundSys_800B47F0 sSoundSys; /* +0x4768 */
static s32 sQueueA[16];             /* +0x6E48 */
static u8 sPad6E88[0x10];           /* +0x6E88 */
static s32 sQueueB[16];             /* +0x6E98 */
#endif

static void StaticPool_800B47F0(void **p) {
    *p = lbl_80312BD0;
    *p = &sSoundSys;
    *p = sQueueA;
    *p = sPad6E88;
    *p = sQueueB;
}

void fn_800B47F0(void) {
    s32 i;

    for (;;) {
        if (sQueueA[0] != 0) {
            u8 idx = sQueueA[0] - 1;
            if (sSoundSys.x444 == NULL) {
                sSoundSys.x444 = sSoundSys.x448;
                fn_80258D74(fn_800B33FC, 0x20000);
            }
            fn_80258D94(sSoundSys.x24, idx, 0, sSoundSys.x44, sSoundSys.x04);
            sSoundSys.xC4++;
        }
        for (i = 0; i < 15; i++) {
            sQueueA[i] = sQueueA[i + 1];
        }
        sQueueA[i] = 0;

        if (sQueueB[0] != 0) {
            u8 idx = sQueueB[0] - 1;
            fn_80258D74(fn_800B2DE4, 0x20000);
            fn_80258D94(sSoundSys.x28, idx, 0, sSoundSys.x48, sSoundSys.x08);
        }
        for (i = 0; i < 15; i++) {
            sQueueB[i] = sQueueB[i + 1];
        }
        sQueueB[i] = 0;

        OSYieldThread();
    }
}

#pragma use_lmw_stmw reset
