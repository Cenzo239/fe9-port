// Segment 0x8012c3d0-0x8012ca6c of fepor unit text_8012C3D0 (tools/carve.py).
/* Functions from 0x8012C3D0 to 0x8013275C, found by decomp-toolkit. */
#include "common.h"


#include "global.h"
extern f64 lbl_8036A4F0;
extern f64 lbl_8036A4F8;
#include "unit.h"
#pragma cplusplus on
struct UnitListDrawablePanel {
    u8 pad[0x24];
    s16 offsets[20];
    virtual void *getDrawable(void *, s32);
};
#pragma cplusplus reset

extern f32 lbl_8036A500;
extern f32 lbl_8036A50C;
extern f32 lbl_8036A510;
extern f32 lbl_8036A514;
extern f32 lbl_8036A518;

s32 fn_8012C3D0(void) {
    return 0x168;
}

s32 fn_8012C3D8(void) {
    return 0x128;
}

s32 fn_8012C3E0(void) {
    return 0x16;
}

#pragma cplusplus on
#if TARGET_PC
/* r4 passes through to v29 (fn_80071F5C(unused, win) reads it): a no-argument call on the
   host leaves x1 = the callee's address (same class as fn_80144000, monkey campaign 9) */
extern "C" void fn_8012C3E8(void *arg0, void *arg1)
#else
extern "C" void fn_8012C3E8(void *arg0)
#endif
{
    struct Obj {
        u8 pad[4];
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
        virtual void v11();
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual void v15();
        virtual void v16();
        virtual void v17();
        virtual void v18();
        virtual void v19();
        virtual void v20();
        virtual void v21();
        virtual void v22();
        virtual void v23();
        virtual void v24();
        virtual void v25();
        virtual void v26();
        virtual void v27();
        virtual void v28();
#if TARGET_PC
        virtual void v29(void *);
#else
        virtual void v29();
#endif
    };
#if TARGET_PC
    ((Obj *)arg0)->v29(arg1);
#else
    ((Obj *)arg0)->v29();
#endif
}
#pragma cplusplus reset
char *fn_8012C414(void) {
    u8 fn_80109B0C(s32);
    void sprintf(void *, void *, ...);
    extern s32 lbl_80367A88;
    extern u8 lbl_802758F8[];
    extern char lbl_8032FE60[];

    sprintf(lbl_8032FE60, lbl_802758F8 + 0x10a, (u8)fn_80109B0C(lbl_80367A88));
    return lbl_8032FE60;
}

void *fn_8012C460(void) {
    extern u16 lbl_802758F8[];
    return (u8 *)lbl_802758F8 + 0x11B;
}

s32 fn_8012C470(void) {
    void fn_80109B00(void *, u8);
    u8 fn_80109B0C(void *);
    extern void *lbl_80367240;
    extern void *lbl_80367A88;
    u32 flags;
    s32 val;

    val = fn_80109B0C(lbl_80367A88);
    flags = *(u32 *)((u8 *)lbl_80367240 + 0x10);
    if (flags & 0x01000001) {
        val -= 1;
    }
    if (flags & 0x02000002) {
        val += 1;
    }
    if (val > 0xFF) {
        val = 0xFF;
    }
    if (val < 0) {
        val = 0;
    }
    fn_80109B00(lbl_80367A88, val);
    return 0;
}

char *fn_8012C4F0(void) {
    u8 fn_80109B24(s32);
    void sprintf(void *, void *, ...);
    extern s32 lbl_80367A88;
    extern u8 lbl_802758F8[];
    extern char lbl_8032FE60[];

    sprintf(lbl_8032FE60, lbl_802758F8 + 0x13C, (u8)fn_80109B24(lbl_80367A88));
    return lbl_8032FE60;
}

void *fn_8012C53C(void) {
    extern u16 lbl_802758F8[];
    return (u8 *)lbl_802758F8 + 0x14d;
}

s32 fn_8012C54C(void) {
    void fn_80109B18(void *, u8);
    u8 fn_80109B24(void *);
    extern void *lbl_80367240;
    extern void *lbl_80367A88;
    u32 flags;
    s32 val;

    val = fn_80109B24(lbl_80367A88);
    flags = *(u32 *)((u8 *)lbl_80367240 + 0x10);
    if (flags & 0x01000001) {
        val -= 1;
    }
    if (flags & 0x02000002) {
        val += 1;
    }
    if (val > 0xFF) {
        val = 0xFF;
    }
    if (val < 0) {
        val = 0;
    }
    fn_80109B18(lbl_80367A88, val);
    return 0;
}

char *fn_8012C5CC(void) {
    u8 fn_80109B48(s32);
    void sprintf(void *, void *, ...);
    extern s32 lbl_80367A88;
    extern u8 lbl_802758F8[];
    extern char lbl_8032FE60[];

    sprintf(lbl_8032FE60, lbl_802758F8 + 0x164, (u8)fn_80109B48(lbl_80367A88));
    return lbl_8032FE60;
}

void *fn_8012C618(void) {
    extern u16 lbl_802758F8[];
    return (u8 *)lbl_802758F8 + 0x175;
}

s32 fn_8012C628(void) {
    void fn_80109B30(void *, u8);
    u8 fn_80109B48(void *);
    extern void *lbl_80367240;
    extern void *lbl_80367A88;
    u32 flags;
    s32 val;

    val = fn_80109B48(lbl_80367A88);
    flags = *(u32 *)((u8 *)lbl_80367240 + 0x10);
    if (flags & 0x01000001) {
        val -= 1;
    }
    if (flags & 0x02000002) {
        val += 1;
    }
    if (val > 0xFF) {
        val = 0xFF;
    }
    if (val < 0) {
        val = 0;
    }
    fn_80109B30(lbl_80367A88, val);
    return 0;
}

char *fn_8012C6A8(void) {
#if TARGET_PC
 f32 fn_80109BA8(s32); void sprintf(void *, void *, ...);
#else
 double fn_80109BA8(s32); void sprintf(void *, ...);
#endif
 extern s32 lbl_80367A88; extern char lbl_802758F8[]; extern char lbl_8032FE60[];
 sprintf(lbl_8032FE60, lbl_802758F8 + 0x188, fn_80109BA8(lbl_80367A88));
 return lbl_8032FE60;
}

void *fn_8012C6F0(void) {
    extern char lbl_802758F8[];
    return &lbl_802758F8[0x19B];
}

s32 fn_8012C700(void) {
    M2C_UNK fn_80109B54(s32, f32);
    f32 fn_80109BA8(s32);
    extern void *lbl_80367240;
    extern s32 lbl_80367A88;
    extern f32 lbl_8036A4AC;
    extern f32 lbl_8036A4D8;
    f32 var_f1;
    s32 temp_r4;

    var_f1 = fn_80109BA8(lbl_80367A88);
    temp_r4 = M2C_FIELD(lbl_80367240, s32 *, 0x10);
    if (temp_r4 & 0x01000001) {
        var_f1 -= lbl_8036A4D8;
    }
    if (temp_r4 & 0x02000002) {
        var_f1 += lbl_8036A4D8;
    }
    if (var_f1 > lbl_8036A4AC) {
        var_f1 = lbl_8036A4AC;
    }
    if (var_f1 < lbl_8036A4D8) {
        var_f1 = lbl_8036A4D8;
    }
    fn_80109B54(lbl_80367A88, var_f1);
    return 0;
}

void fn_8012C788(s32 arg0, s32 arg1) {
    void *fn_8000CAA0(void *, s32);
    extern u8 lbl_80291084[];
    void *temp_r3;

    temp_r3 = fn_8000CAA0(lbl_80291084, arg1);
    *(s32 *)((u8 *)temp_r3 + 0x54) = arg0;
    *(u8 *)((u8 *)temp_r3 + 0x6C) = 2;
}

void fn_8012C7C8(s32 arg0, s32 arg1) {
    void *fn_8000CAA0(void *, s32);
    extern u8 lbl_80291084[];
    void *temp_r3;

    temp_r3 = fn_8000CAA0(lbl_80291084, arg1);
    *(s32 *)((u8 *)temp_r3 + 0x54) = arg0;
    *(u8 *)((u8 *)temp_r3 + 0x6C) = 1;
}

/* Refresh the select-menu help banner text from mode and whether a row is selected. */
void fn_8012C808(void *proc) {
    M2C_UNK fn_8000C070(void *, s32);
    s32 fn_8000E0E4(void *);
    M2C_UNK fn_80056AE0(s32, s32);
    extern u8 lbl_802EF4C8[];
    extern u8 lbl_80275AC0[];

    if ((u8)lbl_802EF4C8[8] == 0x81) {
        fn_8000C070(proc, 0);
    }

    if ((s8)M2C_FIELD(proc, u8 *, 0x62) < 0) {
        switch (M2C_FIELD(proc, u8 *, 0x6C)) {
        case 1:
        case 2:
            fn_80056AE0(M2C_FIELD(proc, s32 *, 0x50), fn_8000E0E4((void *)(lbl_80275AC0 + 0x5A)));
            return;
        case 4:
            fn_80056AE0(M2C_FIELD(proc, s32 *, 0x50), fn_8000E0E4((void *)(lbl_80275AC0 + 0x6B)));
            return;
        default:
            fn_80056AE0(M2C_FIELD(proc, s32 *, 0x50), fn_8000E0E4((void *)(lbl_80275AC0 + 0x7B)));
            return;
        }
    } else {
        switch (M2C_FIELD(proc, u8 *, 0x6C)) {
        case 1:
        case 2:
            fn_80056AE0(M2C_FIELD(proc, s32 *, 0x50), fn_8000E0E4((void *)(lbl_80275AC0 + 0x8A)));
            return;
        case 4:
            fn_80056AE0(M2C_FIELD(proc, s32 *, 0x50), fn_8000E0E4((void *)(lbl_80275AC0 + 0x9B)));
            return;
        default:
            fn_80056AE0(M2C_FIELD(proc, s32 *, 0x50), fn_8000E0E4((void *)(lbl_80275AC0 + 0xAB)));
            return;
        }
    }
}

void fn_8012C964(s32 arg0) {
    void *fn_8000CAA0(void *, s32);
    extern u8 lbl_80290FA0[];
    void *temp_r3;
    temp_r3 = fn_8000CAA0(lbl_80290FA0, arg0);
    *(u32 *)((u8 *)temp_r3 + 0x54) = 0;
    *(u8 *)((u8 *)temp_r3 + 0x6C) = 3;
}

void fn_8012C9A0(s32 arg0) {
    void *fn_8000CAA0(void *, s32);
    s32 fn_8012C9E8(s32, void *);
    extern u8 lbl_80290EB0[];
    void *temp_r3;

    temp_r3 = fn_8000CAA0(lbl_80290EB0, arg0);
    *(u8 *)((u8 *)temp_r3 + 0x60) = 0;
    *(void **)((u8 *)temp_r3 + 0x54) = fn_8012C9E8;
    *(u8 *)((u8 *)temp_r3 + 0x6C) = 4;
}

s32 fn_8012C9E8(s32 unused, void *arg1)
{
    *(s32 *)((u8 *)arg1 + 0x1A0) ^= 0x80000000;
    return 1;
}

void fn_8012C9FC(s32 arg0, s32 arg1) {
    extern u8 lbl_80290EB0[];
    void *fn_8000CAA0(void *, s32);
    void *obj;

    obj = fn_8000CAA0(lbl_80290EB0, arg1);
    *(u8 *)((u8 *)obj + 0x60) = (u8)arg0;
    *(s32 *)((u8 *)obj + 0x54) = 0;
    *(u8 *)((u8 *)obj + 0x6C) = 0;
}

extern u8 lbl_80290E88[16];
void fn_8012CA40(s32 arg0) {
    void fn_8000CAA0(void *, s32);
    extern u8 lbl_80290E88[16];
    fn_8000CAA0(lbl_80290E88, arg0);
}

void fn_8012CA6C(void *arg0);


void fn_8012CC0C(void *arg0);


void fn_8012CCA4(void *arg0);


void fn_8012CE34(void *proc);
#pragma cplusplus on
extern "C" void fn_8012CF7C(void *arg0);
#pragma global_optimizer off
#pragma global_optimizer reset
#pragma cplusplus reset

s32 fn_8012D554(void);


void fn_8012D55C(void *proc);


void fn_8012D6A4(void *arg0);


s32 fn_8012DC74(void *arg0);


s32 fn_8012DD94(void *arg0);


void fn_8012DED8(void *arg0);


void fn_8012DF40(void *arg0);
#pragma use_lmw_stmw on
void fn_8012DFA8(void *arg0);
#pragma global_optimizer off
void fn_8012EF04(void *arg0);


void fn_8012EF5C(void *arg0, void *arg1, s32 arg2);
#pragma cplusplus on
#pragma cplusplus reset


void fn_8012F154(void *arg0, void *arg1, s32 arg2, s32 arg3, f32 x, f32 y);
#pragma cplusplus on
#pragma cplusplus reset
#pragma global_optimizer on
s32 fn_8012F26C(void);


/* Draw a translucent fill for the unit-list body at (x, y), height = rowCount*24. */
void fn_8012F274(void *panel, void *tex, f32 x, f32 y);
#pragma cplusplus on
extern "C" void fn_8012F360(void *arg0);
#pragma cplusplus reset

void fn_8012F5A8(s32 unused0, s32 unused1, s32 *arg2, s32 *arg3, s32 *arg4, s32 *arg5);
#pragma use_lmw_stmw on
void fn_8012F5CC(void *arg0);
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_8012FA3C(void *arg0);
#pragma cplusplus reset

/* Draw the unit-list panel frame and scrolled body at (x, y). */
void fn_8012FE1C(void *panel, void *tex, f32 x, f32 y);
#pragma use_lmw_stmw on
void fn_8012FF60(void *arg0);
#pragma use_lmw_stmw reset

void fn_801302C0(void);
#pragma cplusplus reset
#pragma use_lmw_stmw on
void fn_801302F4(void *arg0);
#pragma cplusplus on
extern "C" void fn_801305F8(void *arg0);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

s32 fn_80130858(void);


void fn_80130860(void);


void fn_80130890(void);


void fn_801308C0(void);


void fn_801308F0(void);


void fn_80130920(void);


void fn_80130950(void *unused, void *arg1, f32 farg0, f32 farg1);


s32 fn_80130A40(void *arg0, void *arg1, s32 arg2);


void *fn_80130AE4(void *unused, s32 arg1);


void fn_80130B10(s32 unused, s32 kind, s32 *a, s32 *b, s32 *c, s32 *d);


void *fn_80130B68(void *buf, void *entry, s32 kind);


s32 fn_80130C54(s32 unused, void *arg1, s32 arg2);


void *fn_80130CB0(void *unused, s32 arg1);


void fn_80130CDC(s32 unused, s32 kind, s32 *a, s32 *b, s32 *c, s32 *d);


void fn_80130D34(void *arg0, void *arg1, s32 arg2, s32 arg3, f32 x, f32 y);


char *fn_80130E4C(char *buf, void **pUnit, u32 kind);


extern u16 jumptable_802911EC[];
s32 fn_80131020(void *menu, void *entry, u32 col);


void *fn_801310F4(s32 arg0, u32 arg1);


void fn_801311A4(s32 unused,s32 index,s32 *left,s32 *top,s32 *right,s32 *bottom);


void *fn_80131308(void *arg0, void **arg1, s32 arg2);


extern s32 fn_8010424C(void*);
s32 fn_80131464(s32 unused, void **arg1, s32 arg2);


void *fn_801314DC(void *unused, s32 arg1);


void fn_80131524(s32 unused, s32 kind, s32 *a, s32 *b, s32 *c, s32 *d);


void *fn_801315B0(void *arg0,void *arg1,s32 index);


s32 fn_80131714(void *arg0, u8 *arg1, u32 arg2);


void *fn_801317B0(s32 arg0, s32 arg1);


/* Return the atlas UV rect for select-menu icon index. */
void fn_80131854(s32 unused, s32 index, s32 *left, s32 *top, s32 *right, s32 *bottom);


void *fn_8013196C(void *arg0,void *arg1,s32 arg2);


s32 fn_80131AA8(s32 arg0, void *arg1, s32 arg2);


void *fn_80131B24(s32 arg0, s32 arg1);


/* Write the atlas left/top/right/bottom for select-menu combat icon index 0-4. */
void fn_80131B9C(s32 unused, s32 index, s32 *left, s32 *top, s32 *right, s32 *bottom);


char *fn_80131C78(char *buf, void **pUnit, u32 kind);


s32 fn_80131F70(void *arg0, void *arg1, u32 arg2);


void *fn_80132018(s32 arg0, u32 arg1);


void fn_801320B8(s32 unused, s32 index, s32 *left, s32 *top, s32 *right, s32 *bottom);


void *fn_801321F4(void *arg0,void **arg1,s32 arg2);


s32 fn_8013236C(s32 unused, void **arg1, s32 arg2);


void *fn_80132414(s32 arg0, s32 arg1);


/* Write the atlas left/top/right/bottom for select-menu stat icon index 0-5. */
void fn_801324A0(s32 unused, s32 index, s32 *left, s32 *top, s32 *right, s32 *bottom);


void *fn_801325A8(s32 unused, void **arg1, s32 arg2);
#pragma peephole off
s32 fn_80132624(s32 unused, void **arg1, s32 arg2);
#pragma peephole reset
void *fn_80132688(void *unused, s32 arg1);


void fn_801326D0(s32 unused, s32 kind, s32 *a, s32 *b, s32 *c, s32 *d);


extern f32 lbl_8036A500;
extern f32 lbl_8036A50C;
extern f32 lbl_8036A510;
extern f64 lbl_8036A4F0;
extern f64 lbl_8036A4F8;
extern u8 lbl_80275AC0[];
extern u32 jumptable_8029137C[];
extern u8 lbl_80275AC0[];
