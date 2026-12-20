#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* wip draft (rewritten from the asm in round 32: real prototypes, the TU's static block at lbl_80312BD0 as separate
   statics that MWCC pools off one base register (AR stack, AXFX reverb-hi/reverb-std/chorus/delay, sound thread +
   stack, the sound system lbl_80317338 = +0x4768, three tables), string pool of lbl_8026EB70): fn_800B412C.
   Sound init: ARAM/AI/MusyX setup, effect defaults + aux callbacks, DMA buffer check, slot/voice tables, the streaming
   channels' buffers, then the sound thread. Not built; compiles with cflags_game, right size, 27/363 words differ:
   the slot table pointer (original keeps it in r7 via mr., ours in r3) and the hooks initializer's sdata label.
   Round 33: aux setup through a local `Aux *a` fixes the scheduling swap and the fn_80263C94 reference (27 -> 23). */

typedef struct OSThread OSThread;
typedef void (*AIDCallback)(void);

/* string pool of this translation unit (lbl_8026EB70) */
static void StringPool_8026EB70(const char **p) {
    *p = "sound:dma_length overflow !!\n";
    *p = "%s%s";
    *p = ".stm";
    *p = ".song";
    *p = "";
}

typedef struct Hooks { void *alloc; void *free; } Hooks;
typedef struct RevHi {         /* AXFX_REVERBHI, 0x1e0 */
    u8 pad[0x1c4];
    u8 tempDisableFX;
    u8 pad1c5[3];
    f32 coloration;
    f32 mix;
    f32 time;
    f32 damping;
    f32 preDelay;
    f32 crosstalk;
} RevHi;
typedef struct RevStd {        /* AXFX_REVERBSTD, 0x154 */
    u8 pad[0x13c];
    u8 tempDisableFX;
    u8 pad13d[3];
    f32 coloration;
    f32 mix;
    f32 time;
    f32 damping;
    f32 preDelay;
} RevStd;
typedef struct Chorus {        /* AXFX_CHORUS, 0x9c */
    u8 pad[0x90];
    u32 baseDelay;
    u32 variation;
    u32 period;
} Chorus;
typedef struct Delay {         /* AXFX_DELAY, 0x60 */
    u8 pad[0x3c];
    u32 delay[3];
    u32 feedback[3];
    u32 output[3];
} Delay;
typedef struct Aux { void *cb; void *ctx; u8 x8; u8 pad9[3]; s32 xc; } Aux;
typedef struct Slot { s32 x0; s32 x4; s32 x8; s32 xc; } Slot;
typedef struct Voice { s16 x0; s16 x2; s16 x4; s16 x6; u8 pad8[4]; s32 xc; u8 pad10[4]; } Voice;
typedef struct Side { u8 pad[0x28]; void *buf; void *bufs[2]; u8 pad34[0x54]; } Side;
typedef struct Ch { s16 flags; u8 pad2[0x2a]; Side side[2]; u8 pad[0x13c - 0x2c - 0x110]; } Ch;
typedef struct SoundSys {
    u8 pad0[0xe0];
    s32 xe0;
    s32 xe4;
    s32 xe8;
    s32 xec;
    Slot *slots;               /* 0xf0 */
    Voice *voices;             /* 0xf4 */
    Ch *ch;                    /* 0xf8 */
    u8 padFC[4];
    Aux aux[2];                /* 0x100 */
    s16 x120;
    s16 x122;
    u8 pad124[8];
    s16 x12c;
    u8 pad12e[2];
    s32 x130;
    u8 pad134[8];
    s16 x13c;
    u8 pad13e[0x444 - 0x13e];
    s32 x444;
    void *x448;
    s16 x44c;
    u8 pad44e[2];
    u32 dmaAddr;               /* 0x450 */
    u32 dmaLen;                /* 0x454 */
    u8 pad458[0x6d8 - 0x458];
#if TARGET_PC
    ptr32<void(void)> oldCb;         /* 0x6d8 */ /* a 32-bit slot (host_tu's wstruct leaves typedef'd function pointers 8 bytes wide) */
#else
    AIDCallback oldCb;         /* 0x6d8 */
#endif
    u8 pad6dc[0x26dc - 0x6dc];
    s32 x26dc;
} SoundSys;
#if TARGET_PC
/* Host: the static block is game memory, not TU-private copies: the other sound functions (fn_800AECC0 in the VI
   callback, fn_800B46D8, ...) read lbl_80317338 / lbl_80313020 at their game addresses (gen_data places the
   .bss there) */
#define lbl_80312BD0 ((u32 *)fe9_p32(0x80312BD0u))
#define sRevHi (*(RevHi *)fe9_p32(0x80312BF0u))
#define sRevStd (*(RevStd *)fe9_p32(0x80312DD0u))
#define sChorus (*(Chorus *)fe9_p32(0x80312F24u))
#define sDelay (*(Delay *)fe9_p32(0x80312FC0u))
#define sThread ((u8 *)fe9_p32(0x80313020u))
#define sStack ((u8 *)fe9_p32(0x80313338u))
#define lbl_80317338 (*(SoundSys *)fe9_p32(0x80317338u))
#define s6E48 ((u8 *)fe9_p32(0x80319A18u))
#define s6E88 ((u8 *)fe9_p32(0x80319A58u))
#define s6E98 ((u8 *)fe9_p32(0x80319A68u))
#else
static u32 lbl_80312BD0[8];
static RevHi sRevHi;           /* 0x20 */
static RevStd sRevStd;         /* 0x200 */
static Chorus sChorus;         /* 0x354 */
static Delay sDelay;           /* 0x3f0 */
static u8 sThread[0x318];      /* 0x450 */
static u8 sStack[0x4000];      /* 0x768 */
static SoundSys lbl_80317338;  /* 0x4768 */
static u8 s6E48[0x40];
static u8 s6E88[0x10];
static u8 s6E98[0x40];
#endif

/* the TU's static block (lbl_80312BD0..): referenced here in layout order (MWCC pools the statics by first use) */
static void StaticPool(void **p) {
    *p = lbl_80312BD0;
    *p = &sRevHi;
    *p = &sRevStd;
    *p = &sChorus;
    *p = &sDelay;
    *p = sThread;
    *p = sStack;
    *p = &lbl_80317338;
    *p = s6E48;
    *p = s6E88;
    *p = s6E98;
}

u32 ARInit(u32 *stack, u32 n);
void ARQInit(void);
void AIInit(u8 *stack);
u32 ARAlloc(u32 length);
AIDCallback AIRegisterDMACallback(AIDCallback cb);
u32 AIGetDMAStartAddr(void);
u32 AIGetDMALength(void);
void OSReport(const char *, ...);
s32 OSCreateThread(void *thread, void *(*func)(void *), void *param, void *stack, u32 size, s32 prio, u16 attr);
s32 OSResumeThread(void *thread);
void *MemAlloc(u32 size, const char *name, s32 flags);
void *memset(void *, s32, u32);
void fn_802624DC(Hooks *);
void fn_8025EC48(u32, u32, u32, u32, u32, u32);
s32 fn_80263CF0(RevHi *);
s32 fn_80263830(RevStd *);
s32 fn_80265230(Chorus *);
s32 fn_80264B7C(Delay *);
void fn_80263C94(void *, s32, void *);
void fn_80264F74(void *, s32, void *);
void fn_8024BA38(u8, void *, void *, u8, u8, void *, void *, u8, u8);
void fn_8024B8EC(u8, u8, u8);
void fn_8024B94C(u8);
u32 fn_8024CE1C(u32, u32);
void fn_800AEB90(void);
void *fn_800B47F0(void *);
void *fn_800B47C0(u32);
void fn_800B47A0(void *);

void fn_800B412C(void) {
    Hooks hooks = { fn_800B47C0, fn_800B47A0 };
    Slot *slot;
    Voice *v;
    Ch *ch;
    s32 i;
    u32 len;
    void *p;

    ARInit(lbl_80312BD0, 8);
    ARQInit();
    AIInit(NULL);
    ARAlloc(0xBFC000);
    fn_802624DC(&hooks);
    fn_8025EC48(0x40, 0x40, 0x40, 1, 1, 0xBFC000);

    {
        RevHi *r = &sRevHi;
        r->tempDisableFX = 0;
        r->time = 1.5f;
        r->preDelay = 0.1f;
        r->damping = 0.7f;
        r->coloration = 0.0f;
        r->crosstalk = 0.0f;
        r->mix = 0.8f;
        fn_80263CF0(r);
    }
    {
        RevStd *r = &sRevStd;
        r->tempDisableFX = 0;
        r->time = 2.0f;
        r->preDelay = 0.1f;
        r->damping = 0.5f;
        r->coloration = 0.5f;
        r->mix = 0.5f;
        fn_80263830(r);
    }
    {
        Chorus *c = &sChorus;
        c->baseDelay = 10;
        c->variation = 0;
        c->period = 500;
        fn_80265230(c);
    }
    {
        Delay *d = &sDelay;
        d->delay[0] = 150;
        d->delay[1] = 150;
        d->delay[2] = 50;
        d->feedback[0] = 30;
        d->feedback[1] = 30;
        d->feedback[2] = 30;
        d->output[0] = 50;
        d->output[1] = 50;
        d->output[2] = 50;
        fn_80264B7C(d);
    }
    fn_8024BA38(0, fn_80263C94, &sRevHi, 0xFF, 0, fn_80264F74, &sChorus, 0xFF, 0);
    fn_8024B8EC(0x7F, 0, 0xFF);
    lbl_80317338.x130 = 1;
    fn_8024B94C(1);
    lbl_80317338.oldCb = AIRegisterDMACallback(fn_800AEB90);
    lbl_80317338.dmaAddr = AIGetDMAStartAddr() | 0x80000000;
    len = AIGetDMALength();
    lbl_80317338.dmaLen = len;
    if (len > 0x280) {
        OSReport("sound:dma_length overflow !!\n");
        for (;;) {}
    }
    lbl_80317338.x44c = 0;
    lbl_80317338.x26dc = 0;
    lbl_80317338.x120 = 10;
    lbl_80317338.x122 = 500;
    lbl_80317338.xe0 = 0;
    lbl_80317338.xe4 = 0;
    lbl_80317338.x12c = 0;
    lbl_80317338.x13c = 0;
    lbl_80317338.xe8 = 0;
    lbl_80317338.x444 = 0;
    lbl_80317338.x448 = MemAlloc(0x20000, "", 0);
    lbl_80317338.xec = 0;
    slot = MemAlloc(0x80, "", 0);
    lbl_80317338.slots = slot;
    if (slot == NULL) {
        for (;;) {}
    }
    for (i = 0; i < 8; i++) {
        slot[i].x0 = -1;
        slot[i].x8 = 0;
    }
    v = lbl_80317338.voices = MemAlloc(0x320, "", 0);
    if (v == NULL) {
        for (;;) {}
    }
    for (i = 0; i < 40; i++, v++) {
        v->x0 = 0;
        v->xc = -1;
        v->x2 = 0;
        v->x4 = 0x7F;
        v->x6 = 0x40;
    }
    lbl_80317338.ch = MemAlloc(0x3B4, "", 0);
    if (lbl_80317338.ch == NULL) {
        for (;;) {}
    }
    ch = lbl_80317338.ch;
    for (i = 0; i < 3; i++, ch++) {
        ch->flags = 0;
        if ((p = MemAlloc(0x8000, "", 0)) == NULL) {
            for (;;) {}
        }
        ch->side[0].bufs[0] = p;
        if ((p = MemAlloc(0x8000, "", 0)) == NULL) {
            for (;;) {}
        }
        ch->side[0].bufs[1] = p;
        if ((p = MemAlloc(fn_8024CE1C(0xE00, 0), "", 0)) == NULL) {
            for (;;) {}
        }
        ch->side[0].buf = p;
        if ((p = MemAlloc(0x8000, "", 0)) == NULL) {
            for (;;) {}
        }
        ch->side[1].bufs[0] = p;
        if ((p = MemAlloc(0x8000, "", 0)) == NULL) {
            for (;;) {}
        }
        ch->side[1].bufs[1] = p;
        if ((p = MemAlloc(fn_8024CE1C(0xE00, 0), "", 0)) == NULL) {
            for (;;) {}
        }
        ch->side[1].buf = p;
    }
    {
        Aux *a = lbl_80317338.aux;
        a[0].cb = fn_80263C94;
        a[0].ctx = &sRevHi;
        a[0].x8 = 0xFF;
        a[0].xc = 0;
        a[1].cb = fn_80264F74;
        a[1].ctx = &sChorus;
        a[1].x8 = 0xFF;
        a[1].xc = 0;
    }
    memset(s6E48, 0, 0x40);
    memset(s6E98, 0, 0x40);
    memset(s6E88, 0, 0x10);
    if (OSCreateThread(sThread, fn_800B47F0, NULL, sStack + 0x4000, 0x4000, 0x10, 1) == 0) {
        for (;;) {}
    }
    OSResumeThread(sThread);
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw reset

/* wip draft (hand, written from asm): fn_800B46D8. Not built; check_regs class sched (two independent instructions swapped). */

typedef struct ARQRequest {
    struct ARQRequest *next;
    u32 owner;
    u32 type;
    u32 priority;
    u32 source;
    u32 dest;
    u32 length;
    void (*callback)(u32);
} ARQRequest;

u32 ARGetBaseAddress(void);
void ARQFlushQueue(void);
void ARQPostRequest(ARQRequest *task, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length,
                    void (*callback)(u32));
void DCInvalidateRange(void *, u32);
s32 OSCancelThread(void *);
void OSSetSaveRegion(void *, void *);
void fn_8005E0F0(void);
void fn_800B4794(u32);
extern u8 lbl_80313020[0x318];
extern s32 lbl_8036780C;
extern u8 lbl_80367810;

void fn_800B46D8(void) {
    ARQRequest req;
    u8 *dst; u32 size; u32 src;

    if (lbl_8036780C != 0) {
        size = lbl_8036780C;
        src = ARGetBaseAddress() + 0x500;
        dst = (u8 *)0x81200000 - size;
        lbl_80367810 = 1;
        fn_8005E0F0();
        OSCancelThread(lbl_80313020);
        ARQFlushQueue();
        DCInvalidateRange(dst, size);
        ARQPostRequest(&req, 0, 1, 0, src, (u32)dst, size, fn_800B4794);
        while (*(volatile u8 *)&lbl_80367810 != 0) {
        }
        OSSetSaveRegion(dst, (void *)0x81200000);
    }
}
