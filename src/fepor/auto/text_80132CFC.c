// Segment 0x80132cfc-0x80133e50 of fepor unit text_80132800 (tools/carve.py).
/* Functions from 0x80132800 to 0x80149F38, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC
#include "fe9/calm.h"   /* decoration at normal tempo in turbo */
#else
#define CALM_TICKS OSGetTick
#endif
#pragma cplusplus on
struct MenuCenteredLabel {
virtual void v0()=0;
virtual void *getText()=0;
virtual void v2()=0;
virtual void v3()=0;
virtual void v4()=0;
virtual void v5()=0;
virtual void v6()=0;
virtual void v7()=0;
virtual void v8()=0;
virtual void v9()=0;
virtual void v10()=0;
virtual void v11()=0;
virtual void v12()=0;
virtual void v13()=0;
virtual void v14()=0;
virtual void v15()=0;
virtual void v16()=0;
virtual void v17()=0;
virtual void v18()=0;
virtual void v19()=0;
virtual void v20()=0;
virtual u8 test(s32)=0;
};
struct MenuCenteredPanel { u32 pad;
virtual void v0()=0;
virtual void v1()=0;
virtual void v2()=0;
virtual void v3()=0;
virtual void v4()=0;
virtual void v5()=0;
virtual void v6()=0;
virtual void v7()=0;
virtual void v8()=0;
virtual void v9()=0;
virtual void v10()=0;
virtual void v11()=0;
virtual void v12()=0;
virtual void v13()=0;
virtual void v14()=0;
virtual void v15()=0;
virtual void v16()=0;
virtual void v17()=0;
virtual void v18()=0;
virtual void v19()=0;
virtual void v20()=0;
virtual void v21()=0;
virtual void v22()=0;
virtual void v23()=0;
virtual void v24()=0;
virtual void v25()=0;
virtual void v26()=0;
virtual void v27()=0;
virtual void v28()=0;
virtual void v29()=0;
virtual void v30()=0;
virtual void v31()=0;
virtual void v32()=0;
virtual void v33()=0;
virtual void v34()=0;
virtual void v35()=0;
virtual void v36()=0;
virtual void v37()=0;
virtual s32 height()=0;
};
#pragma cplusplus reset
#pragma cplusplus on
struct MenuDDEntry { u8 pad[0x40]; u8 id; };
struct MenuDD { u8 pad[4];
virtual s32 v0()=0;
virtual s32 v1()=0;
virtual s32 v2()=0;
virtual s32 v3()=0;
virtual s32 v4()=0;
virtual s32 v5()=0;
virtual s32 v6()=0;
virtual s32 v7()=0;
virtual s32 v8()=0;
virtual s32 v9()=0;
virtual s32 v10()=0;
virtual s32 v11()=0;
virtual s32 v12()=0;
virtual s32 v13()=0;
virtual s32 v14()=0;
virtual s32 v15()=0;
virtual s32 v16()=0;
virtual s32 v17()=0;
virtual s32 v18()=0;
virtual s32 v19()=0;
virtual s32 v20()=0;
virtual s32 v21()=0;
virtual s32 v22()=0;
virtual s32 v23()=0;
virtual s32 v24()=0;
virtual s32 v25()=0;
virtual s32 v26()=0;
virtual s32 v27()=0;
virtual s32 v28()=0;
virtual s32 v29()=0;
virtual s32 v30()=0;
virtual s32 v31()=0;
virtual s32 v32()=0;
virtual s32 v33()=0;
virtual s32 v34()=0;
virtual s32 v35()=0;
};
struct Menu349 {
virtual void v0()=0; virtual void v1()=0; virtual void v2()=0; virtual void prepare()=0;
virtual void v4()=0; virtual void v5()=0; virtual void v6()=0; virtual void v7()=0; virtual void v8()=0; virtual void v9()=0; virtual void v10()=0;
virtual void draw(s16,s16,s16,s16,u8)=0;
};
struct Menu42 {
virtual void v0()=0; virtual void v1()=0; virtual void v2()=0;
virtual void draw(s32)=0;
virtual void v4()=0; virtual void v5()=0; virtual void v6()=0; virtual void v7()=0;
virtual void v8()=0; virtual void v9()=0; virtual s32 page()=0;
virtual void v11()=0; virtual void v12()=0; virtual void v13()=0;
virtual s32 item(void *)=0; virtual void row(s16,s16,s32,void *,s32)=0;
virtual void v16()=0; virtual void prepare()=0;
};
struct Menu42Callback { void (Menu42::*method)(s32); s32 arg; };
static inline void Menu42Visit(void *first, void *last, Menu42Callback cb) {
while(first!=last) {
Menu42 *obj=*(Menu42 **)((u8*)first+8);
(obj->*cb.method)(cb.arg);
first=*(void **)((u8*)first+4);
}
}
#pragma cplusplus reset
#include "common.h"
#include "dolphin/os.h"

extern u16 lbl_80331FB8[36]; // 72 bytes 
extern f32 lbl_8036A6D0;
extern f32 lbl_8036A6C4;
extern f64 lbl_8036A720;

extern u16 lbl_80331FB8[36]; // 72 bytes = 36 * 2-byte entries
extern f32 lbl_8036A5A8;
extern f32 lbl_8036A5AC;
extern f32 lbl_8036A5B8;

extern u8 lbl_803301A8[1344];

static inline s32 mul_ss(s32 a, s32 b) {
    return a * b;
}

static inline f32 mul_ss_f(s32 a, s32 b) {
    return (f32)(a * b);
}

typedef struct Vec2s {
    s16 x;
    s16 y;
} Vec2s;

typedef struct {
    u8 unk0;
} Unk1;


typedef struct ListNode {
    struct ListNode *prev;
    struct ListNode *next;
    void *val;
} ListNode;

typedef struct ListIter {
    ListNode *node;
} ListIter;

typedef struct List {
    s32 size;
} List;

typedef struct Anim Anim;
typedef void (*AnimFn)(Anim *);

struct Anim {
    u8 pad0[8];
    AnimFn *funcs;      /* +0x08 */
    u8 flags;           /* +0x0C */
    u8 unk_d;           /* +0x0D */
    u8 unk_e;           /* +0x0E */
    u8 pad_f;           /* +0x0F */
    u8 unk_10;          /* +0x10 */
    u8 delay;           /* +0x11 */
    s16 unk_12;         /* +0x12 */
    u8 pad14[2];
    u8 cur;             /* +0x16 */
    u8 prev;            /* +0x17 */
    AnimFn *draw;       /* +0x18 */
    u8 pad1C[0xC];
    u8 start;           /* +0x28 */
    u8 end;             /* +0x29 */
    u8 pad2A[2];
    u16 frame;          /* +0x2C */
    u16 frames;         /* +0x2E */
};

void *fn_80132800(void);


void *fn_80132810(void);


s32 fn_80132820(s32 arg0, s32 arg1);


void *fn_8013284C(void);


void *fn_8013285C(void);


s32 fn_8013286C(void);


s32 fn_80132874(void);


void *fn_8013287C(void);


void *fn_8013288C(void);


s32 fn_8013289C(void);


s32 fn_801328A4(void);


void *fn_801328EC(void);


void *fn_801328FC(void);


s32 fn_8013290C(void);


s32 fn_80132914(void);


void *fn_8013294C(void);


void *fn_8013295C(void);


s32 fn_8013296C(void);


s32 fn_80132974(void);


void *fn_801329A8(void);


void *fn_801329B8(void);


s32 fn_801329C8(void);


s32 fn_801329D0(void);


void *fn_80132A0C(void);


void *fn_80132A1C(void);


s32 fn_80132A2C(void);


s32 fn_80132A34(void);


void *fn_80132A3C(void);


void *fn_80132A4C(void);


s32 fn_80132A5C(void);


s32 fn_80132A64(void);


void *fn_80132B00(s32 arg0, s32 arg1);


void fn_80132B58(void *arg0);


void fn_80132BA0(void *arg0);


void fn_80132BD8(s32 arg0);


void fn_80132C14(s32 arg0);
#pragma global_optimizer off
void fn_80132C5C(void *arg0);
#pragma global_optimizer on
void fn_80132CDC(void *);
#pragma cplusplus on
extern "C" void fn_80132CFC(void *arg0) {
    void fn_801475FC(void*, int);
    extern u8 lbl_802764BC[];
    extern s32 lbl_80367110;
    extern void *lbl_80367240;
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void v3() = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
    };
    s32 state;
    u8 blocked;
    s32 flags;
    s16 dir;
    s32 pad;
    u8 *p;
    s32 canDec;
    u8 lt;
    u8 v;
    u8 lim;
    u8 other;

    state = *(s32 *)((u8 *)arg0 + 0x4C);
    if (state == 0) {
        ((Obj *)arg0)->v6();
        return;
    }
    if (state != 1) {
        return;
    }
    flags = lbl_80367110;
    blocked = 0;
    if ((flags & 0x10) != 0 && (flags & 0x20) == 0) {
        blocked = 1;
    }
    if (blocked != 0) {
        return;
    }
    dir = *(s16 *)((u8 *)arg0 + 0x3E);
    p = (u8 *)0;
    pad = *(s32 *)((u8 *)lbl_80367240 + 0xC);
    switch (dir) {
    case 0:
        p = (u8 *)arg0 + 0x51;
        lim = p[8];
        v = p[0];
        canDec = 0;
        other = p[4];
        if ((s8)lim < (s8)v && (*(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x60) + 0x19) + (s8)v) > 1) {
            canDec = 1;
        }
        lt = (s8)v < (s8)other;
        break;
    case 1:
        p = (u8 *)arg0 + 0x52;
        lim = p[8];
        v = p[0];
        canDec = 0;
        other = p[4];
        if ((s8)lim < (s8)v && (*(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x60) + 0x1A) + (s8)(v * 5)) > 1) {
            canDec = 1;
        }
        lt = (s8)v < (s8)other;
        break;
    case 2:
        p = (u8 *)arg0 + 0x53;
        lim = p[8];
        v = p[0];
        canDec = 0;
        other = p[4];
        if ((s8)lim < (s8)v && (*(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x60) + 0x1C) + (s8)(v * 3)) > 0) {
            canDec = 1;
        }
        lt = (s8)v < (s8)other;
        break;
    case 3:
        p = (u8 *)arg0 + 0x54;
        lim = p[4];
        v = p[0];
        canDec = 0;
        other = p[8];
        if ((s8)v < (s8)lim && (*(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x60) + 0x1B) - (s8)v) > 1) {
            canDec = 1;
        }
        lt = (s8)other < (s8)v;
        break;
    }
    if (lt) {
        if (pad & 0x08000008) {
            if (dir != 3) {
                *p = *p + 1;
            } else {
                *p = *p - 1;
            }
            fn_801475FC(lbl_802764BC + 0x1C3, 0x64);
            return;
        }
    }
    if ((u8)canDec) {
        if (pad & 0x04000004) {
            if (dir != 3) {
                *p = *p - 1;
            } else {
                *p = *p + 1;
            }
            fn_801475FC(lbl_802764BC + 0x1C3, 0x64);
        }
    }
}

#pragma global_optimizer off
extern "C" void fn_80132FD0(void *arg0) {
    void fn_801475FC(void*, int);
    extern u8 lbl_802764BC[];
    extern s32 lbl_80367110;
    extern void *lbl_80367240;
    s16 temp_r0;
    s32 temp_r31;
    s32 temp_r3_2;
    s32 temp_r4;
    s16 temp_r5;
    s16 temp_r6;
    s16 temp_r8;
    s16 temp_r8_2;
    s32 var_r12;
    s32 temp_r0_2;
    s32 temp_r10;
    s32 temp_r10_2;
    s32 temp_r3;
    u8 var_r3;
    void *var_r9;
    s16 var_r7;

    temp_r31 = M2C_FIELD(arg0, s16 *, 0x44);
    temp_r5 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 (**)(void *), 0x30)(arg0);
    temp_r8 = M2C_FIELD(arg0, s16 *, 0x3E);
    var_r3 = 0;
    var_r7 = (s16) (temp_r8 / (s16) temp_r31);
    temp_r6 = (s16) temp_r31 + temp_r5;
    temp_r6 = (s16)((temp_r6 - 1) / (s16) temp_r31);
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x3E) % (s16) temp_r31;
    if ((lbl_80367110 & 0x10) && !(lbl_80367110 & 0x20)) {
        var_r3 = 1;
    }
    if (var_r3 == 0) {
        var_r9 = lbl_80367240;
        temp_r8_2 = M2C_FIELD(arg0, s16 *, 0x3E);
        temp_r10 = M2C_FIELD(var_r9, s32 *, 4);
        temp_r0_2 = M2C_FIELD(var_r9, s32 *, 0xC);
        temp_r3 = temp_r10 & (M2C_FIELD(var_r9, s32 *, 8) ^ temp_r10);
        if (temp_r8 == 4) {
            if (temp_r3 & 0x08000008) {
                M2C_FIELD(arg0, s16 *, 0x3E) = (s16) (temp_r8_2 - 1);
            } else if (temp_r3 & 0x01000001) {
                M2C_FIELD(arg0, s16 *, 0x3E) = 2;
            }
        } else {
            if ((s16) temp_r31 > 1) {
                var_r12 = temp_r5 - (var_r7 * (s16) temp_r31);
                if (var_r12 > (s16) temp_r31) {
                    var_r12 = (s16) temp_r31;
                }
                if (temp_r0_2 & 0x01000001) {
                    if (temp_r0 > 0) {
                        M2C_FIELD(arg0, s16 *, 0x3E) = (s16) (M2C_FIELD(arg0, s16 *, 0x3E) - 1);
                    } else if (temp_r0_2 == temp_r3) {
                        M2C_FIELD(arg0, s16 *, 0x3E) = (s16) ((var_r12 + M2C_FIELD(arg0, s16 *, 0x3E)) - 1);
                    }
                } else if (temp_r0_2 & 0x02000002) {
                    temp_r10_2 = var_r12 - 1;
                    if (temp_r0 < temp_r10_2) {
                        M2C_FIELD(arg0, s16 *, 0x3E) = (s16) (M2C_FIELD(arg0, s16 *, 0x3E) + 1);
                    } else if (temp_r0_2 == temp_r3) {
                        M2C_FIELD(arg0, s16 *, 0x3E) = (s16) (M2C_FIELD(arg0, s16 *, 0x3E) - temp_r10_2);
                    }
                }
            }
            if (temp_r0_2 & 0x08000008) {
                
                if (var_r7 == 0) {
                    if (temp_r0_2 == temp_r3) {
                        temp_r4 = temp_r5 - 1;
                        M2C_FIELD(arg0, s16 *, 0x3E) = (s16) (M2C_FIELD(arg0, s16 *, 0x3E) + ((temp_r6 - 1) * (s16) temp_r31));
                        if ((s16) M2C_FIELD(arg0, s16 *, 0x3E) > temp_r4) {
                            M2C_FIELD(arg0, s16 *, 0x3E) = temp_r4;
                        }
                    }
                } else {
                    M2C_FIELD(arg0, s16 *, 0x3E) = (s16) (M2C_FIELD(arg0, s16 *, 0x3E) - (s16) temp_r31);
                }
            } else if (temp_r0_2 & 0x04000004) {
                if (var_r7 == (s32) (temp_r6 - 1)) {
                    M2C_FIELD(arg0, s16 *, 0x3E) = 4;
                } else {
                    temp_r3_2 = temp_r5 - 1;
                    M2C_FIELD(arg0, s16 *, 0x3E) = (s16) (M2C_FIELD(arg0, s16 *, 0x3E) + (s16) temp_r31);
                    if ((s16) M2C_FIELD(arg0, s16 *, 0x3E) > temp_r3_2) {
                        M2C_FIELD(arg0, s16 *, 0x3E) = temp_r3_2;
                    }
                }
            }
        }
        if (temp_r8_2 != (s16) M2C_FIELD(arg0, s16 *, 0x3E)) {
            fn_801475FC(lbl_802764BC + 0x1DF, 0x64);
        }
    }
}

#pragma global_optimizer reset
#pragma cplusplus on
#pragma use_lmw_stmw on
#if TARGET_PC
extern "C" void *fn_80009E44(f32 *arg0);
extern "C" void fe9_mouse_targets(const void *owner, int first, int n, const float *rects, int cur, int active, const float *m);
#endif
extern "C" void fn_80133230(void *self, void *other) {
    void fn_80009C0C(f32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    s32 fn_800102BC(s32, f32);
    void fn_8008BF68(s16, s32, u8);
    void fn_801552D4(s16, s32, s32, s32);
    f64 cos(f64);
    u32 OSGetTick(void);
    extern f32 lbl_8036A5A8;
    extern f32 lbl_8036A5AC;
    extern f64 lbl_8036A5C0;
    extern f32 lbl_8036A5B0;
    extern f32 lbl_8036A5B4;
    extern f32 lbl_8036A5B8;
    extern f32 lbl_8036A5BC;
    extern f64 lbl_8036A5C8;
    struct Obj {
        virtual void v0() = 0;
        virtual void v1() = 0;
        virtual void v2() = 0;
        virtual void draw(s32) = 0;
        virtual void v4() = 0;
        virtual void v5() = 0;
        virtual void v6() = 0;
        virtual void v7() = 0;
        virtual void v8() = 0;
        virtual void v9() = 0;
        virtual void v10() = 0;
        virtual void v11(s16, s16, s32, s16, u8) = 0;
    };
    u8 r29;
    u8 r26;
    u8 r25;
    s16 r28;
    s16 r27;
    s16 t46;
    s16 divv;
    f32 f31;

    ((Obj *)self)->draw((s32)other);
    {
        s16 t3e = *(s16 *)((u8 *)self + 0x3E);
        s16 t44 = *(s16 *)((u8 *)self + 0x44);
        s16 w = (s16)(*(s16 *)((u8 *)self + 0x16) - *(s16 *)((u8 *)self + 0x12));
        s16 q = (s16)(t3e / t44);
        s16 t48 = *(s16 *)((u8 *)self + 0x48);
        s16 t4a;
        t46 = *(s16 *)((u8 *)self + 0x46);
        t4a = *(s16 *)((u8 *)self + 0x4A);
        divv = (s16)(w / t44);
        r28 = (s16)(divv * (s16)(t3e - q * t44) + t48);
        r27 = (s16)(t46 * q + t4a);
        if (t3e == 4) {
            r28 = (s16)(w - 0x50);
            r27 = (s16)((s16)(*(s16 *)((u8 *)self + 0x18) - *(s16 *)((u8 *)self + 0x14)) - 0x10);
        }
    }
    {
        s16 t40 = *(s16 *)((u8 *)self + 0x40);
        if ((s16)t40 < 0 || *(s16 *)((u8 *)self + 0x42) < 0) {
            *(s16 *)((u8 *)self + 0x40) = r28;
            *(s16 *)((u8 *)self + 0x42) = r27;
        } else {
            *(s16 *)((u8 *)self + 0x40) = (s16)((s32)(t40 + r28 + 1) >> 1);
            *(s16 *)((u8 *)self + 0x42) = (s16)((s32)(*(s16 *)((u8 *)self + 0x42) + r27 + 1) >> 1);
        }
    }
    if (*(u8 *)((u8 *)self + 0x3C) != 0) {
        u8 flag;
        void *ptr;
        s32 mode;
        r29 = 0;
        flag = r29;
        if (*(u8 *)((u8 *)other + 0x2D) == 0) {
            if (*(u8 *)((u8 *)other + 0x2E) == 0) {
                flag = 1;
            }
        }
        if (flag) {
            if (*(u32 *)((u8 *)other + 0x34) != 0) {
                ptr = (*(void ***)((u8 *)other + 0x38))[2];
            } else {
                ptr = 0;
            }
            if (ptr == self) {
                r29 = 1;
            }
        }
        fn_8000A258();
        fn_80009C0C(lbl_8036A5A8);
        fn_8000A248();
        mode = *(s32 *)((u8 *)self + 0x4C);
#if TARGET_PC
        if (mode == 0) {   /* mouse.cpp: the stat cells (grid as above) and OK */
            f32 r[5 * 4];
            s32 i, cols = *(s16 *)((u8 *)self + 0x44), n = M2C_FIELD(M2C_FIELD(self, void **, 0), s32 (**)(void *), 0x30)(self);
            s32 w = (s16)(*(s16 *)((u8 *)self + 0x16) - *(s16 *)((u8 *)self + 0x12));
            s32 h = (s16)(*(s16 *)((u8 *)self + 0x18) - *(s16 *)((u8 *)self + 0x14)), cw, rh = *(s16 *)((u8 *)self + 0x46);
            if (cols < 1) cols = 1;
            if (n > 4) n = 4;
            cw = w / cols;
            for (i = 0; i < n; i++) {
                r[i * 4 + 0] = cw * (i % cols) + *(s16 *)((u8 *)self + 0x48) - 8;
                r[i * 4 + 1] = rh * (i / cols) + *(s16 *)((u8 *)self + 0x4A);
                r[i * 4 + 2] = r[i * 4 + 0] + cw;
                r[i * 4 + 3] = r[i * 4 + 1] + rh;
            }
            r[n * 4 + 0] = w - 0x58, r[n * 4 + 1] = h - 0x14, r[n * 4 + 2] = w - 8, r[n * 4 + 3] = h + 8;
            /* OK is entry 4 */
            if (n == 4) fe9_mouse_targets(self, 0, 5, r, *(s16 *)((u8 *)self + 0x3E), r29, (const float *)fn_80009E44(0));
        }
#endif
        if (mode == 0) {
            s16 t = *(s16 *)((u8 *)self + 0x46);
            fn_8008BF68(*(s16 *)((u8 *)self + 0x40),
                *(s16 *)((u8 *)self + 0x42) + (s16)((t - fn_800102BC(-1, lbl_8036A5AC)) >> 1),
                r29);
        } else if (mode == 1) {
            u32 tick = CALM_TICKS();
            u32 bus = *(u32 *)0x800000F8 >> 2;
            u32 tpm = ((u32)(((u64)0x10624DD3 * bus) >> 32)) >> 6;
            u32 ms = tick / tpm;
            ms = ms % 1000;
            {
                f32 f1 = (f32)ms / lbl_8036A5B0;
                if (r29) {
                    f31 = (f32)__fabs((f64)(lbl_8036A5B8 * (f32)(cos((f64)(lbl_8036A5B4 * f1)))));
                } else {
                    f31 = lbl_8036A5BC;
                }
            }
            {
                s16 t = *(s16 *)((u8 *)self + 0x46);
                s16 kind = *(s16 *)((u8 *)self + 0x3E);
                s16 half = (s16)((t - fn_800102BC(-1, lbl_8036A5AC)) >> 1);
                s16 x, y;
                u8 b, c, d;
                u8 *unit;
                switch (kind) {
                case 0:
                    b = ((u8 *)self)[0x51];
                    r25 = 0;
                    c = ((u8 *)self)[0x59];
                    d = ((u8 *)self)[0x55];
                    if ((s8)c < (s8)b) {
                        unit = *(u8 **)((u8 *)self + 0x60);
                        if ((s32)(unit[0x19] + (s8)b) > 1) {
                            r25 = 1;
                        }
                    }
                    r26 = (s8)b < (s8)d;
                    break;
                case 1:
                    b = ((u8 *)self)[0x52];
                    r25 = 0;
                    c = ((u8 *)self)[0x5A];
                    d = ((u8 *)self)[0x56];
                    if ((s8)c < (s8)b) {
                        unit = *(u8 **)((u8 *)self + 0x60);
                        if ((s32)(unit[0x1A] + (s8)(b * 5)) > 1) {
                            r25 = 1;
                        }
                    }
                    r26 = (s8)b < (s8)d;
                    break;
                case 2:
                    b = ((u8 *)self)[0x53];
                    r25 = 0;
                    c = ((u8 *)self)[0x5B];
                    d = ((u8 *)self)[0x57];
                    if ((s8)c < (s8)b) {
                        unit = *(u8 **)((u8 *)self + 0x60);
                        if ((unit[0x1C] + (s8)(b * 3)) > 0) {
                            r25 = 1;
                        }
                    }
                    r26 = (s8)b < (s8)d;
                    break;
                case 3:
                    b = ((u8 *)self)[0x54];
                    r25 = 0;
                    c = ((u8 *)self)[0x58];
                    d = ((u8 *)self)[0x5C];
                    if ((s8)b < (s8)c) {
                        unit = *(u8 **)((u8 *)self + 0x60);
                        if ((s32)(unit[0x1B] - (s8)b) > 1) {
                            r25 = 1;
                        }
                    }
                    r26 = (s8)d < (s8)b;
                    break;
                }
                y = (s16)(r27 + half);
                x = (s16)(r28 + ((divv - 0xF) - (*(s16 *)((u8 *)self + 0x48) << 1)));
                if (r26) {
                    fn_801552D4(x, (s32)((f32)(s16)(y - 0x17) - f31), 1, 0x10);
                }
                {
                    s16 t2 = (s16)(y + fn_800102BC(-1, lbl_8036A5AC));
                    if (r25) {
                        fn_801552D4(x, (s32)((f32)t2 + f31), 0, 0x10);
                    }
                }
            }
        }
        if (*(s16 *)((u8 *)self + 0x3E) != 4) {
            fn_8000A258();
            fn_80009C0C(lbl_8036A5B8);
            fn_8000A248();
            ((Obj *)self)->v11((s16)(r28 - *(s16 *)((u8 *)self + 0x48)), r27, divv, t46, r29);
        }
    }
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma global_optimizer off
extern "C" void fn_80133760(void *arg0, s32 arg1) {
    void fn_80006B18(s32, s32, s32, s32, s32);
    void fn_80007124(void *);
    void fn_80007668(void *);
    void fn_800076AC(u8, u8, u8, u8);
    void fn_80007858(f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009C0C(f32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void *fn_8000E0E4(void *);
    s32 fn_800102BC(s32, f32);
    s8 fn_8001BFB8(void *);
    s8 fn_8001BFFC(void *);
    s8 fn_8001C040(void *);
    s8 fn_8001C084(void *);
    u8 fn_8001D37C(void *);
    u8 fn_8001D3FC(void *);
    u8 fn_8001D47C(void *);
    u8 fn_8001D500(void *);
    u32 *fn_8018D900(s32);
    extern u8 lbl_802764BC[];
    extern f32 lbl_8036A5AC;
    extern f64 lbl_8036A5C8;
    extern f32 lbl_8036A5D0;
    struct Obj {
        virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
        virtual void draw(s32) = 0; virtual void v4() = 0; virtual void v5() = 0;
        virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
        virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
        virtual void v12() = 0;
    };
    u32 sp24, sp20, sp1C, sp18, sp14, sp10, spC, sp8;
    s32 t48;
    s32 t46;
    s32 divv;
    s16 x0;
    s32 y0;
    s32 bar;
    s32 t4a;
    Obj *self;
    s32 arg;
    s32 arg2;
    s32 arg3;
    s32 arg4;

    self = (Obj *)arg0;
    arg = arg1;
    self->v12();
    self->draw(arg);
    t46 = (s16)*(s16 *)((u8 *)self + 0x46);
    t48 = (s16)*(s16 *)((u8 *)self + 0x48);
    t4a = (s16)*(s16 *)((u8 *)self + 0x4A);
    divv = (s16)((s16)(*(s16 *)((u8 *)self + 0x16) - *(s16 *)((u8 *)self + 0x12)) / *(s16 *)((u8 *)self + 0x44));
    {
        s32 d = fn_800102BC(-1, lbl_8036A5AC);
        x0 = (s16)(t4a + (((s32)(s16)t46 - d) >> 1));
        t4a = (s16)(*(s16 *)((u8 *)self + 0x48) << 1);
    }
    fn_8000A258();
    fn_80009C0C(lbl_8036A5D0);
    fn_8000A174(0, (u16)(*(u32 *)((u8 *)self + 0x34) | 0x13));
    fn_8000A248();
    fn_80007898(6);
    fn_80007858((f32)(s16)t48, (f32)x0);
    fn_800076AC(0xFF, 0x80, 0, 0xFF);
    fn_80007124(fn_8000E0E4(lbl_802764BC + 0x1FB));
    fn_80007884();
    fn_80007898(6);
    bar = (u8)fn_8001D500((u8 *)self + 0x60) + (s8)((u8 *)self)[0x51];
    if (bar < 1) {
        bar = 1;
    }
    if ((s8)((u8 *)self)[0x51] != 0 || (s8)fn_8001C084((u8 *)self + 0x60) != 0) {
        sp24 = *fn_8018D900(6);
        fn_80007668(&sp24);
    } else {
        sp20 = *fn_8018D900(1);
        fn_80007668(&sp20);
    }
    y0 = ((s32)(s16)t48 + divv) - t4a;
    fn_80006B18(y0, x0, 0, 0, bar);
    fn_80007884();
    bar = (s32)(s16)t48 + divv;
    fn_80007898(6);
    fn_80007858((f32)(s16)bar, (f32)x0);
    fn_800076AC(0xFF, 0x80, 0, 0xFF);
    fn_80007124(fn_8000E0E4(lbl_802764BC + 0x202));
    fn_80007884();
    fn_80007898(6);
    arg2 = (u8)fn_8001D47C((u8 *)self + 0x60) + (s8)(((u8 *)self)[0x52] * 5);
    if (arg2 < 1) {
        arg2 = 1;
    }
    if ((s8)((u8 *)self)[0x52] != 0 || (s8)fn_8001C040((u8 *)self + 0x60) != 0) {
        sp1C = *fn_8018D900(6);
        fn_80007668(&sp1C);
    } else {
        sp18 = *fn_8018D900(1);
        fn_80007668(&sp18);
    }
    fn_80006B18((bar + divv) - t4a, x0, 0, 0, arg2);
    fn_80007884();
    bar = x0 + t46;
    fn_80007898(6);
    fn_80007858((f32)(s16)t48, (f32)(s16)bar);
    fn_800076AC(0xFF, 0x80, 0, 0xFF);
    fn_80007124(fn_8000E0E4(lbl_802764BC + 0x209));
    fn_80007884();
    fn_80007898(6);
    arg3 = (u8)fn_8001D3FC((u8 *)self + 0x60) + (s8)(((u8 *)self)[0x53] * 3);
    if (arg3 < 0) {
        arg3 = 0;
    }
    if ((s8)((u8 *)self)[0x53] != 0 || (s8)fn_8001BFFC((u8 *)self + 0x60) != 0) {
        sp14 = *fn_8018D900(6);
        fn_80007668(&sp14);
    } else {
        sp10 = *fn_8018D900(1);
        fn_80007668(&sp10);
    }
    x0 = (s16)bar;
    fn_80006B18(y0, x0, 0, 0, arg3);
    fn_80007884();
    y0 = (s32)(s16)t48 + divv;
    fn_80007898(6);
    fn_80007858((f32)(s16)y0, (f32)x0);
    fn_800076AC(0xFF, 0x80, 0, 0xFF);
    fn_80007124(fn_8000E0E4(lbl_802764BC + 0x211));
    fn_80007884();
    fn_80007898(6);
    arg4 = (u8)fn_8001D37C((u8 *)self + 0x60) - (s8)((u8 *)self)[0x54];
    if (arg4 < 1) {
        arg4 = 1;
    }
    if ((s8)((u8 *)self)[0x54] != 0 || (s8)fn_8001BFB8((u8 *)self + 0x60) != 0) {
        spC = *fn_8018D900(6);
        fn_80007668(&spC);
    } else {
        sp8 = *fn_8018D900(1);
        fn_80007668(&sp8);
    }
    fn_80006B18((y0 + divv) - t4a, x0, 0, 0, arg4);
    fn_80007884();
}

extern "C" void fn_80133C74(void *arg0)
{
    extern f32 lbl_8036A5AC;
    extern f32 lbl_8036A5D4;

    void fn_80159898(s32, s32, s32, s32, s32, s32);
    s32 fn_800102BC(s32, f32);
    void fn_80161AA8(s16, s16, s16, s16, s32, u8 *);
    void fn_8000A258(void);
    void fn_80009C0C(f32);
    void fn_8000A248(void);
    void fn_80152CAC(s16, s16, s32);

    register u8 *self;
    register s32 y, x, row, yOffset, xOffset, height, width, rowHeight, columnWidth;
    s32 textHeight, halfHeight, x2, y2, columns, rows;
    u8 color[4];

    self = (u8 *)arg0;

    ((void (*)(void *))(*(void ***)self)[4])(self);

    width = (s16)(
        *(s16 *)(self + 0xE) -
        *(s16 *)(self + 0xA)
    );

    height = (s16)(
        *(s16 *)(self + 0x10) -
        *(s16 *)(self + 0xC)
    );

    if (self[0x3D] != 0) {
        fn_80159898(0, 0, width, height, 0xB3, 0x10);
    }

    columnWidth = (s16)(
        (s16)(*(s16 *)(self + 0x16) -
         *(s16 *)(self + 0x12)) /
        *(s16 *)(self + 0x44)
    );

    rowHeight = *(s16 *)(self + 0x46);

    yOffset = 0;

    for (row = 0; (s16)row < (s16)(((s16)(*(s16 *)(self+0x18)-*(s16 *)(self+0x14))-(*(s16 *)(self+0x4A)<<1))/ *(s16 *)(self+0x46)); row++) {
        register s32 column;
        xOffset = 0;

        for (column = 0;
             (s16)column < *(s16 *)(self + 0x44);
             column++) {

            x = (s16)(
                *(s16 *)(self + 0x12) +
                *(s16 *)(self + 0x48) +
                xOffset
            );

            y = (s16)(
                *(s16 *)(self + 0x14) +
                *(s16 *)(self + 0x4A) +
                yOffset
            );

            textHeight = fn_800102BC(
                -1, lbl_8036A5AC
            );

            halfHeight = (rowHeight - textHeight) >> 1;

            textHeight = fn_800102BC(
                -1, lbl_8036A5AC
            );

            y2 = (s16)(y + (s16)(textHeight + halfHeight));

            x2 = (s16)(
                x + (s16)(
                    columnWidth -
                    (*(s16 *)(self + 0x48) << 1)
                )
            );

            color[0] = 0xFF;
            color[1] = 0xFF;
            color[2] = 0xFF;
            color[3] = 0x4C;

            fn_80161AA8(
                (s16)x,
                (s16)y2,
                (s16)x2,
                (s16)y2,
                0x10,
                color
            );

            xOffset += columnWidth;
        }

        yOffset += rowHeight;
    }

    if (self[0x50] != 0) {
        fn_8000A258();
        fn_80009C0C(lbl_8036A5D4);
        fn_8000A248();

        fn_80152CAC(
            (s16)(width - 0x5C),
            (s16)(height - 0x10),
            0x10
        );
    }
}

#pragma global_optimizer reset
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset

void fn_80133E50(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5);
#pragma use_lmw_stmw on
#pragma scheduling on
#pragma opt_lifetimes off
void fn_80133EA4(s32 *arg0, void *arg1);
#pragma opt_lifetimes reset
#pragma scheduling reset
#pragma use_lmw_stmw reset
s32 fn_80133FA4(void *arg0);


void fn_8001C4FC(void *);
void fn_80133FBC(void *arg0, void *arg1);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_8013406C(void *arg0, s32 arg1);
#pragma push
#pragma global_optimizer on
#pragma scheduling on
extern "C" void fn_80134280(const void *arg0_c);
#pragma pop
#pragma cplusplus reset
#pragma use_lmw_stmw reset

s16 fn_8013432C(void *panel);


void *fn_801343F8(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_801344AC(void *arg0, s32 arg1);
#pragma cplusplus reset
#pragma use_lmw_stmw reset

s32 fn_80134718(void *arg0);
#pragma cplusplus on
extern "C" void fn_80134730(void *arg0);
#pragma global_optimizer off
extern "C" void fn_8013475C(void *arg0);
#pragma global_optimizer reset
#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma optimization_level 2
#pragma global_optimizer off
extern "C" volatile unsigned char fn_80134988(void *arg0, void *arg1);
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma use_lmw_stmw reset
#pragma cplusplus reset
extern "C" void fn_80134B58(void *arg0);
#pragma cplusplus reset
void fn_80134BD0(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5);
#pragma use_lmw_stmw on
#pragma scheduling on
#pragma global_optimizer off
#pragma optimization_level 3
#pragma peephole off
void fn_80134C24(s32 *arg0, void *arg1);
#pragma peephole reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma scheduling reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_80134CE8(void *arg0);
#pragma cplusplus reset
void *fn_80134DA8(void *arg0, s16 arg1);


s32 fn_80134E40(void);
#pragma use_lmw_stmw on
void fn_80134E48(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
#pragma use_lmw_stmw reset
void *fn_80134F74(void *arg0, s16 arg1);


s32 fn_80134FF0(void);


void *fn_80134FF8(void *arg0, s16 arg1);


s32 fn_80135074(void);


s32 fn_8013507C(void);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_80135084(void *arg0, s32 arg1);


extern "C" void fn_801352F0(void *arg0);


extern "C" void fn_8013535C(void *self, s32 argX, s32 argY, void *argItem);
#pragma cplusplus reset
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_8013547C(void *arg0);


extern "C" void fn_801354E8(void *arg0, s16 arg1, s16 arg2, s32 unused, void *arg4, u8 arg5);
#pragma cplusplus reset


s32 fn_80135664(void *arg0, void *arg1);
#pragma cplusplus on
extern "C" void fn_801356D0(void *arg0, s32 arg1);
#pragma cplusplus reset

#pragma cplusplus reset
#pragma global_optimizer off
#pragma cplusplus on
extern "C" void fn_8013577C(void *arg0);
#pragma cplusplus reset
#pragma global_optimizer reset

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80135AC0(void *self, void *other);
#pragma global_optimizer off
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80135CE8(void *arg0, s32 arg1);
#pragma cplusplus reset
#pragma global_optimizer reset

#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801360FC(void *arg0);
#pragma cplusplus reset

void fn_80136168(void *arg0, s16 arg1, s16 arg2, s32 unused, void *arg4, u8 arg5);


s32 fn_80136268(void *arg0, void *arg1);


s32 fn_801362C8(void *arg0);
#pragma scheduling on
void fn_80136320(s32 *arg0, s16 *arg1);
#pragma scheduling reset
void *fn_801363C4(void *arg0, s16 arg1);
#pragma global_optimizer off
void fn_80136430(void *arg0);
#pragma global_optimizer reset
s16 fn_80136474(void *arg0);
#pragma cplusplus on
/* C++ destructor for a unit-panel widget (lbl_802918A0): destroy embeds, clear list, base dtor, optional free. */
extern "C" void *fn_801364A0(void *self, s16 doFree);


extern "C" void fn_801365A0(void *arg0);
#pragma cplusplus reset
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset
s16 fn_801366E4(void *arg0);
#pragma cplusplus on
/* C++ destructor for a mid unit-panel widget (lbl_80291944): destroy embeds, clear list, base dtor, optional free. */
extern "C" void *fn_8013670C(void *self, s16 doFree);


struct Rect367FC {
s16 left,top,right,bottom;
s16 width() { return right-left; }
s16 height() { return bottom-top; }
void set(s16 l,s16 t,s16 r,s16 b) { left=l; top=t; right=r; bottom=b; }
};
extern "C" void fn_801367FC(void *arg0);
#pragma cplusplus reset
#pragma cplusplus on


extern "C" void fn_8013692C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
#pragma cplusplus reset

#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void *fn_80136AC4(void *arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6);
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
#pragma cplusplus on
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
struct Obj_80136CD4 {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual s16 v4() const; virtual s16 v5() const;
 u8 pad[4]; s32 kind; u8 pad2[0xC]; f32 scale;
};
extern "C" s32 fn_80136CD4(const Obj_80136CD4 *self);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset
#pragma cplusplus reset
s32 fn_80136D78(void);


s32 fn_80136D80(void);
#pragma cplusplus on
extern "C" void *fn_80136D88(void *arg0, s16 arg1);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void *fn_80136E00(void *arg0, s16 arg1);
#pragma cplusplus reset

s32 fn_80136E68(void);


s32 fn_80136E70(void);


s32 fn_80136E78(void);
#pragma cplusplus on
#pragma cplusplus on
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
struct Obj_80136E80 {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual s16 v4() const; virtual s16 v5() const;
 u8 pad[4]; s32 kind; u8 pad2[0xC]; f32 scale;
};
extern "C" s32 fn_80136E80(const Obj_80136E80 *self);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset
#pragma cplusplus reset

s32 fn_80136F24(void);


void fn_80136F2C(ListIter *ret, List *list, ListIter *start, ListIter *end);
#pragma cplusplus on
extern "C" void fn_80136FDC(void *arg0);

extern "C" void fn_80137024(void *arg0, s32 arg1);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_8013729C(void *arg0, s32 arg1);
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset
#pragma use_lmw_stmw reset

extern f32 lbl_8036A620;
extern f32 lbl_8036A628;
extern f64 lbl_8036A630;
extern u8 lbl_802767E0[192];
extern void fn_8000A258(void);
extern s32 fn_8000A174(s32, u16);
extern void fn_8000A248(void);
extern void *fn_8000E0E4(s32);
extern void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
extern s32 fn_8007CCE8(s32, f32, f32);
void fn_801377BC(void *self,s16 x,s16 y,s32 message,s8 current,s8 maximum,s8 threshold);


void fn_801378E8(void *arg0, s32 arg1);


void *fn_801378F0(void *arg0, s16 arg1);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_8013795C(void *arg0, s32 arg1);
#pragma cplusplus reset
#pragma peephole off
void fn_80137D74(void *self,s16 x,s16 y,s32 message,s8 current,s8 maximum,s8 threshold);
#pragma peephole on
void fn_80137EA0(void *arg0, s32 arg1);


void *fn_80137EA8(void *arg0, s16 arg1);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_80137F14(void *arg0, s32 arg1);
#pragma cplusplus reset

void fn_80138808(void *arg0, s32 arg1);


void fn_80138898(void *arg0);


void fn_801388D4(void);


s32 fn_80138908(void *);


extern s32 fn_80138AB8(void *);
f32 fn_8013893C(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma dont_inline on
s32 fn_80138AB8(void *arg0);
#pragma dont_inline reset

f32 fn_80138AC0(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset


void *fn_80138C3C(void *arg0, s16 arg1);


void *fn_80138CA8(void *arg0, s16 arg1);


void fn_80138D14(void *arg0);


void fn_80138D44(void *arg0);


void fn_80138D88(void *arg0);


void *fn_80138DCC(void *arg0, s16 arg1);
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_80138E58(void *self, void *other);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80139084(void *arg0, s32 arg1);


extern "C" void fn_80139538(void *arg0, s32 arg1);


extern "C" void fn_801396C4(void *self, void *other);
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_80009C0C(f32);
extern "C" void fn_8001019C(s16, s16, u8, char *, ...);
extern "C" s32 fn_800102BC(s32, f32);
extern "C" s32 fn_800C3D48(void *);
extern "C" u8 fn_8014D8DC(void *);
extern "C" void fn_80155F20(s32, s32, s16, s16, s32, s32);
extern "C" void fn_80161AA8(s16, s16, s16, s16, s32, u8 *);
extern "C" void fn_80139884(void *arg0, s32 arg1);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80139A50(s32 *arg0, void *arg1);
#pragma cplusplus reset

#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma global_optimizer off
extern "C" void fn_80139B3C(void *self, void *other);
#pragma global_optimizer on
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_80139D60(void *arg0, void *arg1);

extern "C" void fn_80139E5C(void *arg0);
#pragma global_optimizer off
#pragma cplusplus on
extern "C" void fn_80139E88(void *arg0);


extern "C" void fn_8013A20C(void *arg0);
#pragma cplusplus reset
#pragma global_optimizer reset

#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma global_optimizer off
extern "C" void fn_8013A39C(void *self, void *other);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_8013A5A0(void *arg0, s32 arg1);
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma global_optimizer on
#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8013A9F4(void *arg0);
#pragma cplusplus reset
void fn_8013AA60(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5);


void fn_8013AAB4(void *arg0, s32 arg1, s16 arg2, s32 arg3, void *arg4, u8 arg5);
#pragma cplusplus on
#pragma optimization_level 3
#pragma optimization_level reset
#pragma cplusplus reset


s32 fn_8013AC00(void *arg0, s32 arg1);


void *fn_8013AC54(void *arg0);
#pragma cplusplus on
extern "C" void fn_8013ACC4(s32 *arg0, void *arg1);


extern "C" void fn_8013AD70(void *arg0, void *arg1);


extern "C" void fn_8013AF08(void *arg0, s16 arg1);
#pragma cplusplus reset

void fn_8013B064(void *arg0, void *arg1);


void fn_8013B120(void);
#pragma cplusplus on
extern "C" void *fn_8013B154(void *self, s16 doFree);
#pragma cplusplus reset

void fn_8013B254(void *arg0);


void fn_8013B308(void);


s16 fn_8013B30C(void *arg0);


void fn_8013B32C(void);


s16 fn_8013B330(void *arg0);


s16 fn_8013B35C(void *arg0);
#pragma cplusplus on
/* C++ destructor for a UI panel (lbl_80291AC8): destroy embeds, clear list, run base dtor, optional free. */
extern "C" void *fn_8013B364(void *self, s16 doFree);


extern "C" void fn_8013B464(void *arg0);
#pragma cplusplus reset
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset

void fn_8013B594(void *arg0, s16 arg1);
#pragma cplusplus on
/* C++ destructor for a UI panel (lbl_80291B1C): destroy embeds, clear list, run base dtor, optional free. */
extern "C" void *fn_8013B59C(void *self, s16 doFree);
#pragma cplusplus reset

void fn_8013B69C(void *arg0, s16 arg1);


s16 fn_8013B6A4(void *arg0);


void fn_8013B6AC(void *arg0);
#pragma cplusplus reset
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus on
extern "C" void *fn_8013B7E8(void *self, s16 doFree);


extern "C" void fn_8013B8D8(void *arg0);
#pragma cplusplus reset
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset

#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
typedef struct N_8013BA08 { struct N_8013BA08 *prev, *next; s32 owner; void *obj; } N_8013BA08;
typedef struct { N_8013BA08 *n; } I_8013BA08;
void fn_8013BA08(I_8013BA08 *ret, s32 *list, I_8013BA08 start, I_8013BA08 end);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset

#pragma use_lmw_stmw on
void fn_8013BAD4(void **outNode, s32 *listHead, void ***insertBefore, s32 *unitPtr);
#pragma use_lmw_stmw reset
int fn_8013BBF8(void *arg0);


void *fn_8013BC10(void *arg0, void *arg1);


void *fn_8013BE3C(s32 arg0);


void *fn_8013BFFC(s32 arg0);
#pragma cplusplus on
extern "C" void fn_8013C194(void *self, void *arg1, void *slot);
#pragma cplusplus reset
void fn_8013C388(void *arg0);


s32 fn_8013C3AC(void);
#pragma cplusplus on
extern "C" void fn_8013C3B4(void *unused, void *arg1);
#pragma cplusplus reset

#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_8013C600(void *arg0, void *arg1);
#pragma cplusplus on
extern "C" void fn_8013C814(void *arg0);
#pragma cplusplus reset

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus on
struct RefObj {
    virtual ~RefObj();
    s32 refCount;
};
extern "C" void fn_8015B954(s32, s32, s32);
extern "C" void fn_8013692C(s32, s32, s32, s32, s32, s32);
extern "C" void fn_8013CA2C(void *arg0);


extern "C" void fn_8013CA68(void *arg0, void *arg1);
#pragma cplusplus on
/* Space each child gfx ent evenly across parent width (v18); y = panel v37-v38. */
extern "C" void fn_8013CCA0(void *panel, void *group);
#pragma cplusplus reset

#pragma cplusplus reset
void fn_8013CD7C(void);
#pragma optimization_level 2
#pragma scheduling on
