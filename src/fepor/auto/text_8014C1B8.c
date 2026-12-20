// Cut from fepor-decomp unit text_8014BC10.c (tools/cut_fepor.py).
/* Functions from 0x8014A370 to 0x8014E350, found by decomp-toolkit. */
#include "common.h"

extern s32 lbl_80367B00;
extern s32 lbl_80367B04;
extern u8 lbl_80367B0E;
extern u8 lbl_80367B44;

typedef struct { u8 a; u8 b; } Entry;
typedef struct { u8 pad[0x544]; s8 count; Entry entries[256]; } Obj;
extern u8 lbl_80367B08;
extern u8 lbl_80367B09;
extern u8 lbl_80367B0A;
extern u8 lbl_80367B0B;
extern u16 lbl_80292F60[];
extern f32 lbl_8036A7D0;
extern f32 lbl_8036A7D4;
extern f32 lbl_8036A7D8;
extern f32 lbl_8036A7DC;
extern f32 lbl_8036A7E0;
extern f64 lbl_8036A7E8;
extern u8 lbl_80367B0C;
extern u8 lbl_80367B0D;

void fn_800C426C(s32);
s32 fn_800C42AC(s32);
void *fn_8003FCCC(void *);
void fn_80024398(void *, s32, s32);
#pragma opt_strength_reduction off

extern s32 lbl_80367B00;
extern u8 lbl_80367B0D;

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

extern u16 *g_AccessoryArray;

void fn_8017A430(void *, s32, void *);
void fn_8017A5EC(void *, u8);
void fn_8017A574(void *, s32);
void fn_8017A5C4(void *, u16);
void fn_8017A4CC(void *, s32, s32);
void fn_80105A30(void *, void *);
void fn_80014F94(void *, void *);
void fn_80199B88(void *, void *);
void fn_800BDAF8(void *, void *);
void fn_8017A480(void *, s32, void *);
void fn_8017A3E0(void *, s32, u8);
#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset
extern u16 lbl_80367B68;

void strcpy(s32, u32);

#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#include "common.h"
extern f32 lbl_8036A7F0;
extern M2C_UNK lbl_802CA518;
extern s32 lbl_80367B00;
extern s32 lbl_80367B04;
extern u8 lbl_80367B0D;

void fn_801475FC(s32, s32); /* extern */
#include "global.h"

extern void* fn_80019F04(int);
#include "common.h"
extern u8 lbl_802CA264[];
extern u8 lbl_802B14E4[];
#include "common.h"
#include "ef.h"
#include "global.h"

extern u8 lbl_80330708[];
extern u8 lbl_80277060[];
extern u8 lbl_8032BB58[];
#include "global.h"
extern u8 lbl_80330708[];

#pragma push
#pragma opt_lifetimes off
u8 fn_8014BC10(void *arg0);
#pragma pop
s32 fn_8014BEE0(u8 *self);


unsigned int fn_8014C078(void *arg0);


unsigned int fn_8014C12C(void *arg0);


void fn_8014C1B8(void *state, void *stream) {
    void fn_8017A810(void *, s32, void *);
    u8 fn_8017A9DC(void *);
    u16 fn_8017A9B0(void *);
    s32 fn_8017A950(void *);
    s64 fn_8017A860(void *);
    void fn_80105A04(void *, void *);
    void fn_80014F30(void *, void *);
    void fn_80199A60(void *, void *);
    void fn_800BDA9C(void *, void *);
    s32 i;

    fn_8017A810(stream, 0x10, state);
#if TARGET_PC /* save payload: raw block to/from big-endian (port/dol-extra/save_fmt.cpp) */
    { void fe9_save_raw(void *, int); u8 *fe9_save_stream_tail(const void *, u32); fe9_save_raw(state, 0); }
#endif
    *(u8 *)((u8 *)state + 0x10) = fn_8017A9DC(stream);
    *(u8 *)((u8 *)state + 0x51E) = *(u8 *)((u8 *)state + 0x10);
    *(u8 *)((u8 *)state + 0x11) = fn_8017A9DC(stream);
    *(u16 *)((u8 *)state + 0x12) = fn_8017A9B0(stream);
    for (i = 0; i < 4; i++) {
        *(u8 *)((u8 *)state + 0x14 + i) = fn_8017A9DC(stream);
    }
    *(s32 *)((u8 *)state + 0x18) = fn_8017A950(stream);
    *(s32 *)((u8 *)state + 0x1C) = fn_8017A950(stream);
    fn_8017A810(stream, 0x30, (u8 *)state + 0x20);
    *(u8 *)((u8 *)state + 0x50) = fn_8017A9DC(stream);
    *(u8 *)((u8 *)state + 0x51) = fn_8017A9DC(stream);
    *(u8 *)((u8 *)state + 0x52) = fn_8017A9DC(stream);
    *(u8 *)((u8 *)state + 0x53) = fn_8017A9DC(stream);
    *(u8 *)((u8 *)state + 0x54) = fn_8017A9DC(stream);
    *(u8 *)((u8 *)state + 0x55) = fn_8017A9DC(stream);
    *(u8 *)((u8 *)state + 0x56) = fn_8017A9DC(stream);
    *(u8 *)((u8 *)state + 0x57) = fn_8017A9DC(stream);
    *(s64 *)((u8 *)state + 0x58) = fn_8017A860(stream);
    *(s64 *)((u8 *)state + 0x60) = fn_8017A860(stream);
    *(s32 *)((u8 *)state + 0x68) = fn_8017A950(stream);
    *(s32 *)((u8 *)state + 0x6C) = fn_8017A950(stream);
    *(u16 *)((u8 *)state + 0x70) = fn_8017A9B0(stream);
    *(u16 *)((u8 *)state + 0x72) = fn_8017A9B0(stream);
    fn_80105A04((u8 *)state + 0x74, stream);
    fn_80105A04((u8 *)state + 0x84, stream);
    fn_80014F30((u8 *)state + 0x94, stream);
    fn_80014F30((u8 *)state + 0x98, stream);
    fn_80199A60((u8 *)state + 0x9C, stream);
    fn_800BDA9C((u8 *)state + 0xB4, stream);
    fn_8017A810(stream, 0x140, (u8 *)state + 0x3C4);
#if TARGET_PC /* save payload: raw block to/from big-endian (port/dol-extra/save_fmt.cpp) */
    { void fe9_save_raw(void *, int); u8 *fe9_save_stream_tail(const void *, u32); fe9_save_raw((u8 *)state + 0x3C4, 1); }
#endif
    fn_8017A810(stream, 0x18, (u8 *)state + 0x504);
    *(s32 *)((u8 *)stream + 4) = *(s32 *)((u8 *)stream + 4) + 8;
}

