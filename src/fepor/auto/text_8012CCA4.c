// Cut from fepor-decomp unit auto__text_8012C3D0.c (tools/cut_fepor.py).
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

s32 fn_8012C3D0(void);


s32 fn_8012C3D8(void);


s32 fn_8012C3E0(void);
#pragma cplusplus on
extern "C" void fn_8012C3E8(void *arg0);
#pragma cplusplus reset
char *fn_8012C414(void);


void *fn_8012C460(void);


s32 fn_8012C470(void);


char *fn_8012C4F0(void);


void *fn_8012C53C(void);


s32 fn_8012C54C(void);


char *fn_8012C5CC(void);


void *fn_8012C618(void);


s32 fn_8012C628(void);


char *fn_8012C6A8(void);


void *fn_8012C6F0(void);


s32 fn_8012C700(void);


void fn_8012C788(s32 arg0, s32 arg1);


void fn_8012C7C8(s32 arg0, s32 arg1);


/* Refresh the select-menu help banner text from mode and whether a row is selected. */
void fn_8012C808(void *proc);


void fn_8012C964(s32 arg0);


void fn_8012C9A0(s32 arg0);


s32 fn_8012C9E8(s32 unused, void *arg1);


void fn_8012C9FC(s32 arg0, s32 arg1);


extern u8 lbl_80290E88[16];
void fn_8012CA40(s32 arg0);
#pragma cplusplus on
void fn_8012CA6C(void *arg0);
#pragma cplusplus reset
void fn_8012CC0C(void *arg0);
#pragma cplusplus on
extern "C" void fn_8012CCA4(void *arg0)
{
    struct VObj {
        u8 pad[0x2C];
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6(s32);
    };
    struct Entry {
        u32 a;
        void *b;
        u8 pad[0x1C];
    };
    extern u8 lbl_80330708[];
    extern u8 lbl_80275AC0[];

    void fn_800C428C(void *);
    void fn_800C426C(void *);
    void fn_800616A0(void *);
    void fn_80056A04(void *, s32);
    void fn_80057A10(void *, s32);
    void fn_8000C60C(void *);
    void fn_80109020(void *);
    void fn_8003F670(void *);
    void fn_8006D8E8(void *);
    void fn_8005C7C8(void *);

    u8 *object;
    u8 *bs;
    u32 flags;
    VObj *obj4c;

    object = (u8 *)arg0;

    if ((signed char)object[0x62] < 0) {
        *(u32 *)(lbl_80330708 + 0xB0) = 0;
    } else {
        *(u32 *)(lbl_80330708 + 0xB0) =
            *(u32 *)((u8 *)*(u32 **)(object + 0x3C) + *(s8 *)(object + 0x62) * 0x24);
    }

    bs = lbl_80330708;
    bs[0xA9] = object[0x63];

    flags = object[0x66];
    if ((s8)object[0x67] < 0) {
        flags |= 0x80;
    }
    bs[0xAA] = flags;

    for (s32 i = 0; i < object[0x6D]; i++) {
        fn_800C428C((*(void ***)(object + 0x38))[i]);
    }
    fn_800C426C(*(void **)(object + 0x38));

    if (object[0x61] != 0) {
        for (s32 i = 0; i < object[0x61]; i++) {
            fn_800616A0((*(Entry **)(object + 0x3C))[i].b);
        }
        fn_800C426C(*(void **)(object + 0x3C));
    }

    fn_80056A04(*(void **)(object + 0x50), 1);

    obj4c = *(VObj **)(object + 0x4C);
    if (obj4c != 0) {
        obj4c->v6(1);
    }

    fn_80057A10(*(void **)(object + 0x44), 1);
    fn_80057A10(*(void **)(object + 0x48), 1);
    fn_8000C60C(*(void **)(object + 0x34));

    fn_80109020(lbl_80275AC0 + 0xBA);
    fn_8003F670(*(void **)(object + 0x30));
    fn_8006D8E8(*(void **)(object + 0x40));
    fn_8005C7C8(lbl_80275AC0 + 0xC7);
}
#pragma cplusplus reset
void fn_8012CE34(void *proc);
#pragma cplusplus on
extern "C" void fn_8012CF7C(void *arg0);
#pragma global_optimizer off
#pragma global_optimizer reset
#pragma cplusplus reset

s32 fn_8012D554(void);


void fn_8012D55C(void *proc);
#pragma push
#pragma optimization_level 4
void fn_8012D6A4(void *arg0);
#pragma pop
s32 fn_8012DC74(void *arg0);


s32 fn_8012DD94(void *arg0);


void fn_8012DED8(void *arg0);


void fn_8012DF40(void *arg0);
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma optimization_level 3
void fn_8012DFA8(void *arg0);
#pragma pop
#pragma use_lmw_stmw on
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
#pragma opt_lifetimes off
extern "C" void fn_8012F360(void *arg0);
#pragma opt_lifetimes reset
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
#pragma push
#pragma optimization_level 4
void fn_801302F4(void *arg0);
#pragma cplusplus on
#pragma push
#pragma opt_lifetimes off
extern "C" void fn_801305F8(void *arg0);
#pragma pop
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
#pragma push
#pragma opt_pointer off
void fn_80130D34(void *arg0, void *arg1, s32 arg2, s32 arg3, f32 x, f32 y);
#pragma pop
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
