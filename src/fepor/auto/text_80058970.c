// Segment 0x80058970-0x80058c6c of fepor unit text_80055C74 (tools/carve.py).
/* Functions from 0x80055C74 to 0x8005A29C, found by decomp-toolkit. */
#include "common.h"

s32 fn_80055C74(void *arg0);


u8 fn_80055C7C(void *arg0);


s32 fn_80055C84(s32 *arg0);


void *fn_8000CAA0(void *, s32, void *);             /* extern */
s32 strcpy(void *, s32);                       /* extern */
extern u16 lbl_80285BD0[16];
void fn_80055C8C(s32 arg0, s32 arg1, s32 arg2);


void fn_80055CE4(void *arg0);


void fn_80055D68(void *arg0);


s32 fn_80055D94(void);


void fn_80055D9C(void *arg0);


void fn_80055DB0(void *arg0, u8 *arg1);
#pragma optimization_level reset
void *fn_80055DC0(void *arg0, u32 *color, u32 priority, f32 intensity);

void *fn_80055FB4(void *arg0, u32 *color, u32 priority, f32 intensity);


void fn_800561A8(void *);


void fn_800561C8(void *arg0);


void fn_800561EC(void *arg0);
#pragma opt_common_subs off


void fn_80056580(void);


void fn_800565B8(void *arg0);


void fn_80056698(void *arg0);


void fn_800566D4(void *arg0);


void *fn_80056A04(void *arg0, s16 arg1);


void *fn_80056A60(void *arg0);


void fn_80056AE0(void *arg0, u32 arg1);


void fn_80056B0C(void *arg0);


void fn_80057020(void *arg0);


/* Free up/down scroll arrows; if create, alloc new ones (kinds 8 and 4). */
void fn_800576D4(void *scrollBar, u8 create);


void fn_80057860(void *arg0, s32 arg1);


void fn_80057880(void *arg0, s32 arg1);


void fn_80057898(void *arg0, s32 arg1);


void fn_800578A0(void *arg0, f32 farg0);


void fn_800578A8(void *arg0, s32 arg1, s32 arg2, s32 arg3);


void *fn_800578F0(void *arg0, s16 arg1);


void *fn_80057998(void *arg0);


void *fn_80057A10(void *arg0, s16 arg1);


void *fn_80057A64(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
void fn_80057AE0(void *arg0);
#pragma use_lmw_stmw reset
void fn_80057E54(void *arg0, s8 arg1);


void fn_80057E5C(void *arg0, s8 arg1);


void fn_80057E64(void *arg0, s8 arg1);


void fn_80057E6C(void *arg0);


void fn_80057E90(void *arg0, f32 farg0);


void fn_80057E98(void *arg0, s32 arg1, s32 arg2);


extern u8 lbl_80285B6C[16];
void fn_80057EDC(void);


/* Create a process that links two named nodes on a GActor; assert if either is missing. */
s32 fn_80057F04(s32 actor, s32 nodeNameA, s32 nodeNameB, s32 parent);


void fn_80057FD4(void *arg0, u32 arg1);


void fn_80058008(void *arg0);


void fn_8005806C(void *arg0);
#pragma use_lmw_stmw on
void fn_800581A4(void *arg0);
#pragma use_lmw_stmw reset

void fn_800588EC(s32 arg0);


void fn_80058910(void *arg0, u8 arg1);
#pragma scheduling on
typedef struct Rgba_80058970 {
    u8 r, g, b, a;
} Rgba_80058970;

typedef struct Obj_80058970 {
    u8 pad0[0x38];
    Rgba_80058970 color;
    Rgba_80058970 base;
    u8 pad40[0x54 - 0x40];
    u16 flags;
} Obj_80058970;

static inline void SetColor_80058970(Obj_80058970 *obj, const Rgba_80058970 *c) {
    obj->color.r = c->r;
    obj->color.g = c->g;
    obj->color.b = c->b;
    obj->color.a = c->a;
    obj->base.r = obj->color.r;
    obj->base.g = obj->color.g;
    obj->base.b = obj->color.b;
    obj->base.a = obj->color.a;
}

#if TARGET_PC
/* MWCC passes the struct as the address of a copy (the callers pass a pointer); clang would
   take a 4-byte struct in a register (abiscan DEF) */
void fn_80058970(Obj_80058970 *obj, const Rgba_80058970 *cp)
#else
void fn_80058970(Obj_80058970 *obj, Rgba_80058970 c)
#endif
{
#if TARGET_PC
    Rgba_80058970 c = *cp;
#endif
    SetColor_80058970(obj, &c);
    if (c.r < 0x80 && c.g < 0x80 && c.b < 0x80) {
        obj->flags &= ~1;
        obj->flags |= 2;
    } else {
        obj->flags &= ~2;
        obj->flags |= 1;
    }
}
#pragma use_lmw_stmw on
void fn_80058A0C(void *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    char *strcpy(char *, const char *);
    void *MemAlloc(s32, void *, s32);
    void *fn_8000CAF0(void *, s32);
    s32 fn_8006135C(s32, s32);
    void fn_80060F70(s32, s32, void *);
    void fn_800581A4(void *);
    void fn_80058D84(void *);
    void fn_80067708(s32, s32, void *, void *);

    extern u8 lbl_8026AD80[];
    extern u8 lbl_80285B54[];
    extern u32 lbl_803690D0;

    u8 *self;
    u8 *proc;
    s32 nodes[2];
    s32 i;
    u8 *entry;
    s32 *node;
    u8 *obj;
    u32 color;
    u8 *cp;
    u8 t;
    u8 b1;
    u8 b2;

    self = (u8 *)arg0;

    *(s32 *)(self + 0x34) = arg1;

    strcpy((char *)(self + 0x56), (char *)arg2);
    strcpy((char *)(self + 0x5E), (char *)arg3);

    *(u16 *)(self + 0x4E) = 10;
    self[0x51] = 8;

    *(u16 *)(self + 0x4A) = 0;
    *(u16 *)(self + 0x4C) = 0;
    *(u16 *)(self + 0x48) = 0;
    self[0x53] = 0;
    *(u16 *)(self + 0x54) = 1;

    *(void **)(self + 0x40) = MemAlloc(
        *(u16 *)(self + 0x4E) * 0x28,
        lbl_8026AD80 + 0xA9,
        0
    );

    *(void **)(self + 0x44) = MemAlloc(
        *(u16 *)(self + 0x4E) * self[0x51] * 0x28,
        lbl_8026AD80 + 0xA9,
        0
    );

    color = lbl_803690D0;
    cp = (u8 *)&color;
    self[0x38] = cp[0];
    t = *(volatile u8 *)cp;
    b1 = cp[1];
    b2 = cp[2];
    self[0x39] = b1;
    self[0x3A] = b2;
    self[0x3B] = cp[3];

    self[0x3C] = self[0x38];
    self[0x3D] = self[0x39];
    self[0x3E] = self[0x3A];
    self[0x3F] = self[0x3B];

    if (t < 0x80 && b1 < 0x80 && b2 < 0x80) {
        *(u16 *)(self + 0x54) = *(u16 *)(self + 0x54) & ~1;
        *(u16 *)(self + 0x54) = *(u16 *)(self + 0x54) | 2;
    } else {
        *(u16 *)(self + 0x54) = *(u16 *)(self + 0x54) & ~2;
        *(u16 *)(self + 0x54) = *(u16 *)(self + 0x54) | 1;
    }

    proc = (u8 *)fn_8000CAF0(lbl_80285B54, 4);
    *(void **)(self + 0x30) = proc;
    proc = *(u8 **)(self + 0x30);
    *(void **)(proc + 0x30) = self;

    obj = *(u8 **)(proc + 0x30);
    if (obj[0x53] == 0) {
        nodes[0] = fn_8006135C(*(s32 *)(obj + 0x34), (s32)(obj + 0x56));
        nodes[1] = fn_8006135C(*(s32 *)(obj + 0x34), (s32)(obj + 0x5E));
#if TARGET_PC /* mods: battle models have no weapon markers (port/dol-extra/battlemodels.cpp) */
        s32 fe9_bm_trail(void *, f32 *);
        f32 bm[6];
        s32 useBm = (nodes[0] < 0 || nodes[1] < 0) && fe9_bm_trail(*(void **)(obj + 0x34), bm);
        if (useBm) nodes[0] = nodes[1] = 0;
#endif
        if (nodes[0] >= 0 && nodes[1] >= 0) {
            u16 capacity;
            u16 count;
            u16 start;
            start = *(u16 *)(obj + 0x48);
            count = *(u16 *)(obj + 0x4C);
            capacity = *(u16 *)(obj + 0x4E);
            entry = *(u8 **)(obj + 0x40) + ((start + count) % capacity) * 0x28;
            if ((unsigned)count == capacity) {
                *(u16 *)(obj + 0x48) = (start + 1) % capacity;
            } else {
                *(u16 *)(obj + 0x4C) = count + 1;
            }
            node = nodes;
            i = 0;
            do {
#if TARGET_PC
                if (useBm) { ((f32 *)entry)[0] = bm[i * 3]; ((f32 *)entry)[1] = bm[i * 3 + 1]; ((f32 *)entry)[2] = bm[i * 3 + 2]; } else
#endif
                fn_80060F70(*(s32 *)(obj + 0x34), *node, entry);
                i++;
                entry += 0xC;
                node++;
            } while (i < 2);
            *(u16 *)(obj + 0x4A) = *(u16 *)(obj + 0x4C) * obj[0x51];
        }
    }

    fn_800581A4(*(void **)(proc + 0x30));
    fn_80067708(2, 3, fn_80058D84, *(void **)(proc + 0x30));
}
void fn_80058C6C(void *arg0);
#pragma use_lmw_stmw reset
void fn_80058D84(void *arg0);
#pragma optimization_level reset
void fn_8005902C(s32 arg0, s16 arg1);


void fn_8005906C(void *arg0);


void fn_800590CC(void *arg0);


void *fn_800590D8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);


void fn_80059138(s32 arg0, s32 arg1, s32 arg2, u32 arg3);


void fn_800591A0(void *arg0);


void fn_800591CC(void *arg0);


void *fn_80059208(s32 arg0, s32 arg1);


void fn_80059240(void *arg0);
#pragma use_lmw_stmw on
void fn_8005926C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
#pragma use_lmw_stmw reset
f32 fn_80059440(f32 farg0, f32 farg1, f32 farg2, f32 farg3);
#pragma optimize_for_size reset
f32 fn_80059500(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);
#pragma use_lmw_stmw on
void fn_8005956C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 farg0);

void fn_800599D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);


void fn_80059A4C(s32 x, s32 y, s32 w, s32 h);


void fn_80059C2C(s32 x, s32 y, s32 w, s32 h, u8 *alpha);


f32 fn_80059EB8(s32 arg0, s32 arg1, f32 farg0, f32 farg1);


f32 fn_80059F64(f32 farg0, f32 farg1, f32 farg2, f32 farg3);


f32 fn_80059F78(s32 n, f32 a, f32 b, f32 c, f32 d);


f32 fn_8005A028(s32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3);


void fn_8005A0E0(void *arg0, void *arg1, f32 *arg2);


void fn_8005A1E8(void *arg0, f32 *arg1, f32 *arg2);
#include "global.h"
#include "structs.h"

extern u16 lbl_80285BB0[16];
