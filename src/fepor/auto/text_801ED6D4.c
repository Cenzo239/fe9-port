// Segment 0x801ed6d4-0x801edbc0 of fepor unit text_801EAA2C (tools/carve.py).
/* Functions from 0x801EAA2C to 0x801F18D4, found by decomp-toolkit. */
#include "common.h"

typedef struct CameraAnimVec { f32 x, y, z; } CameraAnimVec;
typedef struct CameraAnimState { CameraAnimVec eye, target; f32 zoom; } CameraAnimState;
typedef struct CameraAnimProc {
    u8 pad[0x34]; void *anim;
    CameraAnimState *prev, *current, *next, *future;
    u16 index, count, duration, elapsed;
} CameraAnimProc;

typedef struct String {
    u32 size;
    u32 cap;
    char *data;
} String;

typedef struct Unk5C {
    void *unk0;
    void *unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    u8 unk1E;
    u8 unk1F;
    u8 unk20;
    u8 unk21;
    s16 unk22;
    s16 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    u8 unk4C;
    s16 unk4E;
    s16 unk50;
    s16 unk52;
    s16 unk54;
    s32 unk58;
} Unk5C;

/* 0x6C-byte ARAM file-cache slot. */
typedef struct AramSlot {
    u8 unk_00[0x20];
    void *cbArg;              /* 0x20 */
    void *cbData;             /* 0x24 */
    char name[0x2B];          /* 0x28 */
    u8 flags;                 /* 0x53 */
    u32 nameHash;             /* 0x54 */
    s32 tick;                 /* 0x58 */
    struct AramSlot *prev;    /* 0x5C */
    struct AramSlot *next;    /* 0x60 */
    s32 size;                 /* 0x64 */
    u32 addr;                 /* 0x68 */
} AramSlot;

static inline void *AramFindFreeSlot(void) {
    extern u8 lbl_80332270[];
    u8 *slot = lbl_80332270;
    s32 i;
    for (i=255; i>=0; i--, slot+=0x6C) {
        if (*(s32 *)(slot+0x64) == 0) return slot;
    }
    return 0;
}

void fn_801EAA2C(s8 *arg0);


void fn_801EAA38(s32 arg0);


extern u16 lbl_8029A164[10];
s32 fn_801EAA88(void);


/* Create BMapAuxiliaryProc with name; child of parent if non-NULL. Requires units on list 5. */
void *fn_801EAABC(char *name, void *parent);
#pragma global_optimizer off
s32 fn_801EAB90(s32 unused, void *obj);
#pragma global_optimizer on
void fn_801EAC14(void *arg0);
// hoisted
#pragma cplusplus off
M2C_UNK fn_8000C070(void *, u8);
#pragma cplusplus reset


void fn_801EAC4C(s32 arg0);


void fn_801EAC90(void *arg0);


void fn_801EAE68(void *arg0);


void fn_801EAEC8(void *arg0);


void fn_801EAF34(s32 arg0);


void fn_801EAFB4(s32 arg0);


void fn_801EAFEC(s32 arg0);


void fn_801EB020(s32 arg0);


void fn_801EB058(s32 arg0);


void fn_801EB08C(void *arg0);


void fn_801EB23C(void *arg0);


void fn_801EB294(void *arg0);


void fn_801EB72C(void *arg0);


void fn_801EB7A8(s32 arg0);


void fn_801EB81C(s32 arg0);
#pragma global_optimizer off
#pragma opt_common_subs off
void fn_801EB98C(void *arg0);
#pragma opt_common_subs reset
#pragma global_optimizer reset
void fn_801EBB00(void *arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_801EBBB8(void *arg0);
#pragma global_optimizer on
void fn_801EBE00(void *arg0);


void fn_801EBE60(void);
#pragma optimization_level 3
void fn_801EBE88(void);
#pragma optimization_level reset
void fn_801EBF7C(void);


void fn_801EBFA0(void);


void fn_801EBFA4(void);


s32 fn_801EBFA8(void);
#pragma cplusplus on
extern "C" void fn_801EBFB0(void *arg0, void *arg1);


extern "C" void fn_801EC02C(void *self, void *ctx);
#pragma cplusplus on
extern "C" s16 fn_801EC140(void *arg0);
#pragma cplusplus reset

#pragma cplusplus reset

s32 fn_801EC17C(void);


s32 fn_801EC184(void *unused, u8 *obj);
#pragma cplusplus on
#pragma cplusplus reset


void fn_801EC370(void);


void **fn_801EC39C(void);


u8 fn_801EC3AC(void);


s32 fn_801EC3C0(s32 unused, u8 *arg1);
#pragma use_lmw_stmw on
void fn_801EC3E4(void *self, void *panel, void *entry);
#pragma cplusplus on
#pragma cplusplus reset

void fn_801EC4F0(void);


void *fn_801EC51C(void);


u8 fn_801EC52C(void);


s32 fn_801EC540(void);


void fn_801EC558(void);


void *fn_801EC584(void);


u8 fn_801EC594(void);


s32 fn_801EC5A8(void);


void fn_801EC5C0(void);


void *fn_801EC5EC(void);


u8 fn_801EC5FC(void);


s32 fn_801EC610(void);


void fn_801EC628(void);


void *fn_801EC654(void);


u8 fn_801EC664(void);


s32 fn_801EC678(void);


void fn_801EC690(void);


void *fn_801EC6BC(void);


s32 fn_801EC6CC(void);
#pragma global_optimizer off
s32 fn_801EC6D4(s32 unused, void *a, void *b);
#pragma global_optimizer reset
void fn_801EC74C(void);


void *fn_801EC778(void);


u8 fn_801EC788(void);


s32 fn_801EC79C(void);


void fn_801EC7B4(void);
#pragma push
#pragma use_lmw_stmw on
#pragma opt_propagation off
void fn_801EC7B8(void);
#pragma pop
extern void *lbl_803683C0;
void *fn_801ECE40(s32 arg0);
#pragma use_lmw_stmw on
s32 fn_801ECECC(s32 path, s32 buf, s32 size, s32 a3, s32 a4);

void *fn_801ED12C(s32 arg0);


void fn_801ED3D4(void);


void fn_801ED52C(s32 arg0);


AramSlot *fn_801ED6D4(AramSlot *list, AramSlot *cell)
{
  /* Insert cell into the ARAM free list by addr, coalescing adjacent free blocks. */
  AramSlot *prev;
  AramSlot *next;
  s32 *new_var;
  prev = NULL;
  next = list;
  goto loop_t;
  loop_b:
  if (prev != NULL)
  {
    if (cell->addr <= prev->addr)
    {
      goto loop_a;
    }
  }

  if (next == NULL)
  {
    goto loop_d;
  }
  if (next->addr > cell->addr)
  {
    goto loop_d;
  }
  loop_a:
  prev = next;

  next = next->next;
  loop_t:
  if (next != NULL)
  {
    goto loop_b;
  }

  loop_d:
  cell->next = next;

  cell->prev = prev;
  if (next != NULL)
  {
    next->prev = cell;
    if (next->addr == (cell->addr + cell->size))
    {
      cell->size = cell->size + next->size;
      next->size = 0;
      next->flags = 0;
      next = next->next;
      cell->next = next;
      if (next != NULL)
      {
        next->prev = cell;
      }
    }
  }
  if (prev != NULL)
  {
    prev->next = cell;
    new_var = &prev->size;
    if (cell->addr == (prev->addr + prev->size))
    {
      prev->size = (*new_var) + cell->size;
      *new_var = 0;
      prev->flags = 0;
      prev->next = next;
      if (next != NULL)
      {
        next->prev = prev;
      }
    }
    return list;
  }
  return cell;
}

void fn_801ED7D0(void *arg0) {
    s32 fn_8005E55C();
    M2C_FIELD(arg0, s32 *, 0x58) = fn_8005E55C();
}

void fn_801ED800(void *arg0) {
    void (*callback)(void *);
    extern s32 lbl_803683D0;

    callback = *(void (**)(void *))((u8 *)arg0 + 0x20);
    callback(*(void **)((u8 *)arg0 + 0x24));

    lbl_803683D0 -= 1;
}

void fn_801ED838(void) {
    extern s32 lbl_803683D0;
    lbl_803683D0 -= 1;
}

void fn_801ED848(void *arg0, void *arg1, void *arg2, void *arg3) {
    void DCInvalidateRange(void *, u32);
    s32 fn_8005E55C(void);
    void ARQPostRequest(void *, s32, s32, s32, s32, void *, s32, void *);
    void fn_801ED800(void *);
    extern s32 lbl_803683D0;

    lbl_803683D0++;
    *(void **)((char *)arg0 + 0x24) = arg3;
    *(void **)((char *)arg0 + 0x20) = arg2;
    *(s32 *)((char *)arg0 + 0x58) = fn_8005E55C();
    DCInvalidateRange(arg1, *(u32 *)((char *)arg0 + 0x64));
    ARQPostRequest(arg0, 0, 1, 0, *(s32 *)((char *)arg0 + 0x68), arg1, *(s32 *)((char *)arg0 + 0x64), fn_801ED800);
}

void fn_801ED8CC(void *arg0)
{
    extern u8 lbl_802EF4C8[];
    extern void *lbl_8029A734[];
    extern u8 lbl_8027F26C[];
    void *fn_8000E0E4(void *);
    void fn_8000D864(s32, void *);
    void fn_801B79A0(void *, s32, void *, s32);

    fn_8000D864(0, fn_8000E0E4(lbl_8029A734[lbl_802EF4C8[0x14]]));
    fn_801B79A0(fn_8000E0E4(lbl_8027F26C + 0x17E), 0, arg0, 0);
}

void fn_801ED940(s32 arg0) {
    M2C_UNK fn_80024398(M2C_UNK *, s32, M2C_UNK);
    extern u8 lbl_803392B8[];

    fn_80024398((M2C_UNK *)lbl_803392B8, arg0, 0);
}

void fn_801ED970(void *arg0, void *arg1)
{
    extern u8 lbl_8027F26C[];
    extern u8 lbl_8029A5FC[];
    extern u8 lbl_80366F00;

    extern void *fn_8000BCA4(void *);
    extern void *fn_8000CAA0(void *, void *);

    u8 *entry;
    void *value;

    value = fn_8000BCA4(lbl_8027F26C + 0x186);

    entry = (u8 *)fn_8000CAA0(lbl_8029A5FC, value);

    *(void **)(entry + 0x30) = arg0;
    entry[0x38] = 2;

    fn_8000CAA0(&lbl_80366F00, arg1);
}

void fn_801ED9DC(void *arg0, void *arg1)
{
    extern u8 lbl_8027F26C[];
    extern u8 lbl_8029A5FC[];
    extern u8 lbl_80366F00;

    extern void *fn_8000BCA4(void *);
    extern void *fn_8000CAA0(void *, void *);

    u8 *entry;
    void *value;

    value = fn_8000BCA4(lbl_8027F26C + 0x186);

    entry = (u8 *)fn_8000CAA0(lbl_8029A5FC, value);

    *(void **)(entry + 0x30) = arg0;
    entry[0x38] = 3;

    fn_8000CAA0(&lbl_80366F00, arg1);
}

void fn_801EDA48(s32 arg0, s32 arg1) {
    void *fn_8000CAA0(void *, s32);
    extern u8 lbl_8029A5FC[];
    void *temp_r3;

    temp_r3 = fn_8000CAA0(lbl_8029A5FC, arg1);
    *(s32 *)((u8 *)temp_r3 + 0x30) = arg0;
    *(u8 *)((u8 *)temp_r3 + 0x38) = 1;
}

void fn_801EDA88(s32 arg0, s32 arg1) {
    void *fn_8000CAA0(void *, s32);
    extern u8 lbl_8029A5FC[];
    void *temp_r3;

    temp_r3 = fn_8000CAA0(lbl_8029A5FC, arg1);
    *(s32 *)((u8 *)temp_r3 + 0x30) = arg0;
    *(u8 *)((u8 *)temp_r3 + 0x38) = 0;
}

void fn_801EDAC8(void *arg0) {
    M2C_UNK fn_80169714(s32);
    M2C_UNK fn_8016978C(s32);
    u8 temp_r0;

    temp_r0 = M2C_FIELD(arg0, u8 *, 0x38);
    switch ((s32) temp_r0) {                        /* irregular */
    case 2:
        fn_80169714(M2C_FIELD(arg0, s32 *, 0x18));
        fn_8000C070(arg0, 0x63);
        return;
    case 3:
        fn_8016978C(M2C_FIELD(arg0, s32 *, 0x18));
        fn_8000C070(arg0, 0x63);
        return;
    }
}

void fn_801EDB38(void *arg0) {
    void fn_8016969C(void);
    switch ((s32)*(u8 *)((char *)arg0 + 0x38)) {
    case 2:
    case 3:
        fn_8016969C();
        break;
    }
}

void fn_801EDB70(void *arg0) {
    u8 temp_r0;

    M2C_FIELD(arg0, s16 *, 0x3A) = -1;
    M2C_FIELD(arg0, s8 *, 0x39) = 1;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    temp_r0 = *(u8 *)((char *)arg0 + 0x38);
    switch ((s32)temp_r0) {
    case 1:
        fn_8000C070(arg0, 0xA);
        break;
    }
}

extern u32 jumptable_8029A7AC[9];
void fn_801EDBC0(void *arg0);


void fn_801EDDF0(void *arg0);


void fn_801EDEC8(void *arg0);


void fn_801EDEE4(void *arg0);


void fn_801EDF7C(void *arg0);
#pragma global_optimizer off
void fn_801EDFCC(void);
#pragma global_optimizer on
void fn_801EE018(void *arg0);


void fn_801EE054(void *arg0);


void fn_801EE098(void);


void fn_801EE0C8(u8 *selfArg);
#pragma use_lmw_stmw on
void fn_801EE76C(void *arg0);

void fn_801EEBC0(void *arg0);


void fn_801EED74(u8 *);


void fn_801EED94(void *);


void fn_801EEDB4(void *arg0);


/* Build asset paths for entry arg1 and load model/tex/anim into a new GActor hierarchy. */
void fn_801EEF74(void *arg0, s32 arg1);
#pragma opt_common_subs off
void fn_801EF39C(String *arg0, u8 *arg1, s32 arg2);
#pragma opt_propagation off
void fn_801EF6BC(void *arg0);

void fn_801EFB2C(void *arg0, char *name);
#pragma global_optimizer off
#pragma use_lmw_stmw on
void fn_801EFDC8(void *arg0);
#pragma global_optimizer reset
void fn_801F0718(void *arg0);


void fn_801F09E8(CameraAnimProc *);
#pragma cplusplus on
extern "C" void fn_801F0A08(void *arg0);


extern "C" void fn_801F0A74(void *arg0);


extern "C" void fn_801F0BC4(CameraAnimProc *p);
#pragma cplusplus reset
#pragma use_lmw_stmw off
void fn_801F0E4C(void *arg0);
#pragma use_lmw_stmw on
void fn_801F109C(void *arg0);


void fn_801F10D4(void);


s32 fn_801F1100(void);


s32 fn_801F1108(void);
#pragma cplusplus on
extern "C" void fn_801F1110(void *arg0, void *arg1);

extern "C" void fn_801F11A4(void *arg0, void *arg1);
#pragma cplusplus reset
#pragma peephole reset

s32 fn_801F1644(void *arg0, s32 unused, s8 arg2);


void fn_801F16A0(void *arg0);


s32 fn_801F16D4(s32 arg0, s32 arg1, void *arg2);


void fn_801F16EC(void *arg0, void *arg1, void *arg2);
#pragma cplusplus on
#pragma cplusplus reset


void fn_801F1848(void *arg0, void *arg1);


void fn_801F1888(void *arg0);
#include "common.h"
extern u16 lbl_8029A5FC;
extern u16 lbl_802EF4C8;
#include "common.h"

extern f32 lbl_8036B780; 
extern void* lbl_8028FDB0;
extern void* lbl_80292230;
extern void* lbl_80293C84;
extern void* lbl_80293C58;
extern void* lbl_8027EE08;
/* Functions from 0x801EAA2C to 0x801F18D4, found by decomp-toolkit. */
#include "common.h"

extern s32 lbl_80367110;
