#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* Strings that precede this function's literals in the original TU string pool (@stringBase0);
   pool_ only exists to keep the pool offsets and goes away once the neighbours join this file. */
static void pool_(const char **p) {
    *p = /* +0x000 */ "sound:dma_length overflow !!\x0a""";
    *p = /* +0x01E */ "%s%s";
    *p = /* +0x023 */ ".stm";
    *p = /* +0x028 */ ".song";
}
typedef struct { void *x0; u8 pad0[0x1c]; void *x20; u8 pad1[0x1c]; void *x40; u8 pad2[0x7c]; s32 xc0[8]; u32 xe0; u8 pad3[4]; s32 xe8; u8 pad4[0x56]; char name[0x302]; void *x444; void *x448; } SoundSys;
extern SoundSys lbl_80317338;
extern void *lbl_80367814;
extern u32 lbl_8036780C;
void *fn_800B4A84(const char *, s32, s32);
u32 fn_800B49C8(void *);
void *MemAlloc(u32, const char *, s32);
u32 OSGetResetCode(void);
void fn_800062EC(void *, u32, u32);
void DCFlushRange(void *, u32);
s32 fn_800B4A14(void *, void *, u32, s32);
void fn_800C4588(void *);
void fn_800B49D0(void *);
void fn_80258D74(void *, u32);
u8 fn_80258D94(void *, u16, s32, void *, void *);
void fn_800B3F8C(void);
static inline void *LoadFile(const char *name) {
    void *f = fn_800B4A84(name, 2, 0);
    u32 size;
    void *buf;
    if (f == 0) return 0;
    size = fn_800B49C8(f);
    if (size == 0) return 0;
    size = (size + 0x1f) & ~0x1f;
    buf = MemAlloc(size, "", 0);
    if (buf == 0) return 0;
    lbl_8036780C = size;
    if ((OSGetResetCode() >> 31) && (OSGetResetCode() & 0x100)) {
        fn_800062EC(buf, 0x81200000 - size, size);
        DCFlushRange(buf, size);
    } else if (fn_800B4A14(f, buf, size, 0) <= 0) {
        fn_800C4588(buf);
        return 0;
    }
    fn_800B49D0(f);
    return buf;
}
s32 fn_800B34B0(u8 *list) {
    s32 *cnt;
    s32 i;
    if (lbl_80317338.xe0 >= 8) return 0;
    lbl_80367814 = 0;
    lbl_80367814 = LoadFile(lbl_80317338.name);
    if (lbl_80367814 == 0) return 0;
    if (lbl_80317338.x444 == 0) {
        lbl_80317338.x444 = lbl_80317338.x448;
        fn_80258D74(fn_800B3F8C, 0x20000);
    }
cnt = lbl_80317338.xc0; *cnt = 0;
    if (list != 0) {
        for (; *list != 0xff; list++) {
            fn_80258D94(lbl_80317338.x20, *list, 0, lbl_80317338.x40, lbl_80317338.x0);
            (*cnt)++;
        }
    } else {
        for (i = 0; i < 6; i++) {
            if (fn_80258D94(lbl_80317338.x20, i, 0, lbl_80317338.x40, lbl_80317338.x0) == 1) {
                (*cnt)++;
                lbl_80317338.xe8++;
            }
        }
    }
    if (lbl_80367814 != 0) fn_800C4588(lbl_80367814);
    cnt[lbl_80317338.xe0] = 0;
    return 1;
}
#pragma use_lmw_stmw reset
