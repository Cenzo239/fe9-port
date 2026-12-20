// Segment 0x801ae3f8-0x801aecf8 of fepor unit text_801AE3F8 (tools/carve.py).
/* Functions from 0x801AE3F8 to 0x801B3220, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
#pragma cplusplus on
struct SetupMenuObj {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(s32); virtual void v12(s32);
};
#pragma cplusplus reset
extern u8 lbl_802917D0[];
extern struct unk_struct lbl_80331C6C;

void *fn_801AE3F8(u32 arg0) {
    void *fn_8000CAA0(void *, u32);
    void *fn_8000CAF0(void *, u32);
    void fn_801403F0(void *);
    extern u8 lbl_802975D0[];
    extern u8 lbl_80297890[];
    void *var_r31;

    if (arg0 != 0U) {
        var_r31 = fn_8000CAA0(lbl_802975D0, arg0);
    } else {
        var_r31 = fn_8000CAF0(lbl_802975D0, arg0);
    }
    if (var_r31 != NULL) {
        fn_801403F0(var_r31);
        *(s32 *)((u8 *)var_r31 + 0x40) = 0;
        *(s32 *)((u8 *)var_r31 + 0x44) = 0;
        *(s32 *)((u8 *)var_r31 + 0x48) = 0;
        *(s32 *)((u8 *)var_r31 + 0x4C) = 0;
        *(s32 *)((u8 *)var_r31 + 0x50) = 0;
        *(s32 *)((u8 *)var_r31 + 0x54) = 0;
        *(s32 *)((u8 *)var_r31 + 0x58) = 0;
        *(s32 *)((u8 *)var_r31 + 0x60) = 0;
        *(s32 *)((u8 *)var_r31 + 0x64) = 0;
        *(u8 **)((u8 *)var_r31 + 0x6C) = lbl_80297890;
    }
    return var_r31;
}

void fn_801AE498(void *arg0) {
    void fn_8013FE0C(void *);
    fn_8013FE0C(arg0);
}

#pragma cplusplus on
/* Release a UI panel's child refs and destroy the panel base. */
extern "C" void fn_801AE4B8(void *panel) {
    extern void fn_80140304(void *, s32);
    extern u16 lbl_80367A58;

    struct RefObj {
        virtual void destroy(s32);
        s32 refCount;
    };

    struct Holder {
        u8 pad[0x40];
        RefObj *child0;
        RefObj *child1;
        RefObj *child2;
        RefObj *child3;
        RefObj *child4;
        RefObj *child5;
        RefObj *child6;
        u8 pad5c[4];
        RefObj *child7;
        RefObj *child8;
    };

    Holder *h;
    RefObj *p;

    lbl_80367A58 &= 0xFFFFFFEF;
    h = (Holder *)panel;
    if (h != NULL) {
        p = h->child0;
        if (p != NULL) {
            if (--p->refCount == 0 && p != NULL) {
                p->destroy(1);
            }
            h->child0 = (RefObj *)0;
        }
        p = h->child1;
        if (p != NULL) {
            if (--p->refCount == 0 && p != NULL) {
                p->destroy(1);
            }
            h->child1 = (RefObj *)0;
        }
        p = h->child2;
        if (p != NULL) {
            if (--p->refCount == 0 && p != NULL) {
                p->destroy(1);
            }
            h->child2 = (RefObj *)0;
        }
        p = h->child3;
        if (p != NULL) {
            if (--p->refCount == 0 && p != NULL) {
                p->destroy(1);
            }
            h->child3 = (RefObj *)0;
        }
        p = h->child4;
        if (p != NULL) {
            if (--p->refCount == 0 && p != NULL) {
                p->destroy(1);
            }
            h->child4 = (RefObj *)0;
        }
        p = h->child5;
        if (p != NULL) {
            if (--p->refCount == 0 && p != NULL) {
                p->destroy(1);
            }
            h->child5 = (RefObj *)0;
        }
        p = h->child6;
        if (p != NULL) {
            if (--p->refCount == 0 && p != NULL) {
                p->destroy(1);
            }
            h->child6 = (RefObj *)0;
        }
        p = h->child7;
        if (p != NULL) {
            if (--p->refCount == 0 && p != NULL) {
                p->destroy(1);
            }
            h->child7 = (RefObj *)0;
        }
        p = h->child8;
        if (p != NULL) {
            if (--p->refCount == 0 && p != NULL) {
                p->destroy(1);
            }
            h->child8 = (RefObj *)0;
        }
        fn_80140304(h, 0);
    }
}
#pragma cplusplus reset

void fn_801AE73C(s32 arg0) {
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern u8 lbl_8027BD18[];
    
    s32 temp_r4;
    u8 var_r3;

    var_r3 = 0;
    if ((lbl_80367110 & 0x10) && !(lbl_80367110 & 0x20)) {
        var_r3 = 1;
    }
    if (var_r3 == 0) {
        temp_r4 = *(s32*)((char*)lbl_80367240 + 4);
        if (temp_r4 & (*(s32*)((char*)lbl_80367240 + 8) ^ temp_r4) & 0x300) {
            fn_801475FC(&lbl_8027BD18[0x36E], 0x64);
            fn_8000C188(arg0);
        }
    }
}

void fn_801AE7C0(void *arg0) {
    void fn_8011D79C(s32);
    void *fn_8013FF94(void *, s32, s32);
    void fn_801658DC(void *, s32);
    void *inner;
    s32 saved;
    void *ret;

    fn_8011D79C(*(s32 *)(*(u8 **)((u8 *)arg0 + 0x6C) + 0x50));
    inner = *(void **)((u8 *)arg0 + 0x6C);
    saved = *(s32 *)((u8 *)inner + 0x88);
    ret = fn_8013FF94(arg0, -0x1000, 0);
    if (ret != NULL) {
        fn_801658DC(ret, saved);
    }
}

void fn_801AE81C(void *arg0) {
    void fn_8011D79C(s32);
    void *fn_8013FF94(void *, s32, s32);
    void fn_801658DC(void *, s32);
    void *inner;
    s32 saved;
    void *ret;

    fn_8011D79C(*(s32 *)(*(u8 **)((u8 *)arg0 + 0x6C) + 0x58));
    inner = *(void **)((u8 *)arg0 + 0x6C);
    saved = *(s32 *)((u8 *)inner + 0x88);
    ret = fn_8013FF94(arg0, -0x1000, 0);
    if (ret != NULL) {
        fn_801658DC(ret, saved);
    }
}

#pragma cplusplus on
extern "C" void fn_801AE878(void *arg0) {
    struct VObj {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11(s32);
    };
    s32 fn_8013AC54(s32);
    void fn_8013AD70(s32, s32);
    VObj *fn_8013FF94(void *, s32, s32);
    void fn_8000C070(void *, s32);
    extern u8 lbl_80330708[];
    s32 temp_r31;
    VObj *temp_r30;

    temp_r31 = *(s32 *)((u8 *)arg0 + 0x54);
    temp_r30 = fn_8013FF94(arg0, 0xA, 0);
    fn_8013AD70(temp_r31, *(s32 *)(lbl_80330708 + 0xB0));
    temp_r30->v11(fn_8013AC54(temp_r31));
    fn_8000C070(arg0, *(u8 *)((u8 *)arg0 + 0x68));
}
extern "C" void fn_801AE908(void *arg0) {
    struct VObj {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void v11(s32);
    };
    s32 fn_8013AC54(s32);
    void fn_8013AD70(s32, s32);
    VObj *fn_8013FF94(void *, s32, s32);
    extern u8 lbl_80330708[];
    s32 temp_r31;
    VObj *temp_r30;

    temp_r31 = *(s32 *)((u8 *)arg0 + 0x54);
    temp_r30 = fn_8013FF94(arg0, 0xA, 0);
    fn_8013AD70(temp_r31, *(s32 *)(lbl_80330708 + 0xAC));
    temp_r30->v11(fn_8013AC54(temp_r31));
}
#pragma cplusplus reset
void fn_801AE980(void *arg0) {
    M2C_UNK fn_8000C070(void *, u8);
    fn_8000C070(arg0, *(u8 *)((char *)arg0 + 0x68));
}

void fn_801AE9A4(void *arg0) {
    s32 fn_8013FF94(void *, s32, s32);
    void fn_8013FF00(void *, s32);
    void fn_8011D79C(void *);
    void fn_801475FC(void *, s32);
    void fn_8000C188(void *);
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern u8 lbl_8027BD18[];
    u8 flag;
    u32 a;
    u32 b;

    fn_8013FF00(arg0, fn_8013FF94(arg0, -0x1000, 0));
    flag = 0;
    if ((lbl_80367110 & 0x10) != 0 && (lbl_80367110 & 0x20) == 0) {
        flag = 1;
    }
    if (flag == 0) {
        a = *(u32 *)((u8 *)lbl_80367240 + 4);
        b = *(u32 *)((u8 *)lbl_80367240 + 8);
        if ((a & (b ^ a) & 0x300) != 0) {
            fn_8013FF00(arg0, *(s32 *)((u8 *)arg0 + 0x54));
            fn_8011D79C(*(void **)((u8 *)*(void **)((u8 *)arg0 + 0x6C) + 0x68));
            fn_801475FC(lbl_8027BD18 + 0x36E, 0x64);
            fn_8000C188(arg0);
        }
    }
}

void fn_801AEA58(void *proc) {
    /* On A/B, show MESS_FSHOP_CAPACITY_NG_NEXT, refresh caption, play SE, and clear this callback. */
    u32 fn_8013FF94(void *, s32, s32);
    void fn_8013FF00(void *, s32);
    void fn_8011D79C(void *);
    void fn_801475FC(void *, s32);
    void fn_801658DC(u32, s32);
    void fn_8000C188(void *);
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern u8 lbl_8027BD18[];
    u8 inputLocked;
    u32 held;
    u32 prev;
    s32 captionId;
    u32 caption;

    fn_8013FF00(proc, fn_8013FF94(proc, -0x1000, 0));
    inputLocked = 0;
    if ((lbl_80367110 & 0x10) != 0 && (lbl_80367110 & 0x20) == 0) {
        inputLocked = 1;
    }
    if (inputLocked == 0) {
        held = *(u32 *)((u8 *)lbl_80367240 + 4);
        prev = *(u32 *)((u8 *)lbl_80367240 + 8);
        if ((held & (prev ^ held) & 0x300) != 0) {
            fn_8011D79C(*(void **)((u8 *)*(void **)((u8 *)proc + 0x6C) + 0x60));
            fn_801475FC(lbl_8027BD18 + 0x36E, 0x64);
            captionId = *(s32 *)((u8 *)*(void **)((u8 *)proc + 0x6C) + 0x88);
            caption = fn_8013FF94(proc, -0x1000, 0);
            if (caption != 0) {
                fn_801658DC(caption, captionId);
            }
            fn_8000C188(proc);
        }
    }
}

void fn_801AEB30(void *proc) {
    /* On A/B, show MESS_FSHOP_ANIMAL_NG_NEXT, refresh caption, play SE, and clear this callback. */
    u32 fn_8013FF94(void *, s32, s32);
    void fn_8013FF00(void *, s32);
    void fn_8011D79C(void *);
    void fn_801475FC(void *, s32);
    void fn_801658DC(u32, s32);
    void fn_8000C188(void *);
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern u8 lbl_8027BD18[];
    u8 inputLocked;
    u32 held;
    u32 prev;
    s32 captionId;
    u32 caption;

    fn_8013FF00(proc, fn_8013FF94(proc, -0x1000, 0));
    inputLocked = 0;
    if ((lbl_80367110 & 0x10) != 0 && (lbl_80367110 & 0x20) == 0) {
        inputLocked = 1;
    }
    if (inputLocked == 0) {
        held = *(u32 *)((u8 *)lbl_80367240 + 4);
        prev = *(u32 *)((u8 *)lbl_80367240 + 8);
        if ((held & (prev ^ held) & 0x300) != 0) {
            fn_8013FF00(proc, *(s32 *)((u8 *)proc + 0x54));
            fn_8011D79C(*(void **)((u8 *)*(void **)((u8 *)proc + 0x6C) + 0x4C));
            captionId = *(s32 *)((u8 *)*(void **)((u8 *)proc + 0x6C) + 0x70);
            caption = fn_8013FF94(proc, -0x1000, 0);
            if (caption != 0) {
                fn_801658DC(caption, captionId);
            }
            fn_801475FC(lbl_8027BD18 + 0x36E, 0x64);
            fn_8000C188(proc);
        }
    }
}

void fn_801AEC14(void *proc) {
    /* On A/B, show MESS_FSHOP_ITEMMAX_NG_NEXT, refresh caption, play SE, and clear this callback. */
    u32 fn_8013FF94(void *, s32, s32);
    void fn_8013FF00(void *, s32);
    void fn_8011D79C(void *);
    void fn_801475FC(void *, s32);
    void fn_801658DC(u32, s32);
    void fn_8000C188(void *);
    extern u32 lbl_80367110;
    extern void *lbl_80367240;
    extern u8 lbl_8027BD18[];
    u8 inputLocked;
    u32 held;
    u32 prev;
    s32 captionId;
    u32 caption;

    fn_8013FF00(proc, fn_8013FF94(proc, -0x1000, 0));
    inputLocked = 0;
    if ((lbl_80367110 & 0x10) != 0 && (lbl_80367110 & 0x20) == 0) {
        inputLocked = 1;
    }
    if (inputLocked == 0) {
        held = *(u32 *)((u8 *)lbl_80367240 + 4);
        prev = *(u32 *)((u8 *)lbl_80367240 + 8);
        if ((held & (prev ^ held) & 0x300) != 0) {
            fn_8013FF00(proc, *(s32 *)((u8 *)proc + 0x54));
            fn_8011D79C(*(void **)((u8 *)*(void **)((u8 *)proc + 0x6C) + 0x44));
            captionId = *(s32 *)((u8 *)*(void **)((u8 *)proc + 0x6C) + 0x70);
            caption = fn_8013FF94(proc, -0x1000, 0);
            if (caption != 0) {
                fn_801658DC(caption, captionId);
            }
            fn_801475FC(lbl_8027BD18 + 0x36E, 0x64);
            fn_8000C188(proc);
        }
    }
}

void fn_801AECF8(void *arg0);


void fn_801AEDA0(void *arg0);
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma optimization_level 3
extern "C" void fn_801AEE58(void *arg0);
#pragma optimization_level reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
void fn_801AF020(void *panel);


void fn_801AF148(void *arg0);


void fn_801AF1C8(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset


void fn_801AF2E0(void *panel);


void fn_801AF40C(void *arg0);
#pragma cplusplus on
#pragma global_optimizer off
extern "C" void fn_801AF48C(void *arg0);
#pragma global_optimizer on
extern "C" void fn_801AF6BC(void *arg0);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_801AFD60(void *arg0);
#pragma cplusplus on
extern "C" void fn_801AFF9C(void *arg0);
#pragma cplusplus reset

#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset

void fn_801B04F8(void *arg0);
#pragma cplusplus on
extern "C" void fn_801B0564(void *arg0);


extern "C" void fn_801B0978(void *arg0);


extern "C" void fn_801B0AEC(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset
#pragma opt_common_subs off
void fn_801B0C70(void *arg0);
#pragma opt_common_subs on
void fn_801B0D6C(void *arg0);


void fn_801B0E38(void *arg0);


void fn_801B0F60(void *arg0);


void fn_801B0FE0(void *arg0);


void fn_801B1130(void *arg0);


void fn_801B1194(s32 arg0);


extern s32 lbl_80273DF8[];
extern u16* lbl_80296128;
void fn_801B1218(void *self);


void fn_801B1400(void *arg0);


void fn_801B1480(void *arg0);
#pragma cplusplus on
extern "C" void fn_801B14DC(void *arg0);
#pragma cplusplus reset
void fn_801B1A7C(void *panel);


/* Create the confirm child at self+0x48 (id 6), bind lbl_80368230's item, slide it in, and set help text. */
void fn_801B1B7C(void *self);


void fn_801B1C60(void);


void fn_801B1C64(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset


void fn_801B1E54(void *arg0);


void fn_801B1ED4(void *arg0);
#pragma cplusplus on
extern "C" void fn_801B224C(void *arg0);
#pragma cplusplus reset

void fn_801B2644(void *arg0);


/* Create the secondary list panel at self+0x44, positioned from the panel at +0x40, and slide it in. */
void fn_801B26A0(void *self);


void fn_801B27A0(void *arg0);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_801B27B0(void *arg0);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

void fn_801B2A80(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset


void fn_801B2C58(void *arg0);


void fn_801B2DA8(void *arg0);


void fn_801B2E3C(void *arg0);


/* Create the main list panel at self+0x40, attach it, and set its caption text. */
void fn_801B2EBC(void *self);


void fn_801B2FA8(void *arg0);


void *fn_801B3150(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);


void *fn_801B31E4(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

extern s32 lbl_80367110;
extern s32 *lbl_80367240;
extern u8 lbl_8027BD18[];
#include "global.h"
#include "unit.h"

extern struct SomeStruct lbl_802EF4C8;
