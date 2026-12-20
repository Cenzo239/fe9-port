// Cut from fepor-decomp unit auto__text_8005AE20.c (tools/cut_fepor.py).
/* Functions from 0x8005AE20 to 0x80072408, found by decomp-toolkit. */
#include "common.h"
#include "global.h"

typedef struct MaterialColor { u8 r, g, b, a; } MaterialColor;

typedef struct {
    s32 at0[16];
    s32 at40[8];
    s32 at60[8];
    s32 at80[16];
} StagePool;

/* Structure definition for the argument passed to fn_80063A14*/
typedef struct {
    void* unk0;
    void* unk4;
    void* unk8;
    void* unkC;
    void* unk10;
    void* unk14;
    void* unk18;
    void* unk1C;
    void* unk20;
    void* unk24;
    void* unk28;
    void* unk2C;
    void* unk30;
    s32 unk34;
} SomeStruct;

struct UnkStruct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
};

extern u16 lbl_80330708[1400];
extern f32 lbl_803692E0;
extern f32 lbl_80369300;
extern f32 lbl_8036930C;
extern f64 lbl_803692C0;
extern f32 lbl_803692B8;
extern u16 jumptable_80285D18[];
extern char lbl_8026B590[];
extern f32 lbl_803691E0;
extern f32 lbl_803691E4;
extern f32 lbl_803691E8;
extern u8 lbl_8026B658[];

static inline u8 *FindEntryByName(char *name) {
    extern u8 lbl_802F04E0[];
    s32 strcmp();
    u8 *e;
    char *start;
    u32 hash;
    s32 i;

    if (*name == '/') {
        name++;
    }
    start = name;
    hash = 0;
    while (*name != 0) {
        if (*name >= 'A' && *name <= 'Z') {
            *name += 0x20;
        }
        hash = *name++ + hash * 37;
    }
    for (i = 0, e = lbl_802F04E0; i < 0x400; i++, e += 0x7C) {
        if (hash == *(u32 *)(e + 0x2C) && strcmp(start, e) == 0) {
            return lbl_802F04E0 + i * 0x7C;
        }
    }
    return NULL;
}

static inline u32 FindUnk48(void *arg0) {
    while (arg0 != NULL) {
        u32 temp = M2C_FIELD(arg0, u32 *, 0x48);
        if (temp != 0U) {
            return temp;
        }
        arg0 = M2C_FIELD(arg0, void **, 4);
    }
    return 0U;
}

static inline u32 CalcUnk48Size(u32 found) {
    s16 t = M2C_FIELD(M2C_FIELD(found, void **, 0x48), s16 *, 0xA);
    return (((t * 12) + 31) & ~31) / 2 * 2;
}

static inline u32 AddUnk48Size(u32 base, void *node) {
    void *current = node;

    while (current != NULL) {
        u32 temp = M2C_FIELD(current, u32 *, 0x48);
        if (temp != 0U) {
            return base + CalcUnk48Size(temp);
        }
        current = M2C_FIELD(current, void **, 4);
    }
    return base + CalcUnk48Size(0);
}

void *fn_8005AE20(void);


s32 fn_8005AE30(void);


s32 fn_8005AE38(void);


s32 fn_8005AE40(void);


s32 fn_8005AE48(void);


s32 fn_8005AE50(void);


s32 fn_8005AE58(void);


s32 fn_8005AE60(void);


void *fn_8005AE68(void);


void fn_8005AE78(void);
#pragma push
#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
void fn_8005B010(void *file, s32 line, s32 kind, char *format, ...) {
    typedef struct { char gpr, fpr, reserved[2]; char *input_arg_area; char *reg_save_area; } VaInfo;
    s32 fn_8005B42C(u32 *, u32);
    s32 fn_8005B448(s32, s32, s32 *, u8 (*)(s32,s32));
    void ConsolePrintf(const char *, ...);
    void *OSGetStackPointer(void);
    s32 vsprintf(char *, const char *, void *);
    void ConsoleReset(void);
    void ConsoleInput(u16, s32);
    void ConsoleDraw(void);
    void fn_80025970(void);
    void *fn_8002595C(s32);
    u32 VIGetRetraceCount(void);
    void VISetBlack(s32);
    void GXCopyDisp(void *, s32);
    void VISetNextFrameBuffer(void *);
    void VIFlush(void);
    void VIWaitForRetrace(void);
    void GXDrawDone(void);
    s32 OSGetResetButtonState(void);
    u8 fn_80014E70(void);
    void fn_800B46D8(void);
    void OSResetSystem(s32, s32, s32);
    extern char lbl_8026AEA8[];
    extern u32 lbl_802F0398[];
    extern u32 lbl_803672D8;
    extern void *lbl_80367318, *lbl_80367310, *lbl_80367314;
    extern s8 lbl_803672E0, lbl_803672E2, lbl_803672E4;
    extern u8 lbl_803672E1, lbl_803672E3;
    extern s32 lbl_803672DC, lbl_80367110;
    extern void *lbl_80367240;
    extern u32 lbl_803682A4;
    s32 address;
    VaInfo args[1];
    char buffer[512];
    u16 buttons;
    void *frame;
    u32 count;
    u32 *table;
    u32 end, begin;
    void *entry;
    u32 tick;
    s32 holdCount;
    s32 resetCode;
#if TARGET_PC
    {   /* host: the game's fatal error screen -> report file, line and message, then stop */
        void OSReport(const char *, ...);
        void OSVReport(const char *, __builtin_va_list);
        void OSPanic(const char *, int, const char *, ...);
        __builtin_va_list ap;
        OSReport("fe9: game error (kind %d) at %s:%d: ", (int)kind, (const char *)file, (int)line);
        __builtin_va_start(ap, format);
        OSVReport(format, ap);
        __builtin_va_end(ap);
        OSPanic((const char *)file, (int)line, "fn_8005B010");
    }
#endif
    ConsolePrintf(lbl_8026AEA8 + 0x212);
    ConsolePrintf(lbl_8026AEA8 + 0x231);
    count = 0;
    frame = OSGetStackPointer();
    table = lbl_802F0398;
    while (frame && frame != (void *)-1 && count++ < 16) {
        address = M2C_FIELD(frame, s32 *, 4);
        if (!lbl_803672D8) entry = NULL;
        else {
            begin = table[1];
            end = begin + lbl_802F0398[0] * 8;
            entry = (void *)fn_8005B448(begin, end, &address, (u8 (*)(s32,s32))fn_8005B42C);
            if ((u32)entry == begin || (u32)entry == end) entry = NULL;
            else entry = (u8 *)entry - 8;
        }
        if (!entry) ConsolePrintf(lbl_8026AEA8 + 0x247, frame, M2C_FIELD(frame, u32 *, 4));
        else ConsolePrintf(lbl_8026AEA8 + 0x257, frame, M2C_FIELD(frame, u32 *, 4), M2C_FIELD(entry, u32 *, 4), M2C_FIELD(frame, u32 *, 4) - M2C_FIELD(entry, u32 *, 0));
        frame = M2C_FIELD(frame, void **, 0);
    }
    __builtin_va_info(&args);
    vsprintf(buffer, format, args);
    ConsolePrintf(lbl_8026AEA8 + 0x26e);
    ConsolePrintf(lbl_8026AEA8 + 0x29b, buffer);
    ConsolePrintf(lbl_8026AEA8 + 0x2a1, file, line, kind);
    ConsoleReset();
    do {
        tick = VIGetRetraceCount();
        fn_80025970();
        buttons = M2C_FIELD(fn_8002595C(0), u32 *, 4);
        buttons |= M2C_FIELD(fn_8002595C(1), u32 *, 4);
        buttons |= M2C_FIELD(fn_8002595C(2), u32 *, 4);
        buttons |= M2C_FIELD(fn_8002595C(3), u32 *, 4);
        ConsoleInput(buttons & ~0x10, 0);
        ConsoleDraw();
        GXCopyDisp(lbl_80367318, 1);
        VISetNextFrameBuffer(lbl_80367318);
        VISetBlack(0);
        VIFlush();
        while (tick == VIGetRetraceCount()) {}
        lbl_80367318 = lbl_80367318 == lbl_80367310 ? lbl_80367314 : lbl_80367310;
        if (!lbl_803672E0) { lbl_803672DC=0; lbl_803672E0=1; }
        if (!lbl_803672E2) { lbl_803672E1=0; lbl_803672E2=1; }
        if (!lbl_803672E4) { lbl_803672E3=0; lbl_803672E4=1; }
        buttons = **(u16 **)lbl_80367240;
        holdCount = (buttons == 0x1600) ? lbl_803672DC + 1 : 0;
        lbl_803672DC = holdCount;
        if (holdCount >= 30) lbl_803672E3=1;
        if (lbl_803672E1 && !OSGetResetButtonState()) lbl_803672E3=1;
        lbl_803672E1 = OSGetResetButtonState() != 0;
    } while ((lbl_80367110 & 0x100) || !lbl_803672E3);
    VISetBlack(1); VIFlush(); VIWaitForRetrace(); VIWaitForRetrace();
    GXDrawDone(); VIWaitForRetrace(); VIWaitForRetrace(); VIWaitForRetrace();
    resetCode=0;
    if (lbl_803682A4 & 0x90000) {
        if (!(lbl_803682A4 & 0x10)) resetCode |= 2;
        if (lbl_803682A4 & 0x40) resetCode |= 1;
    } else if (lbl_803682A4 & 0x60000) {
        if (!(lbl_803682A4 & 0x10)) resetCode |= 0x20;
        if (lbl_803682A4 & 0x100) resetCode |= 0x10;
    }
    if (fn_80014E70()) { resetCode |= 0x100; fn_800B46D8(); }
    OSResetSystem(0, resetCode, 0);
    for (;;) {}
}
#pragma pop
s32 fn_8005B42C(u32 *arg0, u32 arg1);
#pragma use_lmw_stmw on
s32 fn_8005B448(s32 arg0, s32 arg1, s32 *arg2, u8 (*arg3)(s32, s32));
#pragma use_lmw_stmw off

#pragma global_optimizer off
s32 fn_8005B4D8(s32 arg0);


static inline u32 HashString(u8 *s) {
    u32 hash;
    u8 b;
    hash = 0;
    while ((b = *s, (s8)b != 0)) {
        hash += b;
        s++;
        hash <<= 4;
    }
    return hash;
}

static inline u32 ColFromHash(u32 hash) {
    extern u32 lbl_802F03A8[0x4D];
    u32 *p;
    s32 i;
    s32 ctr;
    p = lbl_802F03A8;
    i = 0;
    for (ctr = 0x4D; ctr != 0; ctr--) {
        if (hash == *p) {
            switch (i) {
            case 9:
            case 0x21:
                return 0x1C;
            default:
                return (u8)i;
            }
        }
        p++;
        i++;
    }
    return 0;
}

#pragma use_lmw_stmw on
u32 fn_8005B580(void *arg0, u8 *name, u8 flag);

u8 *fn_8005B73C(void *arg0);
#pragma optimization_level 4
