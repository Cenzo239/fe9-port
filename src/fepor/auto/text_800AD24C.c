/* Functions from 0x800AD24C to 0x800C3F18, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC /* the unit's status bytes 0x1A4/0x1A5 are written byte by byte (console order):
   a 16-bit read of the pair must be big-endian */
#define FE9_BE16(p) fe9_ld16(p)
#else
#define FE9_BE16(p) (*(u16 *)(p))
#endif

typedef struct {
    u8 flag : 1;
    u8 unk : 7;
} ItemFlagBits;

extern f64 lbl_80369CF8;

static inline u32 LoadSoundBankB(void *path) {
    s32 fn_800B4A84(void *, s32, s32);
    s32 fn_800B49C8(void *);
    s32 fn_800B4A14(void *, s32, s32, s32);
    void fn_800B49D0(void *);
    s32 MemAlloc(s32, void *, s32);
    void fn_800C4588(s32);
    extern u8 lbl_8026EB70[];
    s32 handle;
    s32 size;
    u32 buffer;
    u32 value;
    handle = fn_800B4A84(path, 2, 0);
    if (handle == 0) return 0;
    value = fn_800B49C8((void *)handle);
    if (value == 0) return 0;
    size = (value + 31) & ~31;
    buffer = MemAlloc(size, lbl_8026EB70 + 0x2E, 0);
    if (buffer == 0) return 0;
    if (fn_800B4A14((void *)handle, buffer, size, 0) <= 0) {
        fn_800C4588(buffer);
        return 0;
    }
    fn_800B49D0((void *)handle);
    return buffer;
}

static inline u32 SoundReadSizeB(u32 offset, u32 limit) {
    u32 size = 0x8000;
    u32 step = 0x10000;
    u32 n;
    if (offset + 0x8000 > limit) size = limit - offset;
    else {
        for (n=2;n<6;n++) {
            if (offset + step > limit) {
                size -= (0x8000 - (limit - (offset + ((n-1)<<15)))) / n;
                size += 0x20 - (size & 31);
                break;
            }
            step += 0x8000;
        }
    }
    return size;
}

typedef struct StreamB { u8 pad[0x2C]; s32 buffers[2]; u8 pad34[0x14]; u32 size; u16 index; } StreamB;
typedef struct {
    u8 pad[0x30];
    void *entries[0xC];
    u8 kinds[0xC];
    s16 count;
    s16 cursor;
} EventBlessProc;
extern s32 fn_80010710(u8* arg0);
  extern s32 lbl_80368230;
  extern s32 lbl_8028D544[];
  extern s32 lbl_80319A68[];
  void fn_800AE904(void *);
  void fn_800AEA74(void *);

void fn_800AD24C(void) {
    extern u16 lbl_80312ACC[];
    extern void fn_800AD284(void);
    __destroy_arr(lbl_80312ACC, fn_800AD284, 0x10, 0x10);
}

s32 fn_800AD284(s32 arg0, s16 arg1) {
    M2C_UNK fn_8001C5F8(s32, M2C_UNK);
    M2C_UNK fn_800C428C(s32);
    if (arg0 != 0) {
        fn_8001C5F8(arg0 + 4, -1);
        if (arg1 > 0) {
            fn_800C428C(arg0);
        }
    }
    return arg0;
}

s32 fn_800AD2DC(s32 arg0) {
    M2C_UNK fn_8001C76C(s32);
    fn_8001C76C(arg0 + 4);
    return arg0;
}

#pragma optimization_level 2
/* Collect same-allegiance units with Live/Rest statuses into an E_Bless process; return 0 if none. */
s32 fn_800AD310(s32 parent) {
    void *fn_8000CAA0(void *, s32);
    void fn_8000C60C(void *);
    void fn_80015320(s32, void *);
    s32 fn_80019E04(void *);
    void fn_8002AB9C(void *, s32);
    void fn_8002AD04(void *, s32);
    u8 fn_80105BC0(void *, s32);
    extern u8 lbl_8026E988[];
    extern u8 lbl_8028D110[];
    extern u8 lbl_802B14E4[];
    extern u8 lbl_802EF4E0[];
#if TARGET_PC /* fn_80015320 writes 8 mask bytes (smashed the frame) */
    u8 allegMask[8];
#else
    u8 allegMask;
#endif
    s16 count;
    void *unit;
    void *proc;
    s32 i;

    proc = fn_8000CAA0(lbl_8028D110, parent);
    *(s16 *)((u8 *)proc + 0x6C) = 0;
    *(s16 *)((u8 *)proc + 0x6E) = 0;
    *(s32 *)((u8 *)proc + 0x30) = 0;
    *((u8 *)proc + 0x60) = 0;
    *(s32 *)((u8 *)proc + 0x34) = 0;
    *((u8 *)proc + 0x61) = 0;
    *(s32 *)((u8 *)proc + 0x38) = 0;
    *((u8 *)proc + 0x62) = 0;
    *(s32 *)((u8 *)proc + 0x3C) = 0;
    *((u8 *)proc + 0x63) = 0;
    *(s32 *)((u8 *)proc + 0x40) = 0;
    *((u8 *)proc + 0x64) = 0;
    *(s32 *)((u8 *)proc + 0x44) = 0;
    *((u8 *)proc + 0x65) = 0;
    *(s32 *)((u8 *)proc + 0x48) = 0;
    *((u8 *)proc + 0x66) = 0;
    *(s32 *)((u8 *)proc + 0x4C) = 0;
    *((u8 *)proc + 0x67) = 0;
    *(s32 *)((u8 *)proc + 0x50) = 0;
    *((u8 *)proc + 0x68) = 0;
    *(s32 *)((u8 *)proc + 0x54) = 0;
    *((u8 *)proc + 0x69) = 0;
    *(s32 *)((u8 *)proc + 0x58) = 0;
    *((u8 *)proc + 0x6A) = 0;
    *(s32 *)((u8 *)proc + 0x5C) = 0;
    *((u8 *)proc + 0x6B) = 0;
    fn_80015320(0, &allegMask);
    i = 1;
    do {
        if ((u8)i != 0) {
            unit = lbl_802B14E4 + (((u8)i - 1) * 0x280);
        } else {
            unit = NULL;
        }
        if (*(u32 *)((u8 *)unit + 0x188) != 0
            && *((u8 *)&allegMask + *((u8 *)*(void **)((u8 *)unit + 0x190) + 8)) != 0
            && !(*(u32 *)((u8 *)unit + 0x1A0) & 4)
            && !((FE9_BE16((u8 *)unit + 0x1A4) >> 7) & 7)
            && !(*((u8 *)unit + 0x1A5) & 7)) {
            if (fn_80105BC0((u8 *)unit + 0x1BC, 0x4A) != 0) {
                fn_8002AD04(unit, fn_80019E04(lbl_8026E988 + 0x101));
                if (*(s32 *)lbl_802EF4E0 != 0) {
                    count = *(s16 *)((u8 *)proc + 0x6C);
                    if (count != 0xB) {
                        *(void **)((u8 *)proc + (count * 4) + 0x30) = unit;
                        *((u8 *)proc + *(s16 *)((u8 *)proc + 0x6C) + 0x60) = 1;
                        *(s16 *)((u8 *)proc + 0x6C) = (s16)(*(s16 *)((u8 *)proc + 0x6C) + 1);
                    }
                }
            }
            if (fn_80105BC0((void *)((u32)unit + 0x1BC), 0x49) != 0) {
                fn_8002AB9C(unit, fn_80019E04(lbl_8026E988 + 0x10A));
                if (*(s32 *)lbl_802EF4E0 != 0) {
                    count = *(s16 *)((u8 *)proc + 0x6C);
                    if (count != 0xB) {
                        *(void **)((u8 *)proc + (count * 4) + 0x30) = unit;
                        *((u8 *)proc + *(s16 *)((u8 *)proc + 0x6C) + 0x60) = 2;
                        *(s16 *)((u8 *)proc + 0x6C) = (s16)(*(s16 *)((u8 *)proc + 0x6C) + 1);
                    }
                }
            }
        }
        i += 1;
    } while (i <= 0x9F);
    if (*(s16 *)((u8 *)proc + 0x6C) == 0) {
        fn_8000C60C(proc);
        return 0;
    }
    return 1;
}

/* Advance the E_Bless queue: begin move-select for the next unit, or finish at label 0x63. */
void fn_800AD554(EventBlessProc *proc) {
    void fn_8000C070(void *, s32);
    void fn_800283C8(void *, void *);
    void fn_8002629C(void *, void *);
    void fn_800264BC(void *, void *);
    extern u8 lbl_802EF4C8[];
    s32 idx;
    s32 count;
    void *unit;
    u8 kind;
    idx = proc->cursor;
    proc->cursor = idx + 1;
    count = proc->count;
    if (count >= 0xC) unit = NULL;
    else unit = proc->entries[idx];
    if (unit == NULL) {
        fn_8000C070(proc, 0x63);
        return;
    }
#if TARGET_PC /* (void *) on both arms: with NULL the ternary kept host_tu's wstruct from giving
   EventBlessProc its 32-bit entries (0x30 + 12 x 8 bytes ran past the 0x70-byte process) */
    fn_800283C8(lbl_802EF4C8, count >= 0xC ? (void *)NULL : (void *)proc->entries[idx]);
#else
    fn_800283C8(lbl_802EF4C8, count >= 0xC ? NULL : proc->entries[idx]);
#endif
    if (proc->count >= 0xC) kind = 0;
    else kind = proc->kinds[idx];
    switch (kind) {
    case 1: fn_8002629C(lbl_802EF4C8, proc); break;
    case 2: fn_800264BC(lbl_802EF4C8, proc); break;
    }
}

extern u8 lbl_8028D064[16];
void fn_800AD64C(s32 arg0) {
    void fn_8000CAA0(void *, s32);
    extern u8 lbl_8028D064[16];
    fn_8000CAA0(lbl_8028D064, arg0);
}

#pragma optimization_level reset
void fn_800AD678(void) {
    void fn_801A4BE0(void *);
    extern u8 lbl_80330EAC[];
    *(s32 *)(lbl_80330EAC + 0xCAC) |= 1;
    fn_801A4BE0(lbl_80330EAC);
}

void fn_800AD6AC(void *arg0) {
    void fn_8000C070(void *, s32);
    void fn_80034A8C(void *, void *, u8, void *, s32);
    extern u16 lbl_80330EAC[];
    void *temp_r4;
    void *temp_r5;

    temp_r4 = *(void **)((u8 *)arg0 + 0x30);
    temp_r5 = *(void **)((u8 *)temp_r4 + 0x190);
    if (*(u8 *)((u8 *)temp_r5 + 8) != 0) {
        fn_8000C070(arg0, 0x64);
        return;
    }
    fn_80034A8C(lbl_80330EAC, temp_r4, *(u8 *)((u8 *)arg0 + 0x3A), arg0, 1);
}
