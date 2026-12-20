// Cut from fepor-decomp unit auto__text_800AE5A8.c (tools/cut_fepor.py).
/* Functions from 0x800AD24C to 0x800C3F18, found by decomp-toolkit. */
#include "common.h"
static inline void Sound_InitReverbParams(u8 *p) {
extern f32 lbl_80369CB0,lbl_80369CD8,lbl_80369CDC,lbl_80369CE0,lbl_80369CE4,lbl_80369CE8,lbl_80369CEC;
void fn_80263CF0(void *);

M2C_FIELD(p,u8 *,452)=0;
M2C_FIELD(p,f32 *,464)=lbl_80369CD8;
M2C_FIELD(p,f32 *,472)=lbl_80369CDC;
M2C_FIELD(p,f32 *,468)=lbl_80369CE0;
M2C_FIELD(p,f32 *,456)=lbl_80369CB0;
M2C_FIELD(p,f32 *,476)=lbl_80369CB0;
M2C_FIELD(p,f32 *,460)=lbl_80369CE4;
fn_80263CF0(p);
}
static inline void Sound_InitRoomParams(u8 *p) {
extern f32 lbl_80369CB0,lbl_80369CD8,lbl_80369CDC,lbl_80369CE0,lbl_80369CE4,lbl_80369CE8,lbl_80369CEC;
void fn_80263830(void *);

M2C_FIELD(p,u8 *,316)=0;
M2C_FIELD(p,f32 *,328)=lbl_80369CE8;
M2C_FIELD(p,f32 *,336)=lbl_80369CDC;
M2C_FIELD(p,f32 *,332)=lbl_80369CEC;
M2C_FIELD(p,f32 *,320)=lbl_80369CEC;
M2C_FIELD(p,f32 *,324)=lbl_80369CEC;
fn_80263830(p);
}
static inline void Sound_InitDelayParams(u8 *p) {
extern f32 lbl_80369CB0,lbl_80369CD8,lbl_80369CDC,lbl_80369CE0,lbl_80369CE4,lbl_80369CE8,lbl_80369CEC;
void fn_80265230(void *);

M2C_FIELD(p,s32 *,0x90)=10; M2C_FIELD(p,s32 *,0x94)=0; M2C_FIELD(p,s32 *,0x98)=500; fn_80265230(p);
}
static inline void Sound_InitChorusParams(u8 *p) {
extern f32 lbl_80369CB0,lbl_80369CD8,lbl_80369CDC,lbl_80369CE0,lbl_80369CE4,lbl_80369CE8,lbl_80369CEC;
void fn_80264B7C(void *);

M2C_FIELD(p,s32 *,60)=150;M2C_FIELD(p,s32 *,64)=150;M2C_FIELD(p,s32 *,68)=50;M2C_FIELD(p,s32 *,72)=30;M2C_FIELD(p,s32 *,76)=30;M2C_FIELD(p,s32 *,80)=30;M2C_FIELD(p,s32 *,84)=50;M2C_FIELD(p,s32 *,88)=50;M2C_FIELD(p,s32 *,92)=50;fn_80264B7C(p);
}

typedef struct {
    u8 flag : 1;
    u8 unk : 7;
} ItemFlagBits;

typedef struct {
    u8 unk0[8];
    u8 param;
    u8 pad9[3];
    u32 handle;
    u8 pad10[4];
} SoundChan_800B1BFC;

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

#pragma optimization_level 2
/* Collect same-allegiance units with Live/Rest statuses into an E_Bless process; return 0 if none. */

/* Advance the E_Bless queue: begin move-select for the next unit, or finish at label 0x63. */

extern u8 lbl_8028D064[16];

#pragma optimization_level reset

/* Apply prior battle, bump win/battle stats if needed, then setup and calc vs current target. */

/* Setup lbl_80330EAC for healing the current target from proc HP, then open MapSelect. */

void fn_800ADD04(void);

extern u8 lbl_802EF4E0[];
extern void fn_8002F61C(void *);
extern void *fn_8002F62C(void *);
extern u8 *fn_8002F740(void *);
extern void fn_8003E8DC(void *);

/* Init lbl_80330EAC from the current target entry's unit, apply optional HP delta, and open MapSelect. */

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

extern void fn_8003BE50(void *);

void fn_800AE5A8(void *arg0);


/* Set up the phase-change banner: ambient FX for this army, banner widget, and draw callback. */
void fn_800AE694(void *proc);


void fn_800AE904(void *arg0);


void fn_800AE918(s32 arg0);


void fn_800AE9CC(void);


/* Draw the player/enemy phase banner as two full-width gradient bars. */
void fn_800AEA74(void *proc);


void fn_800AEB90(void);
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
void fn_800AECC0(void);
#pragma pop
void fn_800AF0B4(void);

void fn_800B16EC(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_propagation off
void fn_800B1720(s32 arg0, u8 *arg1);
#pragma pop
s32 fn_800B1B24(s32 arg0);


void fn_800B1B80(s32 arg0, s16 arg1);


void fn_800B1BFC(s32 arg0, s32 arg1);


void fn_800B1C54(s32 arg0, s32 arg1);


void fn_800B1CB0(s32 arg0, s32 arg1);


void fn_800B1D0C(s32 arg0, s32 arg1);


void fn_800B1D68(s32 arg0, u8 arg1);


void fn_800B1DEC(s32 arg0, s32 arg1);


void fn_800B1E44(s32 arg0);
#pragma use_lmw_stmw on
/* Play a sound effect: find an SE slot, duck pan/vol if the same id is already playing, start the voice. */
s32 fn_800B1E98(u16 soundId, u8 priority, u8 volParam, u8 paramA);
#pragma global_optimizer off
#pragma push
#pragma global_optimizer on
typedef struct Seq { u16 x0, x2, x4, x6; void *x8; struct Seq *next; } Seq;
typedef struct { s32 h; s32 x4; Seq *seq; s32 xc; } Slot;
typedef struct { u8 pad[0xec]; Seq *list; Slot *slots; } SoundSys;
void fn_800B22D8(void);
#pragma pop
#pragma global_optimizer on
s32 fn_800B2494(s32 arg0);


void fn_800B24D8(s32 arg0, u8 arg1);


void fn_800B2584(s32 arg0);


void fn_800B25EC(s32 arg0);


void fn_800B2648(s32 arg0);


extern void *lbl_80368A44;
void fn_800B26B0(s32 arg0, u32 arg1);


void fn_800B27BC(void);

void fn_800B28DC(void);


void fn_800B28FC(s32 arg0);
#pragma global_optimizer off
#pragma use_lmw_stmw on
/* Load .stm/.slib/.stbl sound banks for pack id into the next lbl_80317338 slot. */
s32 fn_800B2928(s32 arg0);
#pragma global_optimizer reset
s32 fn_800B2CCC(void);


s32 fn_800B2D94(void);


s32 fn_800B2DE4(s32 arg0, s32 arg1);


s32 fn_800B2E78(void);


/* Return 1 if sound id is present in lbl_80319A58 (stored as id+1). */
s32 fn_800B2F20(s32 id);


extern u16 lbl_80319A18[];
#pragma opt_strength_reduction off
s32 fn_800B2FF4(u8 arg0);
#pragma opt_strength_reduction reset
s32 fn_800B3194(void);


s32 fn_800B3248(u8 id);


s32 fn_800B33FC(s32 arg0, s32 arg1);


void fn_800B3490(void);
#pragma use_lmw_stmw on
s32 fn_800B34B0(u8 *arg0);
#pragma global_optimizer off
s32 fn_800B36D8(s32 arg0);


/* DVD callback: copy size bytes from lbl_80367814+offset into the sound work buffer. */
u8 *fn_800B3F8C(s32 offset, u32 size);
#pragma global_optimizer on
void fn_800B4060(void);


void fn_800B4080(void);
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
void fn_800B412C(void);
#pragma pop
void fn_800B46D8(void);


void fn_800B4794(void);


void fn_800B47A0(void *);


void *MemAlloc(s32, void *, s32);
void fn_800B47C0(s32 arg0);


void fn_800B47F0(void);


s32 fn_800B49C8(void *arg0);


void fn_800B49D0(void *arg0);


void fn_800B49E0(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);


s32 fn_800B4A14(void *arg0, s32 arg1, s32 arg2, s32 arg3);


extern u16 lbl_8028D0FC[];
void *fn_800B4A84(void *path, s32 mode, s32 arg2);
#pragma global_optimizer off
#pragma use_lmw_stmw on
void fn_800B4C20(void);
#pragma global_optimizer reset
extern u8 *lbl_80367820;
s32 fn_800B4FF8(u8 *arg0, u8 *arg1);


void fn_800B503C(void);


void fn_800B50E4(void);
#pragma use_lmw_stmw on
void fn_800B50FC(u8 **arg0, u32 arg1);


void fn_800B5708(void);
#pragma use_lmw_stmw reset

s32 fn_800B6A30(void);


s32 fn_800B6A38(void);


s32 fn_800B6A70(void);


s32 fn_800B6AA8(s32 arg0);


s32 fn_800B6AE4(s32 arg0);


s32 fn_800B6B20(void);


void fn_800B6B58(s32 arg0);


extern s32 lbl_8036B3A4;
extern s32 lbl_8036B3A4;
s32 fn_800B6B94(s32 arg0);


s32 fn_800B6C00(s32 arg0);


s32 fn_800B6C6C(s32 arg0);


extern u8 lbl_8028E7F8[];
s32 fn_800B6CD8(u32 arg0);


s32 fn_800B6D20(s32 arg0);


s32 fn_800B6D50(s32 arg0, s32 arg1);


s32 fn_800B6D88(s32 arg0);


s32 fn_800B6DB8(s32 arg0, s32 arg1);


u8 fn_800B6DF0(void);


s32 fn_800B6E00(s32 arg0);


s32 fn_800B6E8C(s32 mode, s32 arg1, s32 arg2, s32 arg3, s32 arg4);


s32 fn_800B6F10(void);


void fn_800B6F48(void);


void fn_800B6F6C(void *arg0);


void fn_800B6FB8(s32 arg0);


s32 fn_800B6FE4(u32 arg0);


s32 fn_800B7044(s32 arg0);


s32 fn_800B7098(s32 arg0);


s32 fn_800B70EC(s32 arg0);


s32 fn_800B7140(u32 arg0);


u8 fn_800B719C(u8 arg0);


u8 fn_800B7200(void);


s32 fn_800B7210(void);


s32 fn_800B7250(void);


s32 fn_800B727C(void);


s32 fn_800B72CC(void);


s32 fn_800B7378(void);


s32 fn_800B7410(void);


/* Serialize all units and icon slots into a new lbl_80367840. */
s32 fn_800B74AC(void);


s32 fn_800B7580(void);


s32 fn_800B7658(s32 arg0);


s32 fn_800B76D0(u32 arg0);


void fn_800B7748(s32 arg0);


s32 fn_800B7790(s32 arg0);


s32 fn_800B7828(s32 arg0);


void fn_800B7890(void *arg0);


u8 fn_800B78D4(void);


u8 fn_800B78F0(void);


u8 fn_800B790C(void);


u8 fn_800B7938(void);


s32 fn_800B7948(void);


s32 fn_800B796C(void);


s32 fn_800B7990(void);


s32 fn_800B79B4(s32 arg0);


s32 fn_800B79E4(void);


s32 fn_800B7A08(void);


s32 fn_800B7A2C(u32 arg0);
#pragma cplusplus on
extern "C" s32 fn_800B7A80(void);
#pragma global_optimizer off
#pragma opt_common_subs off
#pragma opt_common_subs reset
#pragma global_optimizer reset
#pragma cplusplus reset
s32 fn_800B7C04(void);


s32 fn_800B7C28(void);
#pragma cplusplus on
extern "C" s32 fn_800B7C4C(s32 arg0, s32 arg1);


extern "C" s32 fn_800B7D08(s32 arg0, s32 arg1);


extern "C" s32 fn_800B7DB4(s32 arg0, s32 arg1);
#pragma cplusplus reset
s32 fn_800B7E60(s32 arg0, u32 arg1, s32 arg2);
#pragma cplusplus on
extern "C" s32 fn_800B7EF8(s32 arg0);
#pragma cplusplus reset

s32 fn_800B7F98(s32 arg0, s32 arg1, s32 arg2);


s32 fn_800B7FD8(s32 arg0, u32 arg1, s32 arg2);


s32 fn_800B8070(s32 arg0, u32 arg1);


s32 fn_800B8108(void);


s32 fn_800B812C(void);


s32 fn_800B8150(void);


s32 fn_800B8174(void);


s32 fn_800B8198(void);


s32 fn_800B81C0(void);


void fn_800B8208(s32 arg0);


s32 fn_800B8250(s32 arg0, s32 arg1, s32 arg2, s32 arg3);


extern u8 lbl_8032BB58[];
s32 fn_800B8298(s8 arg0, s8 arg1);


s32 fn_800B82D8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);


s32 fn_800B8340(s32 arg0, s32 arg1, s32 arg2);


s32 fn_800B83A4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);


/* Script command: set up and run a battle between two units by deployment id. */
s32 fn_800B841C(u8 attackerId, u8 defenderId, u8 flag);


s32 fn_800B850C(s32 arg0, s8 arg1, s16 arg2);


s32 fn_800B8534(void);


s32 fn_800B85EC(const char *);


s32 fn_800B861C(const char *);
#pragma optimization_level 2
u32 fn_800B864C(u8 *p);
#pragma optimization_level 4
s32 fn_800B870C(u32 arg0);


s32 fn_800B874C(u32 arg0);


u8 fn_800B8790(void);


s32 fn_800B87B4(void);


void fn_800B8804(s32 arg0);


s32 fn_800B8840(void);


s32 fn_800B8864(s32 arg0);


s32 fn_800B8894(s32 arg0);


u8 fn_800B88C4(void);


s32 fn_800B88E8(void);


void fn_800B8938(s32 arg0);


s32 fn_800B8974(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);


u8 fn_800B8A04(void);


s32 fn_800B8A28(u8 arg0, s32 arg1);
#pragma use_lmw_stmw on
s32 fn_800B8A5C(s32 arg0, s32 arg1, u32 arg2, s32 arg3, s32 arg4);
#pragma use_lmw_stmw reset
s32 fn_800B8AD8(s32);


s32 fn_800B8AFC(s8 arg0, s32 arg1);
#pragma use_lmw_stmw on
s32 fn_800B8B24(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u32 arg4, s32 arg5);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
s32 fn_800B8BA8(s32 arg0, s32 arg1, s32 arg2, u32 arg3, s32 arg4, s32 arg5, s32 arg6);
#pragma use_lmw_stmw reset

s32 fn_800B8C34(s32 arg0, s32 arg1, s32 arg2, u32 arg3, s32 arg4);


s32 fn_800B8CB0(s32 arg0, s32 arg1, u32 arg2, s32 arg3, s32 arg4, s32 arg5);


void fn_800B8D34(void);


s32 fn_800B8D54(u32 arg0, u32 arg1, u32 arg2, u32 arg3);


s32 fn_800B8DE4(u32 arg0, u32 arg1, u32 arg2);


s32 fn_800B8E5C(u32 arg0, u32 arg1);


s32 fn_800B8EBC(void);


/* Open a message window for msgPtr; multi-line if expanded text has a newline. */
s32 fn_800B8ED0(u32 msgPtr);


extern void fn_8006F6A4(u32 arg0, u32 arg1, u32 arg2);
s32 fn_800B8F98(u32 arg0);


extern void fn_80070018(u32 arg0, u32 arg1, u32 arg2);
s32 fn_800B8FFC(u32 arg0);


extern void fn_80070018(u32 arg0, u32 arg1, u32 arg2);
s32 fn_800B9060(u32 arg0);


s32 fn_800B90C4(u32 arg0);


s32 fn_800B9130(u32 arg0, s32 arg1);


s32 fn_800B91AC(u32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);


s32 fn_800B9258(u32 arg0, s32 arg1, s32 arg2);


s32 fn_800B92EC(u32 arg0, s32 arg1);


s32 fn_800B9368(u32 arg0);


s32 fn_800B93D4(u32 arg0, s32 arg1);


s32 fn_800B9450(u32 arg0, s32 arg1);


s32 fn_800B94CC(u32 arg0, s32 arg1);


s32 fn_800B9548(u32 arg0);


s32 fn_800B95B4(u32 arg0, s32 arg1);


/* Script command: play a colored, scaled effect on a named script object at (x,y). */
s32 fn_800B9630(u32 name, s32 slot, s32 x, s32 y, s32 scalePct, u32 rgb);


s32 fn_800B9724(u32 arg0, s32 arg1, s32 arg2);


s32 fn_800B97B8(u32 arg0, s32 arg1);


s32 fn_800B983C(u32 arg0, s32 arg1);


s32 fn_800B98B8(u32 arg0);
#pragma optimization_level 1
void fn_800B995C(void *arg0);
#pragma optimization_level 4
s32 fn_800B99B8(u32 arg0, s32 arg1);


s32 fn_800B9A34(u32 arg0, s32 arg1);


s32 fn_800B9A9C(u32 arg0, s32 arg1);


s32 fn_800B9B58(u32 arg0, s32 arg1);


s32 fn_800B9CD4(u32, s32, s32, s32, u32, f32);

void fn_800B9C14(u32 name, s32 x, s32 y, s32 frames, u32 arg4);


void fn_800B9C38(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);


s32 fn_800B9CD4(u32 name, s32 x, s32 y, s32 frames, u32 arg4, f32 scale);


void fn_800B9EA8(u8 *arg0, u8 *arg1, s32 arg2);


s32 fn_800BA138(u32 name, s32 x, s32 y);


s32 fn_800BA230(u32 arg0, s32 arg1);


/* Script command: look up a sound by name and tween/set a typed parameter (percent-scaled for types 5-7). */
s32 fn_800BA298(u32 name, s32 type, s32 mode, s32 valueA, s32 valueB, s32 frames);


s32 fn_800BA38C(u32 arg0, s32 arg1, s32 arg2);


s32 fn_800BA438(u32 arg0, s32 arg1);


s32 fn_800BA4A8(u32 arg0);


s32 fn_800BA528(u32 arg0);


s32 fn_800BA5AC(u32 arg0);


s32 fn_800BA638(s32 arg0);


s32 fn_800BA69C(u8 arg0, s32 arg1);


s32 fn_800BA75C(s8 arg0, s8 arg1, s8 arg2);


s32 fn_800BA784(void);


s32 fn_800BA8F8(u8 arg0);


s32 fn_800BA96C(void);


extern void *fn_801A46BC(u32 *);
extern s32 fn_8000D354(s8 *);
extern s32 fn_800A87D4(s32);
s32 fn_800BA9BC(void);


s32 fn_800BAAD4(void);


s32 fn_800BAB64(u8 arg0);


s32 fn_800BABFC(void);


void fn_800BAC70(s32 arg0);


s32 fn_800BACCC(void);


void fn_800BAD40(s32 arg0);


s32 fn_800BAD9C(s32 arg0, s32 arg1);


s32 fn_800BAE4C(s32 arg0, s32 arg1);


s32 fn_800BAEAC(void);


s32 fn_800BAEF8(void);


s32 fn_800BAF1C(s32 arg0);


s32 fn_800BAF80(s32 arg0);


s32 fn_800BAFE4(s32 arg0);


s32 fn_800BB018(s32 arg0);


u8 fn_800BB04C(s32 arg0);


s32 fn_800BB080(s32 arg0);


s32 fn_800BB0B4(s32 arg0);


void fn_800BB0E8(void);


s32 fn_800BB9E0(void);


s32 fn_800BB9E8(u8 arg0);
#pragma optimization_level 3
s32 fn_800BBA38(void *arg0, void *arg1, s32 mode);
#pragma optimization_level reset
s32 fn_800BBB58(s32 arg0, s32 arg1);


u8 fn_800BBC14(void);


s32 fn_800BBC40(void);


s32 fn_800BBC50(void);


s16 fn_800BBC58(u8 arg0, s32 arg1);


u8 fn_800BBCFC(s8 arg0, s8 arg1);


u8 fn_800BBD20(s8 arg0, s8 arg1);


u8 fn_800BBD44(s8 arg0, s8 arg1);


u16 fn_800BBD68(void);


s32 fn_800BBD9C(u32 arg0, void *arg1);


u32 fn_800BBE1C(u32 arg0, void *arg1);


s32 fn_800BBE9C(u8 arg0,s32 arg1);


s32 fn_800BBF04(u8 unitId, s32 slotIndex);


s32 fn_800BBFD0(u8 unitId);


s32 fn_800BC0A4(u8 arg0, s32 arg1);


/* Mark the given inventory slot as droppable if the unit has none already. */
s32 fn_800BC11C(u8 unitId, s32 slotIndex);


s32 fn_800BC204(u8 arg0);


typedef struct { void *x0; u8 x4; u8 b7 : 1; u8 b6 : 1; u8 rest : 6; } Item8;
typedef struct { u8 pad[0x188]; void *x188; u8 pad2[0x280 - 0x18c]; } Unit_800BC29C;
static inline Unit_800BC29C *GetUnit(u8 id) {
    extern u8 lbl_802B14E4[],lbl_802CA264[],lbl_802CA518[]; return id ? &((Unit_800BC29C *)lbl_802B14E4)[id - 1] : 0; }
s32 fn_800BC29C(u8 id);

s8 fn_800BC380(u8 arg0);


s8 fn_800BC3F4(u8 arg0);


s32 fn_800BC458(u8 arg0, s32 arg1);


u8 fn_800BC4FC(u8 arg0, s32 arg1);


s32 fn_800BC588(u8 arg0, s32 arg1);


s32 fn_800BC5FC(u8 arg0);


u8 fn_800BC684(u8 arg0);


s32 fn_800BC6E8(u8 arg0, s32 arg1, s32 arg2);


s32 fn_800BC760(u8 arg0, s8 arg1);


s32 fn_800BC7C8(u8 arg0, s32 arg1);


s32 fn_800BC82C(u8 arg0, s32 arg1);


s32 fn_800BC8A8(u8 arg0, s32 arg1);


s32 fn_800BC90C(u8 arg0, s32 arg1);


s32 fn_800BC970(u8 arg0, s32 arg1);


s32 fn_800BC9D4(u8 arg0, s32 arg1);


s32 fn_800BCA38(u8 arg0, s32 arg1);


s16 fn_800BCADC(void);


s16 fn_800BCAEC(void);


u8 fn_800BCAFC(void);


s16 fn_800BCB0C(s32 arg0, s16 arg1);


extern u16 lbl_80330708[700];
s32 fn_800BCB24(s32 arg0);


s32 fn_800BCB38(s32 arg0, s32 arg1);


extern u16 lbl_80330708[];
s32 fn_800BCB70(void);


s32 fn_800BCB80(s32 arg0);


s32 fn_800BCBBC(u8 arg0, u8 arg1, u8 arg2, u8 arg3);


u8 fn_800BCC04(void);


void fn_800BCC14(s8 arg0);


s16 fn_800BCC24(void);


void fn_800BCC34(s16 arg0);
#pragma peephole off
s32 fn_800BCC44(s8 *);
#pragma peephole reset
s32 fn_800BCC88(u8 arg0);

extern u8 lbl_802EF4C8[24];
u8 fn_800BCD24(void);


u8 fn_800BCD34(void);


u8 fn_800BCD58(void);


s32 fn_800BCD7C(u8 arg0);


s32 fn_800BCDF0(u8 arg0);


s32 fn_800BCE64(u32 arg0, s32 arg1);


s32 fn_800BCED4(u32 arg0, void *arg1);


s32 fn_800BCF44(u8 arg0, s32 arg1);


s32 fn_800BCF9C(u8 arg0, s32 arg1);


s32 fn_800BCFF4(u8 arg0);


s32 fn_800BD034(u8 arg0);


s32 fn_800BD08C(u8 arg0);


extern u16 lbl_802B14E4[];
s32 fn_800BD0CC(u8 arg0);


s32 fn_800BD10C(u8 arg0);


/* Script: have rescuerId carry rescueeId (place beside, link, refresh map). */
s32 fn_800BD1A4(u8 rescuerId, u8 rescueeId);


s32 fn_800BD284(u8 arg0);


s32 fn_800BD334(u8 arg0, s32 arg1);


s32 fn_800BD388(u8 arg0, s32 arg1);


s32 fn_800BD3DC(u8 arg0);


u8 fn_800BD424(u8 arg0);


u8 fn_800BD470(u8 arg0);


u8 fn_800BD4C0(s32 mapX, s32 mapY);


u8 fn_800BD5AC(const char *name);


void fn_800BD5E0(s32 arg0);


extern u16 lbl_802CA264[50];
u8 fn_800BD610(s32 arg0);


/* Script UnitSet: write member mid on unit id (level/exp/gauge/HP/dispos); unsupported mids return 0. */
s32 fn_800BD638(u8 id, s32 mid, s32 val);


s32 fn_800BD704(u8 id,u32 property);


void fn_800BDA9C(u8 *arg0, void *arg1);


void fn_800BDAF8(u8 *arg0, void *arg1);


void fn_800BDB54(s32 arg0, s32 arg1);


void fn_800BDB78(s32 arg0, s32 arg1);


s32 fn_800BDB9C(s32 arg0, s32 arg1);


static inline s32 EventFlag_Find(s32 base, s32 name) {
    u32 hash = fn_8000D598(name);
    s32 walk = base;
    s32 i = 0;
    do {
        if (hash == *(u32 *)(walk + 0x180) && strcmp(*(s32 *)walk, name) == 0) return i;
        i++;
        walk += 4;
    } while (i < 0x60);
    return -1;
}
#pragma use_lmw_stmw on
void fn_800BDBC8(s32 arg0, s32 arg1);
#pragma dont_inline on
#pragma use_lmw_stmw on
#pragma dont_inline off
void fn_800BDC68(void *arg0, void *arg1);
#pragma dont_inline reset
#pragma dont_inline off
s32 fn_800BDD08(s32 arg0, s32 arg1);
#pragma dont_inline reset
#pragma push
#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma scheduling on
#pragma push
#pragma optimization_level 4
typedef struct { void *keys[0x60]; s32 vals[0x60]; } S_800BDDCC;
void fn_800BDDCC(void *s_, s32 k_);
#pragma pop
#pragma pop
void fn_800BDE40(void *arg0, s32 arg1);


void fn_800BDED8(void *arg0);
#pragma push
#pragma optimization_level 4
void fn_800BE068(void *arg0);
#pragma pop
void fn_800BE228(s32 *flags);
#pragma global_optimizer off
s32 fn_800BE2F4(void);
#pragma optimization_level 3
s32 fn_800BE3CC(void *unitA, void *unitB, u8 mode, s32 parent);
#pragma optimization_level 3
#pragma optimization_level reset
/* True if this talk entry's mode and persons match lbl_8031FFC0 (either order). */
s32 fn_800BE57C(void *entry);
#pragma global_optimizer on
/* Find the index-th kind-0xE (talk) event, spawn lbl_8028D4F8 on it, clear run-flag and UI input. */
void fn_800BE658(s32 index, s32 parent);


void fn_800BE728(s32 arg0);


s16 fn_800BE798(s32 arg0);
#pragma scheduling on
#pragma push
#pragma dont_inline off
typedef struct { u8 pad[0xc]; u8 type; u8 pad2[7]; s16 x14; } Ev;
static inline Ev *NthEvent(s32 type, s32 n) {
    Ev *fn_80013B60(Ev *);
    s32 i;
    Ev *p = fn_80013B60(0);
    i = 0;
    while (p) {
        if (p->type == type) {
            if (i++ == n) break;
        }
        p = fn_80013B60(p);
    }
    return p;
}
u32 fn_800BE800(s32 n);
#pragma pop
extern u8 lbl_80317334[];
extern s32 lbl_80368320;
s32 fn_800BE890(s32 arg0);


s32 fn_800BE914(void);


s32 fn_800BE968(u8 arg0, s8 arg1, s8 arg2);


s32 fn_800BEAC0(s32 parent, u8 arg1, s8 arg2, s8 arg3);
#pragma optimization_level 3
s32 fn_800BEC5C(void *arg0);
#pragma optimization_level 3
s32 fn_800BED64(void);
#pragma optimization_level 3
s32 fn_800BEEF4(s32 parent);
#pragma optimization_level reset

#pragma optimization_level reset

#pragma optimization_level reset
s32 fn_800BF0A8(void *entry);
#pragma optimization_level 3
s32 fn_800BF1E8(void);
#pragma optimization_level reset
s32 fn_800BF32C(s32 parent);


/* True if this talk entry's persons match the UI unit pair (order or swapped). */
s32 fn_800BF494(void *entry);


s32 fn_800BF574(s32 arg0);


s32 fn_800BF604(s32 arg0);


s32 fn_800BF694(void);
#pragma optimization_level 3
s32 fn_800BF69C(s32 parent);
#pragma optimization_level reset
s32 fn_800BF87C(void *arg0);
#pragma dont_inline on
#pragma global_optimizer off
s32 fn_800BF9D8(void *arg0);
#pragma global_optimizer reset
#pragma dont_inline reset
s32 fn_800BFB10(void);


extern u16* const lbl_8036A0D0;
s32 fn_800BFCA8(s32 arg0);


s32 fn_800BFECC(void *arg0);


/* If any kind-2 event entry has its flag set, start E_EventCaller under parent and return 1. */
s32 fn_800BFF30(s32 parent);


s32 fn_800C000C(s32 parent);


extern s32 lbl_80367FCC;
void fn_800C0190(void *arg0);


s32 fn_800C01CC(s32 parent);


u32 fn_800C02D4(void *arg0);


s32 fn_800C03DC(void *arg0);


s32 fn_800C044C(s32 arg0);


s32 fn_800C04B0(s32 arg0, u8 (*arg1)(void *));


void fn_800C054C(void *proc);


void fn_800C0624(void *arg0);


int fn_800C0658(void);


/* Restore battle-map UI after BMapSuspend: reset UI, restore saved BMap procs, restart the event. */
void fn_800C068C(void);


/* Save BMapMain/BMapPlph state, ensure BMap exists, and switch context for an event. */
void fn_800C0750(void);


void fn_800C0818(u8 flag);


void fn_800C08AC(void *arg0, void *arg1);


void fn_800C0924(void);


void fn_800C0980(void);


void fn_800C09A0(void);


void fn_800C09E4(s32 arg0);


void fn_800C0A24(void *arg0);


void fn_800C0A60(void *arg0);


s32 fn_800C0ACC(void);


s32 fn_800C0AE0(void);


s32 fn_800C0AF4(void);


extern u8 lbl_8028D4D0[16];
void fn_800C0BAC(s32 arg0);


void fn_800C0BD8(void);


void fn_800C0C1C(void);


void fn_800C0C54(void);


void fn_800C0CA4(void *arg0);


/* Copy the EFB into the capture buffer, then draw it as a Z-rotated textured strip. */
void fn_800C0CDC(void *cap);


s32 GXGetTexBufferSize(s32, s32, s32, s32, s32);
void *fn_800C45B8(s32, void *, s32);
void GXInitTexObj(void *, void *, s32, s32, s32, s32, s32, s32);
void GXInitTexObjLOD(void *, s32, s32, s32, s32, s32, f32, f32, f32);
void fn_800C0EEC(u8 *obj);
#pragma optimization_level 3
void fn_800C0F94(void);
#pragma optimization_level reset
s32 fn_800C1010(void);


void fn_800C1060(s32 arg0);


void fn_800C10B4(void);


void fn_800C10D4(void *arg0);


void fn_800C11F4(void *arg0);


void fn_800C1208(void);


void fn_800C1360(void *arg0);


void fn_800C14D0(void *proc);


typedef f32 Mtx[3][4];
typedef struct { u8 b[0x20]; } TexObj;
void fn_800C15A8(void);
#pragma optimization_level 2
/* Set up map blend-mode TEV (ortho UV, texture, blend ops). Returns 0 if blend off. */
s32 fn_800C1730(void);
#pragma optimization_level 4
void fn_800C1984(void);
#pragma push
#pragma optimization_level 3
#pragma peephole off
#pragma opt_common_subs off
void fn_800C19E8(u8 *src);
#pragma pop
void fn_800C1BDC(void);
#pragma opt_strength_reduction reset
void fn_800C1E24(void);


s32 fn_800C1F1C(void *arg0, void **arg1);
#pragma push
#pragma optimization_level 4
char *fn_800C2048(s8 arg0, s8 arg1);
#pragma pop
void fn_800C221C(void);
#pragma global_optimizer off
#pragma global_optimizer on
s32 fn_800C273C(void *arg0, u16 arg1);
#pragma push
#pragma global_optimizer off
void fn_800C2750(void);
#pragma pop
extern u8 lbl_8028D768[16];
void fn_800C28A0(s32 arg0);


void fn_800C28CC(void);


void fn_800C28EC(void);


void fn_800C2930(s32 arg0, s32 arg1);
#pragma scheduling on

#pragma scheduling reset

#pragma optimization_level 2

#pragma optimization_level reset

#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma global_optimizer off
#pragma scheduling on

#pragma scheduling reset
#pragma global_optimizer on
#pragma opt_common_subs reset
#pragma use_lmw_stmw reset

extern struct Unit;

#pragma optimization_level 3

#pragma optimization_level reset

/* Return index of first empty convoy item slot, or -1 if full. */

#include "common.h"
extern u8 lbl_8032FF08[];
extern void fn_80148888(u32*, s16);
extern void fn_80146B00(void);
#include "global.h"
extern u16 lbl_80317338[];

extern u16 lbl_80317338[4976];

u16 fn_800AF704(s32 arg0);


void fn_800AF71C(s32 slot, u16 volume);


void fn_800AF7F0(s32 arg0, u8 arg1);


void fn_800AF96C(s32 arg0, u8 arg1);


void fn_800AFAFC(s32 arg0, u8 arg1);


extern f64 lbl_80369CC0;
extern f32 lbl_80369CC8;
extern f32 lbl_80369CCC;
extern f32 lbl_80369CB0;
extern f32 lbl_80369CD0;
typedef struct { u16 flags; u8 pad[0xa]; f32 xc; f32 x10; u8 pad2[4]; f32 x18; u8 pad3[0x13c - 0x1c]; } Fade;
typedef struct { u8 pad[0xf8]; Fade *fades; u8 pad2[0x24]; u16 x120; } SoundSys2;
void fn_800AFC54(s32 i);
#pragma optimization_level 3
#pragma global_optimizer off
#pragma push
#pragma optimization_level 4
typedef struct { u16 flags; u8 pad[0xa]; f32 xc; f32 x10; f32 x14; f32 x18; u8 pad3[0x13c - 0x1c]; } Fade_800AFCFC;
typedef struct { u8 pad[0xf8]; Fade_800AFCFC *fades; u8 pad2[0x26]; u16 x122; } SoundSys8;
void fn_800AFCFC(s32 i);
#pragma pop
#pragma push
#pragma optimization_level 4
#pragma dont_inline off
typedef struct { u16 flags; u16 slot; u8 pad[0x18]; u16 vol; u16 x1e; u8 pad1[0xc]; void *x2c; u8 pad2[0x20]; void *x50; u8 pad3[0x60]; void *xb4; u8 pad4[0x20]; void *xd8; u8 pad5[0x13c - 0xdc]; } Fade_800AFE0C;
typedef struct { u8 pad[0xf8]; Fade_800AFE0C *fades; s32 xfc; u8 pad2[0x24]; u16 lock; u16 pad3; s32 level; u8 pad4[0x12]; u16 slots[8]; } SoundSys7;
static inline void SndLock(void) {
    extern u16 lbl_80317338[4976];
    s32 OSDisableInterrupts(void);
    if (((SoundSys7 *)lbl_80317338)->lock == 0) ((SoundSys7 *)lbl_80317338)->level = OSDisableInterrupts();
    ((SoundSys7 *)lbl_80317338)->lock++;
}
static inline void SndUnlock(void) {
    extern u16 lbl_80317338[4976];
    s32 OSRestoreInterrupts(s32);
    if (((SoundSys7 *)lbl_80317338)->lock != 0) {
        if (--((SoundSys7 *)lbl_80317338)->lock == 0) OSRestoreInterrupts(((SoundSys7 *)lbl_80317338)->level);
    }
}
void fn_800AFE0C(s32 i);
#pragma pop
#pragma push
#pragma optimization_level 3
#pragma opt_strength_reduction on
void fn_800AFF28(s32 arg0, u32 arg1);
#pragma pop
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
void fn_800B080C(s32 arg0, s32 arg1, s32 arg2);

void fn_800B0AC8(void *arg0, void *arg1);


s32 fn_800B0AEC(u16 *dstL, u32 nL, u16 *dstR, u32 nR, u32 ch) {
    extern u16 lbl_80317338[4976];
    u32 n;
    u8 *bp;
    s16 *sp;
    u8 *entry;
    u8 *side;
    u16 flags;
    u32 lim;
    StreamB *bufferSlot;
    u8 *start;

    entry = *(u8 **)((u8 *)lbl_80317338 + 0xF8) + (u8)ch * 0x13C;
    if (dstL == 0 && dstR == 0 && nL == 0 && nR == 0) {
        return 0;
    }
    *(s32 *)(entry + 0x28) = 0;
    flags = *(u16 *)entry;
    if ((flags & 0x8006) != 0 || *(u16 *)((u8 *)lbl_80317338 + 0x12C) != 0) {
        if (!(flags & 0x100)) {
            while (nL != 0) {
                *dstL++ = 0;
                nL--;
                *(s32 *)(entry + 0x28) += 1;
            }
            while (nR != 0) {
                *dstR++ = 0;
                nR--;
                *(s32 *)(entry + 0x28) += 1;
            }
            return *(s32 *)(entry + 0x28);
        } else {
            { s32 count = (nL / 14) * 8;
            count /= 2;
            while (count != 0) { *dstL++ = 0; count--; } }
            { s32 count = (nR / 14) * 8;
            count /= 2;
            while (count != 0) { *dstR++ = 0; count--; } }
            return nL + nR;
        }
    }
    if (ch & 0x100) {
        side = entry + 0xB4;
    } else {
        side = entry + 0x2C;
    }
    if (flags & 0x100) {
        bufferSlot=(StreamB *)(side + *(u16 *)(side + 0x4C)*4);
        start = (u8 *)bufferSlot->buffers[0];
        start += *(u32 *)(side + 0x44);
        bp = start;
        n = ((nL + 0xD) / 14) * 8;
        while (n != 0) {
            *(u8 *)dstL = *bp;
            bp++;
            n--;
            dstL = (u16 *)((u8 *)dstL + 1);
            *(u32 *)(side + 0x44) += 1;
            *(u32 *)(side + 0x38) += 1;
            if (*(u32 *)(side + 0x44) >= *(u32 *)(side + (*(u16 *)(side + 0x4C) * 4) + 0x3C)) {
                if (*(s16 *)(side + 0x54) == 0 && !(*(u16 *)entry & 0x4000)) {
                    *(u32 *)(side + 0x38) -= *(u32 *)(side + 0x44);
                    *(u32 *)(side + 0x44) = 0;
                    bp = (u8 *)*(u32 *)(side + *(u16 *)(side + 0x4C) * 4 + 0x2C);
                    continue;
                } else {
                    *(s16 *)(side + 0x54) = 0;
                    *(u32 *)(side + 0x44) = 0;
                    *(u16 *)(side + 0x4C) = 1 - *(u16 *)(side + 0x4C);
                    bp = (u8 *)*(u32 *)(side + *(u16 *)(side + 0x4C) * 4 + 0x2C);
                }
            }
            if (*(u32 *)(side + 0x38) >= *(u32 *)(entry + 0x20)) {
                u16 flags;
                *(u32 *)(side + 0x38) = *(u32 *)(entry + 0x24);
                flags = *(u16 *)entry;
                if (!(flags & 0x200)) {
                    *(u16 *)entry = flags | 4;
                    break;
                }
            }
        }
        {
        u32 count = ((nR + 0xD) / 14) * 8;
        while (count != 0) {
            *(u8 *)dstR = *bp;
            bp++;
            count--;
            dstR = (u16 *)((u8 *)dstR + 1);
            *(u32 *)(side + 0x44) += 1;
            *(u32 *)(side + 0x38) += 1;
            if (*(u32 *)(side + 0x44) >= *(u32 *)(side + (*(u16 *)(side + 0x4C) * 4) + 0x3C)) {
                if (*(s16 *)(side + 0x54) == 0 && !(*(u16 *)entry & 0x4000)) {
                    *(u32 *)(side + 0x38) -= *(u32 *)(side + 0x44);
                    *(u32 *)(side + 0x44) = 0;
                    bp = (u8 *)*(u32 *)(side + *(u16 *)(side + 0x4C) * 4 + 0x2C);
                    continue;
                } else {
                    *(s16 *)(side + 0x54) = 0;
                    *(u32 *)(side + 0x44) = 0;
                    *(u16 *)(side + 0x4C) = 1 - *(u16 *)(side + 0x4C);
                    bp = (u8 *)*(u32 *)(side + *(u16 *)(side + 0x4C) * 4 + 0x2C);
                }
            }
            if (*(u32 *)(side + 0x38) >= *(u32 *)(entry + 0x20)) {
                u16 flags;
                *(u32 *)(side + 0x38) = *(u32 *)(entry + 0x24);
                flags = *(u16 *)entry;
                if (!(flags & 0x200)) {
                    *(u16 *)entry = flags | 4;
                    break;
                }
            }
        }
        }
        *(s32 *)(entry + 0x28) = (s32)(nL + nR);
    } else {
        StreamB *pcmBufferSlot;
        
        pcmBufferSlot=(StreamB *)(side + *(u16 *)(side + 0x4C)*4);
        sp = (s16 *)((u8 *)pcmBufferSlot->buffers[0] + (*(u32 *)(side + 0x44) & ~1U));
        while (nL != 0) {
            *dstL = *sp;
            sp++;
            nL--;
            dstL++;
            *(s32 *)(entry + 0x28) += 1;
            *(u32 *)(side + 0x44) += 2;
            *(u32 *)(side + 0x38) += 2;
            if (*(u32 *)(side + 0x44) >= *(u32 *)(side + (*(u16 *)(side + 0x4C) * 4) + 0x3C)) {
                if (*(s16 *)(side + 0x54) == 0 && !(*(u16 *)entry & 0x4000)) {
                    *(u32 *)(side + 0x38) -= *(u32 *)(side + 0x44);
                    *(u32 *)(side + 0x44) = 0;
                    sp = (s16 *)*(u32 *)(side + *(u16 *)(side + 0x4C) * 4 + 0x2C);
                    continue;
                } else {
                    *(s16 *)(side + 0x54) = 0;
                    *(u32 *)(side + 0x44) = 0;
                    *(u16 *)(side + 0x4C) = 1 - *(u16 *)(side + 0x4C);
                    sp = (s16 *)*(u32 *)(side + *(u16 *)(side + 0x4C) * 4 + 0x2C);
                }
            }
            if (*(u32 *)(side + 0x38) >= *(u32 *)(entry + 0x20)) {
                u16 flags;
                *(u32 *)(side + 0x38) = *(u32 *)(entry + 0x24);
                flags = *(u16 *)entry;
                if (!(flags & 0x200)) {
                    *(u16 *)entry = flags | 4;
                    break;
                }
            }
        }
        while (nR != 0) {
            *dstR = *sp;
            sp++;
            nR--;
            dstR++;
            *(s32 *)(entry + 0x28) += 1;
            *(u32 *)(side + 0x44) += 2;
            *(u32 *)(side + 0x38) += 2;
            if (*(u32 *)(side + 0x44) >= *(u32 *)(side + (*(u16 *)(side + 0x4C) * 4) + 0x3C)) {
                if (*(s16 *)(side + 0x54) == 0 && !(*(u16 *)entry & 0x4000)) {
                    *(u32 *)(side + 0x38) -= *(u32 *)(side + 0x44);
                    *(u32 *)(side + 0x44) = 0;
                    sp = (s16 *)*(u32 *)(side + *(u16 *)(side + 0x4C) * 4 + 0x2C);
                    continue;
                } else {
                    *(s16 *)(side + 0x54) = 0;
                    *(u32 *)(side + 0x44) = 0;
                    *(u16 *)(side + 0x4C) = 1 - *(u16 *)(side + 0x4C);
                    sp = (s16 *)*(u32 *)(side + *(u16 *)(side + 0x4C) * 4 + 0x2C);
                }
            }
            if (*(u32 *)(side + 0x38) >= *(u32 *)(entry + 0x20)) {
                u16 flags;
                *(u32 *)(side + 0x38) = *(u32 *)(entry + 0x24);
                flags = *(u16 *)entry;
                if (!(flags & 0x200)) {
                    *(u16 *)entry = flags | 4;
                    break;
                }
            }
        }
    }
    return *(s32 *)(entry + 0x28);
}

#pragma optimization_level 3
void fn_800B125C(s32 arg0, u32 arg1);
#pragma push
#pragma optimization_level 4
#pragma opt_pointer_analysis off
void fn_800B1368(void *arg0);
#pragma pop
