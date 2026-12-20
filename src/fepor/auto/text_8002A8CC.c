// Segment 0x8002a8cc-0x8002ae6c of fepor unit text_8002A784 (tools/carve.py).
// Segment 0x8002a784-0x8002ae6c of fepor unit text_8002887C (tools/carve.py).
/* Functions from 0x8002887C to 0x80033080, found by decomp-toolkit. */
#include "common.h"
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

#pragma cplusplus on
extern "C" void fn_80029E4C(void *arg0);
#pragma cplusplus on
extern "C" void fn_8002A084(void *arg0);
#pragma cplusplus reset
extern "C" void fn_8002A2BC(void *arg0);


extern "C" void fn_8002A4F4(struct Unit* unit);
#pragma cplusplus on
extern "C" void fn_8001EDA0(void *);
extern "C" void fn_8002F728(void *);
extern "C" void fn_8002A63C(void *arg0);
#pragma cplusplus on
extern "C" void fn_8002A784(void *unit, u8 *arg1);


/* fn_8002A8CC, fn_8002AA34, fn_8002AB9C, fn_8002AD04: walk the map grid and pass every unit
   within range to a visitor (vtable set by the inlined constructor chain).
   Written as plain C++ with the default optimiser settings. */
struct Unit_8002AA34;
struct Visitor_8002AA34 { virtual void Visit(Unit_8002AA34 *u); };
struct VisPod_8002AA34 { void *vt; u8 *unit; };
struct Map_8002AA34 {
    s32 w, h;
    u8 pad8[5];
    u8 cells[0x14190 - 0xd];
    s16 *dist;
};

static inline Unit_8002AA34 *GetUnit_8002AA34(u8 id) {
    extern u8 lbl_802B14E4[];
    return id ? (Unit_8002AA34 *)&lbl_802B14E4[(id - 1) * 0x280] : 0;
}

static inline void ForEachInRange_8002AA34(Map_8002AA34 *m, s8 range, Visitor_8002AA34 *v) {
    s8 y, x;
    for (y = 0; y < m->h; y++) {
        for (x = 0; x < m->w; x++) {
            if (m->dist[y * 64 + x] >= range) {
                u8 id = m->cells[y * 64 + x];
                if (id) v->Visit(GetUnit_8002AA34(id));
            }
        }
    }
}
#pragma use_lmw_stmw on
#pragma global_optimizer on
extern "C" void fn_8002A8CC(void *arg0, u8 *item) {
    extern u8 lbl_80284E20[], lbl_80284DA0[], lbl_80284D90[], lbl_802EF4E0[], lbl_802CA518[];
    void fn_8002F728(void *);
    void fn_80022FD8(void *, s32);
    s32 fn_8001DD54(void *, void *);
    void fn_8002011C(void *, s32, s32, s32, s32);
    VisPod_8002AA34 v;
    v.vt = lbl_80284E20;
    v.vt = lbl_80284DA0;
    v.unit = (u8 *)arg0;
    v.vt = lbl_80284D90;
    fn_8002F728(lbl_802EF4E0);
    fn_80022FD8(lbl_802CA518, 6);
    {
        u8 r = item[0x1d];
        u8 y = v.unit[0x19f];
        u8 x = v.unit[0x19e];
        fn_8002011C(lbl_802CA518, x, y, r, fn_8001DD54(item, v.unit));
    }
    ForEachInRange_8002AA34((Map_8002AA34 *)lbl_802CA518, item[0x1d], (Visitor_8002AA34 *)&v);
}
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
#pragma global_optimizer off
#pragma global_optimizer on
extern "C" void fn_8002AA34(void *arg0, u8 *item) {
    extern u8 lbl_80284E20[], lbl_80284DA0[], lbl_80284D80[], lbl_802EF4E0[], lbl_802CA518[];
    void fn_8002F728(void *);
    void fn_80022FD8(void *, s32);
    s32 fn_8001DD54(void *, void *);
    void fn_8002011C(void *, s32, s32, s32, s32);
    VisPod_8002AA34 v;
    v.vt = lbl_80284E20;
    v.vt = lbl_80284DA0;
    v.unit = (u8 *)arg0;
    v.vt = lbl_80284D80;
    fn_8002F728(lbl_802EF4E0);
    fn_80022FD8(lbl_802CA518, 6);
    {
        u8 r = item[0x1d];
        u8 y = v.unit[0x19f];
        u8 x = v.unit[0x19e];
        fn_8002011C(lbl_802CA518, x, y, r, fn_8001DD54(item, v.unit));
    }
    ForEachInRange_8002AA34((Map_8002AA34 *)lbl_802CA518, item[0x1d], (Visitor_8002AA34 *)&v);
}

extern "C" void fn_8002AB9C(void *arg0, u8 *item) {
    extern u8 lbl_80284E20[], lbl_80284DA0[], lbl_80284D70[], lbl_802EF4E0[], lbl_802CA518[];
    void fn_8002F728(void *);
    void fn_80022FD8(void *, s32);
    s32 fn_8001DD54(void *, void *);
    void fn_8002011C(void *, s32, s32, s32, s32);
    VisPod_8002AA34 v;
    v.vt = lbl_80284E20;
    v.vt = lbl_80284DA0;
    v.unit = (u8 *)arg0;
    v.vt = lbl_80284D70;
    fn_8002F728(lbl_802EF4E0);
    fn_80022FD8(lbl_802CA518, 6);
    {
        u8 r = item[0x1d];
        u8 y = v.unit[0x19f];
        u8 x = v.unit[0x19e];
        fn_8002011C(lbl_802CA518, x, y, r, fn_8001DD54(item, v.unit));
    }
    ForEachInRange_8002AA34((Map_8002AA34 *)lbl_802CA518, item[0x1d], (Visitor_8002AA34 *)&v);
}

#pragma global_optimizer reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma global_optimizer off
#pragma global_optimizer on
extern "C" void fn_8002AD04(void *arg0, u8 *item) {
    extern u8 lbl_80284E20[], lbl_80284DA0[], lbl_80284D60[], lbl_802EF4E0[], lbl_802CA518[];
    void fn_8002F728(void *);
    void fn_80022FD8(void *, s32);
    s32 fn_8001DD54(void *, void *);
    void fn_8002011C(void *, s32, s32, s32, s32);
    VisPod_8002AA34 v;
    v.vt = lbl_80284E20;
    v.vt = lbl_80284DA0;
    v.unit = (u8 *)arg0;
    v.vt = lbl_80284D60;
    fn_8002F728(lbl_802EF4E0);
    fn_80022FD8(lbl_802CA518, 6);
    {
        u8 r = item[0x1d];
        u8 y = v.unit[0x19f];
        u8 x = v.unit[0x19e];
        fn_8002011C(lbl_802CA518, x, y, r, fn_8001DD54(item, v.unit));
    }
    ForEachInRange_8002AA34((Map_8002AA34 *)lbl_802CA518, item[0x1d], (Visitor_8002AA34 *)&v);
}

#pragma global_optimizer reset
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
void fn_8002FC64(u32 arg0, s32 arg1, s32 arg2, s32 arg3);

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
