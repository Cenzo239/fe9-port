// Segment 0x8002fc64-0x80031508 of fepor unit text_8002887C (tools/carve.py).
/* Functions from 0x8002887C to 0x80033080, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC
#include "fe9/calm.h"   /* decoration at normal tempo in turbo */
#else
#define CALM_TIME OSGetTime
#endif
void fn_801481CC(void *, s32);

void fn_8002F6E8(void *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);

static inline void *map_find_xy(s32 *arg0, s8 arg1, s8 arg2) {
    s32 *p;
    s32 i;
    s32 n;

    n = *arg0;
    p = arg0;
    for (i = 0; i < n; p = (s32 *)((char *)p + 0x14), i++) {
        if (arg1 == *(s8 *)((char *)p + 8) && arg2 == *(s8 *)((char *)p + 9)) {
            return (void *)((char *)arg0 + i * 0x14 + 8);
        }
    }
    return NULL;
}

static inline u8 *map_first(s32 *m) {
    s32 c;
    u8 *e;

    c = *m;
    e = (u8 *)m + 8;
    if (c <= 0) {
        e = (u8 *)0;
    }
    return e;
}

#pragma cplusplus on
static inline bool map_get_unit_id(u8 *map, s32 x, s32 y, u8 *out) {
    u8 id = map[x + (y << 6) + 0xD];
    *out = id;
    return id;
}
#pragma cplusplus reset

void fn_8002887C(void);
#pragma global_optimizer off
void fn_800288E4(void);
#pragma global_optimizer on
void fn_80028950(void);


void fn_800289D0(void *arg0);


void fn_80028B4C(s32 arg0);


void fn_80028B94(void *proc);


void fn_80028C90(s32 arg0);


void fn_80028D04(void *arg0);


void fn_80028DBC(void *arg0);


void fn_80028EC8(s32 arg0);


void fn_80028F28(void);


void fn_80028FE4(void *proc);


void fn_800291D8(void *proc);


void fn_800294E8(void);


void fn_80029598(void);


void fn_80029730(void);


void fn_80029784(void);


void *fn_800297C0(void *arg0, s16 arg1);


s32 fn_80029848(void *arg0);
#pragma cplusplus on
extern "C" {
void fn_80029858(s8 x, s8 y);


void fn_800299B8(void *arg0);
#pragma cplusplus on
void fn_80029C08(void *arg0);
#pragma cplusplus reset

}
#pragma cplusplus reset

#pragma global_optimizer off
#pragma cplusplus on
extern "C" void fn_80029E4C(void *arg0);
#pragma cplusplus on
#pragma global_optimizer off
extern "C" void fn_8002A084(void *arg0);
#pragma global_optimizer reset
#pragma cplusplus reset
extern "C" void fn_8002A2BC(void *arg0);


extern "C" void fn_8002A4F4(struct Unit* unit);
#pragma cplusplus on
extern "C" void fn_8001EDA0(void *);
extern "C" void fn_8002F728(void *);
extern "C" void fn_8002A63C(void *arg0);
#pragma cplusplus on
extern "C" void fn_8002A784(void *unit, u8 *arg1);


extern "C" void fn_8002A8CC(void *arg0, void *arg1);


extern "C" void fn_8002AA34(void *arg0, void *arg1);
#pragma use_lmw_stmw on
#pragma global_optimizer off


extern "C" void fn_8002AB9C(void *arg0, void *arg1);
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma global_optimizer off
extern "C" void fn_8002AD04(void *arg0, void *arg1);
#pragma global_optimizer reset
extern "C" void fn_8002AE6C(void *arg0);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8002B0A4(void *arg0);
#pragma cplusplus reset

extern "C" void fn_8002B2E8(void *arg0);
#pragma cplusplus on
extern "C" void fn_8002B520(void *arg0);
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_800227F8(void *, s32);
extern "C" void fn_8002F728(void *);
extern "C" void fn_8002B758(void *arg0);
#pragma cplusplus on
extern "C" void fn_8002B89C(void *arg0, void *arg1);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8002BAFC(void *arg0, s32 arg1);


extern "C" void fn_8002BD44(void *arg0, void *arg1);
#pragma cplusplus on
#pragma cplusplus reset


extern "C" void fn_8002BEFC(void *arg0, void *arg1);
#pragma cplusplus on
#pragma opt_propagation off
#pragma opt_propagation reset
#pragma cplusplus reset
#pragma use_lmw_stmw on
#pragma global_optimizer off
#pragma peephole off
extern "C" void fn_8002C034(void *arg0, void *arg1);
#pragma optimization_level 1
#pragma optimization_level reset
#pragma peephole reset
#pragma global_optimizer reset
#pragma cplusplus reset

extern "C" void fn_8002C194(void *arg0, s8 arg1);


extern "C" void fn_8002C3D8(void *arg0, void *arg1);
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" void fn_8002C47C(void *arg0, s32 arg1);
#pragma optimization_level 3
extern "C" void fn_8002C530(void *arg0, s32 arg1);
#pragma optimization_level reset
extern "C" void fn_8002C618(void *arg0, s8 arg1, s8 arg2);


extern "C" void fn_8002C6F4(void *obj,s32 arg1,s32 arg2);
#pragma cplusplus on
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma cplusplus reset

void fn_8002C8E0(void *, s8, s8);


void fn_8002C940(void *arg0, void *arg1);


void fn_8002C9A0(void *arg0, void *arg1);


void fn_8002CB50(void *arg0, void *arg1);
#pragma opt_strength_reduction off
void fn_8002CBDC(void *unused, s32 x, s32 y);
#pragma opt_strength_reduction reset
void fn_8002CC64(void *arg0, void *arg1);


void fn_8002CCF0(void *arg0, void *arg1);


void fn_8002CD70(void *arg0, void *arg1);


void fn_8002CDCC(void *arg0, void *arg1);


void fn_8002CE5C(void *arg0, void *arg1);


void fn_8002CEE0(void *arg0, void *arg1);


void fn_8002CF50(void *arg0, void *arg1);


void fn_8002CFB0(void *arg0, void *arg1);


void fn_8002D044(void *arg0, s32 arg1, s32 arg2);


void fn_8002D0FC(void *arg0, void *arg1);


void fn_8002D15C(void *arg0, void *arg1);


void fn_8002D1F0(void *arg0, void *arg1);


void fn_8002D24C(void *arg0, void *arg1);
#pragma global_optimizer off
void fn_8002D2B4(void *arg0, void *arg1);
#pragma global_optimizer on
void fn_8002D33C(void *arg0, s8 arg1, s8 arg2);


void fn_8002D398(void);


void fn_8002D39C(void);
#pragma optimization_level 3
void fn_8002D3A0(void *arg0);
#pragma optimization_level reset
void fn_8002D420(s32 arg0);


void fn_8002D44C(void);


s32 fn_800C52C8(void);
void fn_800C50FC(void *, s32, void *);
void fn_800C469C(void *);
void fn_80016498(void);
void fn_80015D54(void);
void fn_8002D46C(void);
#pragma global_optimizer off
void fn_8002D4B8(void);
#pragma global_optimizer off
void fn_8002D548(void);
#pragma global_optimizer reset
/* Create E_BMapMain (+BGM ctrl), load map and save, then place the camera and refresh units. */
void fn_8002D648(void *parent);


void fn_8002D72C(void *arg0);


extern u16 lbl_80284E78[216];
void fn_8002D780(s32 arg0);


void fn_8002D7BC(s32 arg0);


void fn_8002D82C(void);


/* Clear the process callback once none of the battle FX name slots are active. */
void fn_8002D854(s32 proc);


/* Clear the process function if any of the six named battle FX slots is active. */
void fn_8002D940(s32 proc);
#pragma optimization_level 1
#pragma cplusplus on
extern "C" void fn_8002DA30(void);
#pragma cplusplus reset
#pragma optimization_level reset

void fn_8002DEB4(s32 arg0);


void fn_8002DF54(void);


void fn_8002DF8C(void);


void fn_8002E0D0(void);


void fn_8002E408(s32 arg0);


void fn_8002E444(void);


void fn_8002E510(void);


void fn_8002E5B4(s32 arg0);


void fn_8002E648(void);


/* Start the computer-player phase process for the current allegiance, if that side's phase slot is active. */
void fn_8002E670(s32 parent);


void fn_8002E738(s32 arg0);


void fn_8002E780(void);


void fn_8002E880(void);


void fn_8002E93C(void);


s32 fn_8002EA74(void);


void fn_8002EA7C(s32 *frame, s32 *outY, s32 *outX, s32 *outAlpha);
#pragma cplusplus on
extern "C" void *fn_8002EB54(void *arg0, u32 arg1);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8002EEA8(void *arg0);
#pragma cplusplus reset
#pragma cplusplus on
extern "C" void fn_8002EEDC(void *arg0);


extern "C" void fn_8002EF10(u8 *self);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset

void fn_8002F0B0(void);
#pragma cplusplus on
extern "C" void fn_8002F0D0(void *arg0, void *arg1);
#pragma cplusplus reset

s32 fn_8002F468(void);


s32 fn_8002F480(void *arg0, void *arg1);


void fn_8002F4EC(void *arg0, void *arg1);
#pragma optimization_level 3
void fn_8002F564(void);
#pragma optimization_level reset
void fn_8002F61C(void *arg0);


void *fn_8002F62C(s32 *arg0);


void *fn_8002F658(s32 *arg0, s32 arg1);


void *fn_8002F680(s32 *arg0, s8 arg1, s8 arg2);


void fn_8002F6E8(void *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);


void fn_8002F728(void *arg0);
#pragma dont_inline on
u32 fn_8002F740(void *arg0);
#pragma dont_inline reset

void fn_8002F76C(void);


void fn_8002F770(void);


void fn_8002F774(void);


void *fn_8002F778(void);


void fn_8002F788(s32 arg0);


void fn_8002F82C(s32 arg0);


void fn_8002F8DC(void);


void fn_8002FA54(void);


/* Confirm cursor tile if it is marked in the range map (A), or cancel (B). */
void fn_8002FAB0(void *proc);


void fn_8002FBA8(s32 arg0);
#pragma dont_inline on
#pragma readonly_strings on
#pragma pool_strings on
#pragma use_lmw_stmw on
void fn_8002FC64(u32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 * fn_8018D900(u8);
    void fn_8005C8B4(void *);
    u8 fn_8005BA10(void *);
    void fn_8006EEFC(void *, void *);
    void fn_8006EDA0(void *);
    s64 OSGetTime(void);
    f32 fn_800067BC(s32, f32, f32, f32, f32);
    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009B8C(s32);
    void fn_8000A248(void);
    void fn_80009F90(void*, s32, u16);
    void fn_80007898(s32);
    void fn_80007838(f32, f32, f32, f32);
    void fn_80007818(f32, f32, f32, f32);
    void fn_800072B0(void *, void *, void *, void *);
    void fn_800075D8(void);
    void fn_80007884(void);
    void fn_80009C0C(f32);
    void fn_8000A174(s32, s32);
    void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
    s32 fn_801A44AC(void *, s32);
    u8 *fn_800A8A88(void *);
    s32 fn_80010B78(u8 *, s32, f32);
    u8 *fn_8001D2C8(void *);
    void *fn_8006EDD8(void *, s32);
    void fn_80007668(u32 *);
    void fn_8005AABC(void *, s32, s32, s32, s32);
    f64 cos(f32);
    f64 sin(f64);

    extern u8 lbl_80330708[];
    extern u8 lbl_80330EAC[];
    extern u8 lbl_802695F0[];
    extern u8 lbl_802F0308[];
    extern s16 lbl_802695E0[];
    extern f32 lbl_80367270;
    extern u8 lbl_80367274;
    extern f32 lbl_80368E28;
    extern f32 lbl_80368E10;

    s16 rectData[2][4];
    u32 color;
    void *slot;
    u32 bgColors0, bgColors1, bgColors2, bgColors3;
    u32 indicatorColors0, indicatorColors1, indicatorColors2, indicatorColors3;
    u32 indicator2Colors0, indicator2Colors1, indicator2Colors2, indicator2Colors3;
    u32 altColors0, altColors1, altColors2, altColors3;
    u32 arrowColor1, arrowColor2, arrowColor3, arrowColor4;
    u32 arrowColor5, arrowColor6, arrowColor7, arrowColor8;
    u8 *battle;
    u32 *rectSrc;
    u32 t;
    f32 shift;
    f32 arrowX;
    f32 arrowY;
    f32 iconW;
    f32 iconH;
    u8 *nameA;
    u8 *nameB;
    u16 *meta;
    u8 *ptr;
    s32 len;
    f32 lenf;
    s32 value;
    s32 icon;
    f32 dx;
    f32 dy;
    u8 *opt;
    void *tex;

    color = *fn_8018D900(1);
    battle = lbl_80330EAC;
    opt = lbl_80330708;
    if (arg0 == 0) {
        return;
    }
    if ((u32)((opt[0x9D] >> 6) & 3) == 2) {
        return;
    }
    fn_8005C8B4("window/btl_mae.cms");
    if (!fn_8005BA10("window/btl_mae.cms")) {
        return;
    }
    fn_8006EEFC(&slot, "window/btl_mae.cms");

    t = (u32)(CALM_TIME() / ((*(volatile u32 *)0x800000F8 >> 2) / 1000)) % 500;
    if (t <= 200) {
        shift = fn_800067BC(4, (0.0f), (5.0f), (f32)t, (200.0f));
    } else {
        shift = fn_800067BC(4, (5.0f), (0.0f), (f32)(t - 200), (300.0f));
    }
    shift -= (2.0f);
    fn_8000A258();
    fn_80009D74((f32)(arg1 + 0x20), (f32)(arg2 + 0x4C), (100.0f), (1.0f));
    fn_80009B8C(arg3 & 0xFF);
    fn_8000A248();
    if (((opt[0x9D] >> 6) & 3) == 0) {
        fn_8000A258();
        fn_80009F90(slot, 1, 0x11);
        fn_8000A248();
        fn_80007898(1);
        fn_80007838((0.0f), (0.0f), (0.0f), (0.0f));
        fn_80007818((168.0f), (272.0f), (168.0f), (272.0f));
        bgColors0 = bgColors1 = bgColors2 = bgColors3 = color;
        fn_800072B0(&bgColors0, &bgColors1, &bgColors2, &bgColors3);
        fn_800075D8();
        fn_80007884();
        fn_8000A258();
        fn_80009C0C((-1.0f));
        fn_8000A174(0, 0x15);
        fn_8000A248();

        fn_8001003C(0x76, 0x4B, 1, 1, 0, (1.0f), (0.0f), "%3d", *(s8 *)(battle + 0x1A8));
        value = *(s16 *)(battle + 0x298) - *(s16 *)(battle + 0x57A);
        value &= ~(value >> 31);
        fn_8001003C(0x76, 0x69, 1, 1, 0, (1.0f), (0.0f), "%3d", value);
        fn_8001003C(0x76, 0x87, 1, 1, 0, (1.0f), (0.0f), "%3d", *(s16 *)(battle + 0x2A2));
        fn_8001003C(0x76, 0xA5, 1, 1, 0, (1.0f), (0.0f), "%3d", *(s16 *)(battle + 0x2A8));
        fn_8001003C(0xC, 0x4B, 1, 0, 0, (1.0f), (0.0f), "%3d", *(s8 *)(battle + 0x488));
        if (fn_801A44AC(lbl_80330EAC, 1) != 0) {
            value = *(s16 *)(battle + 0x578) - *(s16 *)(battle + 0x29A);
            value &= ~(value >> 31);
        fn_8001003C(0xC, 0x69, 1, 1, 0, (1.0f), (0.0f), "%3d", value);
        fn_8001003C(0xC, 0x87, 1, 1, 0, (1.0f), (0.0f), "%3d", *(s16 *)(battle + 0x582));
        fn_8001003C(0xC, 0xA5, 1, 1, 0, (1.0f), (0.0f), "%3d", *(s16 *)(battle + 0x588));
        } else {
            fn_8001003C(0xC, 0x69, 1, 1, 0, (1.0f), (0.0f), "\x81\x7C\x81\x7C");
            fn_8001003C(0xC, 0x87, 1, 1, 0, (1.0f), (0.0f), "\x81\x7C\x81\x7C");
            fn_8001003C(0xC, 0xA5, 1, 1, 0, (1.0f), (0.0f), "\x81\x7C\x81\x7C");
        }
        lenf = fn_80010B78(fn_800A8A88(*(void **)(battle + 0x188)), -1, (1.0f));
        fn_8001003C((s16)((84.0f) - (0.5f) * lenf), 0xA, 1, 1, 0, (1.0f), (0.0f), (const char *)(fn_800A8A88(*(void **)(battle + 0x188))));
        lenf = fn_80010B78(fn_800A8A88(*(void **)(battle + 0x468)), -1, (1.0f));
        fn_8001003C((s16)((84.0f) - (0.5f) * lenf), 0xCE, 1, 1, 0, (1.0f), (0.0f), (const char *)(fn_800A8A88(*(void **)(battle + 0x468))));

        nameA = fn_8001D2C8(battle + 0x28C);
        nameB = fn_8001D2C8(battle + 0x56C);
        if (*(void **)(battle + 0x28C) != 0) {
            fn_8001003C(0x22, 0x24, 1, 1, 0, (1.0f), (0.0f), "%s", nameA);
        }
        if (*(void **)(battle + 0x56C) != 0) {
            fn_8001003C(0x22, 0xE8, 1, 1, 0, (1.0f), (0.0f), "%s", nameB);
        }

        if (*(s16 *)(battle + 0x2C4) > 0) {
            len = fn_80010B78(nameA, -1, (1.0f));
            arrowX = (f32)(len + 0x28);
            tex = slot;
            ptr = (u8 *)fn_8006EDD8(tex, 3);
            meta = *(u16 **)ptr;
            iconW = (f32)meta[1];
            iconH = (f32)meta[0];
            fn_8000A258();
            fn_80009F90(tex, 3, 0x11);
            fn_8000A248();
            fn_80007898(1);
            arrowY = (40.0f) - shift + iconH;
            fn_80007838(arrowX, arrowY - iconH * lbl_80368E28, (0.0f), (0.0f));
            fn_80007818(arrowX + iconW * lbl_80368E28, arrowY, iconW, iconH);
            arrowColor1 = *fn_8018D900(1);
            fn_80007668(&arrowColor1);
            fn_80007884();
        }

        if (*(s16 *)(battle + 0x2C4) < 0) {
            len = fn_80010B78(nameA, -1, (1.0f));
            arrowX = (f32)(len + 0x28);
            arrowY = (40.0f) + shift;
            tex = slot;
            ptr = (u8 *)fn_8006EDD8(tex, 4);
            meta = *(u16 **)ptr;
            iconW = (f32)meta[1];
            iconH = (f32)meta[0];
            fn_8000A258();
            fn_80009F90(tex, 4, 0x11);
            fn_8000A248();
            fn_80007898(1);
            fn_80007838(arrowX, arrowY, (0.0f), (0.0f));
            fn_80007818(arrowX + iconW * lbl_80368E28, arrowY + iconH * lbl_80368E28, iconW, iconH);
            arrowColor2 = *fn_8018D900(1);
            fn_80007668(&arrowColor2);
            fn_80007884();
        }

        if (*(s16 *)(battle + 0x5A4) > 0) {
            len = fn_80010B78(nameB, -1, (1.0f));
            arrowX = (f32)(len + 0x28);
            tex = slot;
            ptr = (u8 *)fn_8006EDD8(tex, 3);
            meta = *(u16 **)ptr;
            iconW = (f32)meta[1];
            iconH = (f32)meta[0];
            fn_8000A258();
            fn_80009F90(tex, 3, 0x11);
            fn_8000A248();
            fn_80007898(1);
            arrowY = (236.0f) - shift + iconH;
            fn_80007838(arrowX, arrowY - iconH * lbl_80368E28, (0.0f), (0.0f));
            fn_80007818(arrowX + iconW * lbl_80368E28, arrowY, iconW, iconH);
            arrowColor3 = *fn_8018D900(1);
            fn_80007668(&arrowColor3);
            fn_80007884();
        }

        if (*(s16 *)(battle + 0x5A4) < 0) {
            len = fn_80010B78(nameB, -1, (1.0f));
            arrowX = (f32)(len + 0x28);
            arrowY = (236.0f) + shift;
            tex = slot;
            ptr = (u8 *)fn_8006EDD8(tex, 4);
            meta = *(u16 **)ptr;
            iconW = (f32)meta[1];
            iconH = (f32)meta[0];
            fn_8000A258();
            fn_80009F90(tex, 4, 0x11);
            fn_8000A248();
            fn_80007898(1);
            fn_80007838(arrowX, arrowY, (0.0f), (0.0f));
            fn_80007818(arrowX + iconW * lbl_80368E28, arrowY + iconH * lbl_80368E28, iconW, iconH);
            arrowColor4 = *fn_8018D900(1);
            fn_80007668(&arrowColor4);
            fn_80007884();
        }

        if (*(void **)(battle + 0x28C) != 0) {
            icon = 0;
            if (battle[0x296] != 0 && fn_801A44AC(lbl_80330EAC, 0) >= 1) {
                icon = 1;
            }
            ptr = *(u8 **)(battle + 0x28C);
            fn_8005AABC(lbl_802F0308, 0xA, 0x26, (u8)(ptr != 0 ? ptr[0x15] : 0) + 0x61, icon);
        }
        if (*(void **)(battle + 0x56C) != 0) {
            icon = 0;
            if (battle[0x576] != 0 && fn_801A44AC(lbl_80330EAC, 1) >= 1) {
                icon = 1;
            }
            ptr = *(u8 **)(battle + 0x56C);
            fn_8005AABC(lbl_802F0308, 0xA, 0xEB, (u8)(ptr != 0 ? ptr[0x15] : 0) + 0x61, icon);
        }

            if ((s8)lbl_80367274 == 0) {
                lbl_80367270 = (0.0f);
                lbl_80367274 = 1;
            }
            rectSrc = (u32 *)lbl_802695E0;
            ((u32 *)rectData)[0] = rectSrc[0];
            ((u32 *)rectData)[1] = rectSrc[1];
            ((u32 *)rectData)[2] = rectSrc[2];
            ((u32 *)rectData)[3] = rectSrc[3];
            ptr = (u8 *)fn_8018D900(1);
            ((u8 *)&color)[0] = ptr[0];
            ((u8 *)&color)[1] = ptr[1];
            ((u8 *)&color)[2] = ptr[2];
            ((u8 *)&color)[3] = ptr[3];
            lbl_80367270 += (0.075f);
            if (lbl_80367270 >= (6.283184f)) {
                lbl_80367270 -= (6.283184f);
            }
            dx = (-10.0f) * (f32)cos(lbl_80367270);
            dy = (-10.0f) * (f32)sin((f64)lbl_80367270);
            fn_8000A258();
            fn_80009C0C((-1.0f));
            fn_80009F90(slot, 2, 0x11);
            fn_8000A248();
            /* Animated indicator for side 0. */
            icon = -1;
            if (fn_801A44AC(lbl_80330EAC, 0) == 2) {
                icon = 0;
            }
            if (fn_801A44AC(lbl_80330EAC, 0) == 4) {
                icon = 1;
            }
            if (icon == 0 || icon == 1) {
                fn_80007898(1);
                fn_80007838((149.0f) + dx, (108.0f) + dy - lbl_80368E10, (f32)rectData[icon][0], (f32)rectData[icon][1]);
                fn_80007818((186.0f) + dx, (133.0f) + dy + lbl_80368E10, (f32)rectData[icon][2], (f32)rectData[icon][3]);
                indicatorColors0 = indicatorColors1 = indicatorColors2 = indicatorColors3 = color;
                fn_800072B0(&indicatorColors0, &indicatorColors1, &indicatorColors2, &indicatorColors3);
                fn_800075D8();
                fn_80007884();
            }
            /* Animated indicator for side 1. */
            icon = -1;
            if (fn_801A44AC(lbl_80330EAC, 1) == 2) {
                icon = 0;
            }
            if (fn_801A44AC(lbl_80330EAC, 1) == 4) {
                icon = 1;
            }
            if (icon == 0 || icon == 1) {
                fn_80007898(1);
                fn_80007838((44.0f) + dx, (108.0f) + dy - lbl_80368E10, (f32)rectData[icon][0], (f32)rectData[icon][1]);
                fn_80007818((81.0f) + dx, (133.0f) + dy + lbl_80368E10, (f32)rectData[icon][2], (f32)rectData[icon][3]);
                indicator2Colors0 = indicator2Colors1 = indicator2Colors2 = indicator2Colors3 = color;
                fn_800072B0(&indicator2Colors0, &indicator2Colors1, &indicator2Colors2, &indicator2Colors3);
                fn_800075D8();
                fn_80007884();
            }
    } else {
        fn_8000A258();
        fn_80009F90(slot, 0, 0x11);
        fn_8000A248();
        fn_80007898(3);
        fn_80007838((0.0f), (0.0f), (0.0f), (0.0f));
        fn_80007818((168.0f), (328.0f), (168.0f), (328.0f));
        altColors0 = altColors1 = altColors2 = altColors3 = color;
        fn_800072B0(&altColors0, &altColors1, &altColors2, &altColors3);
        fn_800075D8();
        fn_80007884();
        fn_8000A258();
        fn_80009C0C((-1.0f));
        fn_8000A174(0, 0x15);
        fn_8000A248();
        fn_8001003C(0x76, 0x4B, 1, 1, 0, (1.0f), (0.0f), "%3d", *(s8 *)(battle + 0x1A8));
        fn_8001003C(0x76, 0x69, 1, 1, 0, (1.0f), (0.0f), "%3d", *(s16 *)(battle + 0x298));
        fn_8001003C(0x76, 0x87, 1, 1, 0, (1.0f), (0.0f), "%3d", *(s16 *)(battle + 0x29A));
        fn_8001003C(0x76, 0xA5, 1, 1, 0, (1.0f), (0.0f), "%3d", *(s16 *)(battle + 0x2A2));
        fn_8001003C(0x76, 0xC3, 1, 1, 0, (1.0f), (0.0f), "%3d", *(s16 *)(battle + 0x2A8));
        fn_8001003C(0x76, 0xE1, 1, 1, 0, (1.0f), (0.0f), "%3d", *(s16 *)(battle + 0x29C));
        fn_8001003C(0xC, 0x4B, 1, 1, 0, (1.0f), (0.0f), "%3d", *(s8 *)(battle + 0x488));
        fn_8001003C(0xC, 0x87, 1, 1, 0, (1.0f), (0.0f), "%3d", *(s16 *)(battle + 0x57A));
        fn_8001003C(0xC, 0xE1, 1, 1, 0, (1.0f), (0.0f), "%3d", *(s16 *)(battle + 0x57C));
        if (fn_801A44AC(lbl_80330EAC, 1) != 0) {
            fn_8001003C(0xC, 0x69, 1, 1, 0, (1.0f), (0.0f), "%3d", *(s16 *)(battle + 0x578));
            fn_8001003C(0xC, 0xA5, 1, 1, 0, (1.0f), (0.0f), "%3d", *(s16 *)(battle + 0x582));
            fn_8001003C(0xC, 0xC3, 1, 1, 0, (1.0f), (0.0f), "%3d", *(s16 *)(battle + 0x588));
        } else {
            fn_8001003C(0xC, 0x69, 1, 1, 0, (1.0f), (0.0f), "\x81\x7C\x81\x7C");
            fn_8001003C(0xC, 0xA5, 1, 1, 0, (1.0f), (0.0f), "\x81\x7C\x81\x7C");
            fn_8001003C(0xC, 0xC3, 1, 1, 0, (1.0f), (0.0f), "\x81\x7C\x81\x7C");
        }
        lenf = fn_80010B78(fn_800A8A88(*(void **)(battle + 0x188)), -1, (1.0f));
        fn_8001003C((s16)((84.0f) - (0.5f) * lenf), 0xA, 1, 1, 0, (1.0f), (0.0f), (const char *)(fn_800A8A88(*(void **)(battle + 0x188))));
        lenf = fn_80010B78(fn_800A8A88(*(void **)(battle + 0x468)), -1, (1.0f));
        fn_8001003C((s16)((84.0f) - (0.5f) * lenf), 0x106, 1, 1, 0, (1.0f), (0.0f), (const char *)(fn_800A8A88(*(void **)(battle + 0x468))));

        nameA = fn_8001D2C8(battle + 0x28C);
        nameB = fn_8001D2C8(battle + 0x56C);
        if (*(void **)(battle + 0x28C) != 0) {
            fn_8001003C(0x22, 0x24, 1, 1, 0, (1.0f), (0.0f), "%s", nameA);
        }
        if (*(void **)(battle + 0x56C) != 0) {
            fn_8001003C(0x22, 0x120, 1, 1, 0, (1.0f), (0.0f), "%s", nameB);
        }

        if (*(s16 *)(battle + 0x2C4) > 0) {
            arrowX = (f32)((fn_80010B78(nameA, -1, (1.0f))) + 0x28);
            tex = slot;
            ptr = (u8 *)fn_8006EDD8(tex, 3);
            meta = *(u16 **)ptr;
            iconW = (f32)meta[1];
            iconH = (f32)meta[0];
            fn_8000A258();
            fn_80009F90(tex, 3, 0x11);
            fn_8000A248();
            fn_80007898(1);
            arrowY = (40.0f) - shift + iconH;
            fn_80007838(arrowX, arrowY - iconH * lbl_80368E28, (0.0f), (0.0f));
            fn_80007818(arrowX + iconW * lbl_80368E28, arrowY, iconW, iconH);
            arrowColor5 = *fn_8018D900(1);
            fn_80007668(&arrowColor5);
            fn_80007884();
        }

        if (*(s16 *)(battle + 0x2C4) < 0) {
            arrowX = (f32)((fn_80010B78(nameA, -1, (1.0f))) + 0x28);
            arrowY = (40.0f) + shift;
            tex = slot;
            ptr = (u8 *)fn_8006EDD8(tex, 4);
            meta = *(u16 **)ptr;
            iconW = (f32)meta[1];
            iconH = (f32)meta[0];
            fn_8000A258();
            fn_80009F90(tex, 4, 0x11);
            fn_8000A248();
            fn_80007898(1);
            fn_80007838(arrowX, arrowY, (0.0f), (0.0f));
            fn_80007818(arrowX + iconW * lbl_80368E28, arrowY + iconH * lbl_80368E28, iconW, iconH);
            arrowColor6 = *fn_8018D900(1);
            fn_80007668(&arrowColor6);
            fn_80007884();
        }

        if (*(s16 *)(battle + 0x5A4) > 0) {
            arrowX = (f32)((fn_80010B78(nameB, -1, (1.0f))) + 0x28);
            tex = slot;
            ptr = (u8 *)fn_8006EDD8(tex, 3);
            meta = *(u16 **)ptr;
            iconW = (f32)meta[1];
            iconH = (f32)meta[0];
            fn_8000A258();
            fn_80009F90(tex, 3, 0x11);
            fn_8000A248();
            fn_80007898(1);
            arrowY = (292.0f) - shift + iconH;
            fn_80007838(arrowX, arrowY - iconH * lbl_80368E28, (0.0f), (0.0f));
            fn_80007818(arrowX + iconW * lbl_80368E28, arrowY, iconW, iconH);
            arrowColor7 = *fn_8018D900(1);
            fn_80007668(&arrowColor7);
            fn_80007884();
        }

        if (*(s16 *)(battle + 0x5A4) < 0) {
            arrowX = (f32)((fn_80010B78(nameB, -1, (1.0f))) + 0x28);
            arrowY = (292.0f) + shift;
            tex = slot;
            ptr = (u8 *)fn_8006EDD8(tex, 4);
            meta = *(u16 **)ptr;
            iconW = (f32)meta[1];
            iconH = (f32)meta[0];
            fn_8000A258();
            fn_80009F90(tex, 4, 0x11);
            fn_8000A248();
            fn_80007898(1);
            fn_80007838(arrowX, arrowY, (0.0f), (0.0f));
            fn_80007818(arrowX + iconW * lbl_80368E28, arrowY + iconH * lbl_80368E28, iconW, iconH);
            arrowColor8 = *fn_8018D900(1);
            fn_80007668(&arrowColor8);
            fn_80007884();
        }

        if (*(void **)(battle + 0x28C) != 0) {
            icon = 0;
            if (battle[0x296] != 0 && fn_801A44AC(lbl_80330EAC, 0) >= 1) {
                icon = 1;
            }
            ptr = *(u8 **)(battle + 0x28C);
            fn_8005AABC(lbl_802F0308, 0xA, 0x26, (u8)(ptr != 0 ? ptr[0x15] : 0) + 0x61, icon);
        }
        if (*(void **)(battle + 0x56C) != 0) {
            icon = 0;
            if (battle[0x576] != 0 && fn_801A44AC(lbl_80330EAC, 1) >= 1) {
                icon = 1;
            }
            ptr = *(u8 **)(battle + 0x56C);
            fn_8005AABC(lbl_802F0308, 0xA, 0x123, (u8)(ptr != 0 ? ptr[0x15] : 0) + 0x61, icon);
        }

    }
    fn_8000A258();
    fn_80009B8C(0xFF);
    fn_8000A248();
    fn_8006EDA0(&slot);
}
#pragma use_lmw_stmw reset
#pragma pool_strings reset
#pragma readonly_strings reset
  #pragma dont_inline reset
  
  void fn_80031508(s32 arg0);


void fn_80031550(s32 arg0);


void fn_80031598(s32 arg0);


void fn_800315F8(void);


/* Confirm cursor tile if reachable in the move-cost map (A), or cancel (B). */
void fn_80031668(void *proc);


void fn_80031748(s32 arg0);


void fn_800317D4(s32 arg0);


void fn_8003182C(s32 arg0);


void fn_800318A8(s32 arg0);


void fn_800318F0(s32 arg0);


void fn_8003196C(s32 arg0);


void fn_800319E8(s32 arg0);


void fn_80031A70(s32 arg0);


void fn_80031AEC(s32 arg0);


void fn_80031B78(s32 arg0);


void fn_80031BD0(s32 arg0);


void fn_80031C18(s32 arg0);


void fn_80031CA0(s32 arg0);


/* Build heal staff targets, store heal amount (item + Mag), open heal info select. */
void fn_80031D28(s32 parent);


void fn_80031DF8(s32 arg0);


void fn_80031E74(s32 arg0);


void fn_80031EE4(s32 arg0);


void fn_80031F6C(s32 arg0);


void fn_80031FF8(s32 arg0);


void fn_80032084(void *win, void *slot);
#pragma cplusplus on
#pragma cplusplus reset


void fn_80032220(void *win, void *slot);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus on
extern "C" void fn_8000A258(void);
extern "C" void fn_8000A248(void);
extern "C" void fn_80009D74(f32, f32, f32, f32);
extern "C" void fn_80009B8C(u8);
extern "C" void fn_80090990(void *);
extern "C" void fn_800323BC(void *win, void *slot);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80090AA4(s32, s32);
extern "C" void fn_80032488(void *win, void *slot);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80090C50(s32);
extern "C" void fn_800900F4(s32);
extern "C" void fn_8008BD90(s32, s32, s32);
extern "C" void fn_80009C0C(f32);
extern "C" void fn_80032564(void *win, void *slot);
#pragma cplusplus on
extern "C" void fn_800326B4(void *win, void *slot);
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8003284C(void *win, void *slot);
#pragma cplusplus on
extern "C" void fn_8003297C(void *win, void *slot);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80032A74(void *win, void *slot);
#pragma cplusplus reset

#pragma cplusplus reset
void *fn_80032B4C(void);


s32 fn_80032B5C(void *arg0, void *arg1);
#pragma cplusplus on
extern "C" void fn_80090688(void *, s32, s32);
/* Draw unit-info HP/staff panel for the slot unit (weapon type 7). */
extern "C" void fn_80032B90(void *win, void *slot);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_800907B8(void *);
extern "C" void fn_80032C80(void *win, void *slot);
#pragma cplusplus reset
void *fn_80032D4C(void);


void *fn_80032D5C(void);
#pragma cplusplus on
extern "C" void fn_80032DB4(void *arg0, void *arg1);


extern "C" void fn_80032E3C(void *arg0, void *arg1);
#pragma global_optimizer off
#pragma global_optimizer reset
#pragma cplusplus reset
void fn_80032F50(void);


s32 fn_80032F7C(s32 arg0, void *arg1);


void fn_80033024(void);


M2C_UNK *fn_80033044(void);
#include "common.h"

extern u16 lbl_80284E00[8];
extern u16 lbl_80284E20[8];
extern u32 lbl_802EF4E0[502];
extern u8 lbl_802CA518[151280];
extern u8 lbl_802B14E4[101760];
extern u32 lbl_8032BB58; // size: 0x204

#include "common.h"
#include "global.h"

extern u16* lbl_80269210;
extern s32* lbl_80330708;
