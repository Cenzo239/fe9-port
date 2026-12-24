// Segment 0x8010d384-0x8010ef34 of fepor unit text_8010554C (tools/carve.py).
/* Functions from 0x8010554C to 0x80110128, found by decomp-toolkit. */
#include "common.h"

typedef struct SoundTweenProc {
    u8 pad0[0x18];
    void *parent;
    u8 pad1C[0x14];
    void *target;
    u8 param, mode;
    u8 pad36[2];
    f32 time, duration, start, end;
} SoundTweenProc;

static inline s32 fn_8010EF74_cost(u8 *map, s8 x, s8 y) {
    return (*(s16 **)(map + 0x14190))[x + (y << 6)];
}

static inline u8 fn_8010CF28_check(void *a, void *b) {
    u8 fn_80015610(void *, void *);
    return fn_80015610(a, b) == 1;
}

extern double lbl_8036A128;
extern double lbl_8036A120;
extern f32 lbl_8036A134;
extern f32 lbl_8036A130;

typedef struct AiParam {
    void *p;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    s32 unk8;
    u8 bC[4];
} AiParam;

typedef struct AiBest {
    void *unit;
    s16 y;
    s16 x;
    u8 rank;
} AiBest;

#pragma cplusplus on
struct UnkObject {
    u8 pad[4];
    virtual void v0();
    virtual void v1(s32);
};
#pragma cplusplus off

struct UnkCycler {
    u8 pad0[4];
    u8 unk4;
    u8 unk5;
    u16 unk6;
    u8 pad8[0x14 - 8];
    struct UnkObject *unk14[];
};

struct Arg0 {
    u8 pad0[0x30];
    struct UnkCycler *unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54;
    f32 unk58;
    f32 unk5C;
    u8 unk60;
    u8 unk61;
};

extern u16 lbl_802737A0[];

static inline void *GetUnitIfBitSet(u32 *bits, u8 id) {
    void *fn_80019DF0(u8);
    s32 n = id;

    if (n < 0) {
        return NULL;
    } else {
        u32 *p = bits;

        while (n >= 32) {
            p++;
            n -= 32;
        }
        if (!(*p & (1 << n))) {
            return NULL;
        }
        return fn_80019DF0(id);
    }
}

void fn_8010554C(void);


s32 fn_801055B0(s32 arg0);


void fn_80105624(s32 arg0);


s32 fn_8010568C(s32 arg0, void *key);


s32 fn_80105710(void *arg0);


void *fn_801057BC(void *arg0);


void *fn_80105814(void *arg0);


void *fn_8010586C(void *arg0);


s32 fn_801058C4(void *arg0, void *arg1);
#pragma use_lmw_stmw on


void fn_80105A04(s32 arg0, s32 arg1);


void fn_80105A30(s32 arg0, s32 arg1);


/* Sum Res entry byte 0x1A for every set bit in a status/ability mask (ids 0..0x61). */
s32 fn_80105A5C(s32 *bits);


s32 fn_80105BC0(void *arg0, u8 arg1);


s32 fn_80105C5C(s32 *arg0, u8 arg1);


void fn_80105CEC(s32 *arg0, u8 arg1);


void fn_80105D4C(s32 *arg0, u8 arg1);


/* Set the status bit whose Res entry name matches name (ids 0..0x61). */
void fn_80105DAC(s32 *bits, s32 name);


u8 fn_80105E88(s32 arg0, s32 arg1);
#pragma use_lmw_stmw on
/* Load a dispos file and place units / build move paths; mode selects how entries are applied. */
void fn_80105F0C(void *path, u32 defer, s32 mode);


void fn_80106290(u8 *arg0);
#pragma use_lmw_stmw reset

extern void fn_8002297C(void* arg0);
extern s32 fn_80183AB4(s32 arg0, s8 arg1, s8 arg2, void* arg3);
extern s32 fn_80184264(void* arg0, u16 arg1, void* arg2);
/* Bind move or warp anims for each dispos entry, then refresh the unit map. */
void fn_801065A8(void *proc);


void fn_80106690(void *arg0);


void fn_8010671C(void *arg0);
#pragma use_lmw_stmw on
void fn_80106728(u8 *arg0);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
void fn_801069A0(u8 *arg0);
#pragma optimization_level 3
u8 fn_80106BCC(void *name);
#pragma optimization_level reset
u8 fn_80106DC8(void *name, u8 *out);
#pragma optimization_level reset
#pragma use_lmw_stmw reset

u32 fn_8000D2BC();                                  /* extern */
u8 fn_8001B940(u32 *);                              /* extern */
u8 fn_8001B894(u32 *);                              /* extern */
void fn_80107B54(u32 *, u32 *, u8);                 /* extern */
void fn_80106F68(void *name, s8 *outX, s8 *outY);


extern u16 lbl_802B14E4[];
void fn_801070FC(void *name);
#pragma global_optimizer off
#pragma global_optimizer reset
#pragma use_lmw_stmw on
#pragma optimization_level 3
void fn_80107294(void *name, s32 arg1);
#pragma optimization_level reset
#pragma use_lmw_stmw reset

extern void *fn_80016BDC(char *);
#pragma optimization_level 3
s32 fn_80107468(u8 *entry);
#pragma optimization_level reset
/* Parse a dispos entry and bind it to a map unit (create or pick from list 5). */
s32 fn_8010764C(u8 *entry);
#pragma use_lmw_stmw on
s32 fn_80107874(void *arg0, void *arg1);
#pragma use_lmw_stmw on
/* Parse one dispos unit record from a BE binary cursor into a 0x68-byte buffer. */
void fn_80107B54(u32 *cursor, u32 *out, u8 dispos_id);


s32 fn_80107D64(void *arg0, u8 *arg1, u8 *arg2, u8 arg3, s32 arg4, void *arg5);
#pragma use_lmw_stmw reset

s32 fn_8010866C(void);


s32 fn_80108694(void);


void fn_801086CC(void *arg0, void *name);
#pragma cplusplus on
extern "C" void fn_80108718(void *arg0, s32 arg1, s32 arg2, s32 arg3);


extern "C" void *fn_80108788(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma cplusplus reset
s32 fn_80108948(void);


s32 fn_80108970(void);
#pragma cplusplus on
extern "C" void fn_801089A8(void *arg0, s32 arg1, s32 arg2, s32 arg3);


extern "C" void *fn_80108A18(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma cplusplus reset

void fn_80108BD0(void *arg0, s32 x, s32 y, s32 w);


void fn_80108C80(s32 arg0, s32 arg1);


void fn_80108CB8(void *arg0);


void fn_80108F38(void);


void fn_80108F58(void *arg0);


void fn_80108FA8(s8 *);


void fn_80109020(u8 *arg0);


s32 fn_801090C0(s8 *arg0);


void fn_8010913C(void *arg0);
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
void *fn_80109180(void *a, void *kind);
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

#pragma cplusplus on
extern "C" void fn_801091D8(void *arg0);
#pragma cplusplus reset
void fn_80009B80(s8 arg0);
void fn_80009B8C(s8 arg0);
void fn_80009C20(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8);
void fn_80109244(struct Arg0 *arg0);


void fn_80109448(void *arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5);
#pragma global_optimizer off
void fn_801097DC(void *arg0);
#pragma global_optimizer reset
void fn_80109890(void *arg0);


f32 fn_801099A0(void *arg0, u8 arg1);


void fn_80109A54(void *arg0, u8 arg1, f32 arg2);


void fn_80109B00(void *arg0, s8 arg1);


u8 fn_80109B0C(void *arg0);


void fn_80109B18(void *arg0, s8 arg1);


u8 fn_80109B24(void *arg0);


void fn_80109B30(void *arg0, u8 arg1);


u8 fn_80109B48(void *arg0);


void fn_80109B54(void *arg0, f32 farg0);


f32 fn_80109BA8(void *arg0);


void fn_80109BB4(void *arg0, u8 arg1);


void fn_80109C1C(void *arg0, u8 arg1);


void fn_80109C80(void *arg0, u8 arg1);


/* Process tick: ease the sound object's volume byte (+0x60), then clear when done. */
void fn_80109CE8(void *proc);


void fn_80109DC0(void *arg0, u32 kind);


void fn_80109EEC(void *arg0);
#pragma cplusplus on
extern "C" void fn_80109F88(void *arg0, void *arg1);


extern "C" void fn_8010A330(void *arg0);
#pragma cplusplus off

extern u16 lbl_80312060[32];
void fn_8010A4D4(void *arg0);


/* Draw a UI text label with left/center/right alignment and the given alpha. */
void fn_8010A53C(void *label, s32 alpha);
#pragma use_lmw_stmw on
void fn_8010A704(void *arg0, u8 arg1);
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_8010A998(void *sprite, u8 alpha);
#pragma cplusplus reset
void fn_8010AB78(void *arg0);


void fn_8010ABC0(void *arg0);


void fn_8010AC4C(void);


void fn_8010AC50(void);


void fn_8010AC54(void);


s32 fn_8010AC58(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset


s32 fn_8010AD94(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset


s32 fn_8010AEC8(void *arg0, s32 arg1);
#pragma cplusplus on
#pragma cplusplus reset
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
s32 fn_8010B01C(void *arg0, s8 arg1, s8 arg2);

u8 fn_8010B30C(void *arg0, s16 arg1, s16 arg2);
#pragma use_lmw_stmw reset

s32 fn_8010B60C(void *arg0, void *arg1);
#pragma use_lmw_stmw on
u8 fn_8010B658(void *arg0);
#pragma use_lmw_stmw reset
/* AI: pick a reachable approach tile and set the unit's move destination. */
u8 fn_8010B8E4(void *unit);
#pragma use_lmw_stmw on
u8 fn_8010BB74(void *arg0);
#pragma use_lmw_stmw reset

u8 fn_8010BDE0(s32 unit);
#pragma use_lmw_stmw on
#pragma optimization_level 2
#pragma opt_strength_reduction off
u8 fn_8010BEB8(void *arg0);
#pragma optimization_level reset
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
#pragma optimization_level 2
#pragma opt_strength_reduction off
s32 fn_8010C244(void *arg0);
#pragma optimization_level reset
#pragma use_lmw_stmw reset
#pragma opt_strength_reduction reset

s32 fn_8010C4B0(void *arg0);


/* Latch and return whether unit HP is below the AI low-HP threshold (hysteresis via flag bit0). */
s32 fn_8010C504(void *unit);
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
s32 fn_8010C674(void *arg0, s32 arg1, u8 (*arg2)(void *));
#pragma opt_strength_reduction reset

s32 fn_8010CA94(void);


s32 fn_8010CA9C(void);


s32 fn_8010CAA4(void);


void fn_8010CAAC(void *, s32, u8 (*)(void *));
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
s32 fn_8010CACC(void *arg0, s32 arg1, u8 (*arg2)(void *));
#pragma opt_strength_reduction reset

#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
s32 fn_8010CF28(s32 arg0, void *arg1, s16 *arg2, s16 *arg3);
#pragma opt_strength_reduction reset

void fn_8010D364(void *, s32, u8 (*)(void *));
#pragma use_lmw_stmw on
s32 fn_8010D384(void *arg0, s32 arg1, u8 (*arg2)(void *)) {
    s32 fn_8001DD54(void *, void *);
    void fn_80022DAC(void*, u32, u32);
    void fn_80022FD8(void *, s32);
    void **fn_80037BBC(void *, s32);
    s8 fn_80037E00(void *);
    u8 fn_8003863C(void *);
    s8 fn_8003A398(void *);
    s8 fn_8003CFF0(void *, void *);
    u8 fn_800934CC(void *, void *);
    s32 fn_800F7838(void *, s8, s8);
    s32 fn_800F7994(void *, s8, s8);
    void fn_800FB96C(s32, s8, s8, void *, u8, u8, s8, s32, s32);
    u32 fn_800FCF48(s8, s8);
    void fn_800FDDBC(s8, s8, u8, u8, s32);
    void fn_800FE2A0(void *, s32, s32);
    u8 fn_800FE84C(s8, s8);
    void fn_80100D18(void *, void *, s32);
    u8 fn_801044FC(void *);
    void fn_801A49AC(void *, s8);
    void fn_801A7A68(void *, void *, void *);
    extern u8 lbl_8032B3C0[];
    extern u8 lbl_802CA518[];
    extern u16 lbl_802B14E4[];
    extern AiParam lbl_80273BB8;
    extern AiParam lbl_80273BA8;
    extern u8 lbl_80330EAC[];

    AiParam sp28;
    AiParam sp18;
    u8 *flags;
    u8 *map;
    s32 slot;
    void **weapon;
    void *best;
    s16 bestY;
    s16 bestX;
    u8 bestRank;
    s32 minX;
    s32 maxX;
    s32 maxY;
    s32 row;
    s32 minY;
    u8 *map9;
    long x;
    s32 y;
    u8 extra;
    s32 range;
    void *item;
    void *unit;
    s32 score;
    s32 bestScore;
    s32 i;
    s16 chosenX;
    s16 chosenY;
    u8 *pMaxX;
    u8 *map11;
    s8 iy;
    s8 ix;

    flags = lbl_8032B3C0;
    map = lbl_802CA518;
    slot = arg1;

    if ((flags[1] & 2) || (*(u32 *)((u8 *)arg0 + 0x254) & 0x03000000)) {
        fn_80022DAC(map, 5, -1);
        fn_80022FD8(map, 5);
        (*(s16 **)(map + 0x14190))[(s8)*((u8 *)arg0 + 0x19e) + ((s8)*((u8 *)arg0 + 0x19f) << 6)] = 0;
    } else {
        fn_800FE2A0(arg0, 5, -1);
    }

    weapon = fn_80037BBC(arg0, slot);
    fn_80100D18(arg0, weapon, -1);
    bestRank = 0;
    best = NULL;
    x = *(s8 *)((u8 *)arg0 + 0x19e);
    y = *(s8 *)((u8 *)arg0 + 0x19f);
    item = *weapon;
    if (item) {
        extra = fn_8001DD54(item, arg0);
    } else {
        extra = 0;
    }
    range = (s8)fn_8003A398(arg0);
    range += (u8)extra;

    minX = x - range;
    if (minX < (s8)lbl_802CA518[8]) {
        minX = (s8)lbl_802CA518[8];
    }
    minY = y - range;
    map9 = lbl_802CA518;
    if (minY < (s8)map9[9]) {
        minY = (s8)map9[9];
    }
    maxX = x + range;
    pMaxX = &lbl_802CA518[10];
    if (maxX > (s8)*pMaxX - 1) {
        maxX = (s8)*pMaxX - 1;
    }
    maxY = y + range;
    map11 = lbl_802CA518;
    if (maxY > (s8)map11[11] - 1) {
        maxY = (s8)map11[11] - 1;
    }

    for (row = minY; row <= maxY; row++) {
        for (x = minX; x <= maxX; x++) {
            u8 id = map[((s8)row << 6) + (s8)x + 0xD];
            u8 ok;
            u8 wextra, wrange;
            s8 ciff;

            if (id == 0 || id == *((u8 *)arg0 + 0x198)) {
                continue;
            }
            if (id != 0) {
                unit = (u8 *)lbl_802B14E4 + (id - 1) * 0x280;
            } else {
                unit = NULL;
            }
            if (!(flags[1] & 4) && arg2 != NULL && arg2(unit) == 0) {
                continue;
            }
            if (fn_801044FC((u8 *)unit + 0x1a4) == 1) {
                continue;
            }

            for (i = 0; i < 4; i++) {
                void *item = *fn_80037BBC(unit, i);
                if (item == NULL) {
                    break;
                }
                if (fn_800934CC(unit, item) != 0) {
                    ok = 1;
                    goto ok_done;
                }
            }
            ok = 0;
ok_done:
            if (ok == 0) {
                continue;
            }

            item = *weapon;
            if (item != NULL) {
                wextra = fn_8001DD54(item, arg0);
            } else {
                wextra = 0;
            }
            item = *weapon;
            if (item != NULL) {
                wrange = *((u8 *)item + 0x1d);
            } else {
                wrange = 0;
            }
            fn_800FDDBC((s8)*((u8 *)unit + 0x19e), (s8)*((u8 *)unit + 0x19f), wrange, wextra, 6);

            {
                u8 *grid2 = lbl_802CA518;
                bestScore = 0x80000000;
                for (iy = (s8)map9[9]; iy <= (s8)map11[11] - 1; iy++) {
                    s32 yoff = (s8)iy << 6;
                    u8 *rowY = ((u8 *)lbl_802CA518) + yoff;
                    u8 *rowY2 = grid2 + yoff;
                    for (ix = (s8)lbl_802CA518[8]; ix <= (s8)*pMaxX - 1; ix++) {
                        s32 t = (s8)ix + yoff;
                        s32 t2 = t * 2;
                        if (*(s16 *)(((u8 *)lbl_802CA518) + t2 + 0x610e) >= 0
                            && (s8)rowY[(s32)ix + 0xe18e] == 0
                            && fn_800FE84C(ix, iy) == 0
                            && *(u16 *)(grid2 + t2 + 0xc18e) != 0) {
                            u8 occ = rowY2[(s8)ix + 0xd];
                            if (occ == 0 || occ == *((u8 *)arg0 + 0x198)) {
                                score = fn_800F7994(arg0, ix, iy);
                                score += fn_800F7838(arg0, ix, iy);
                                score -= (fn_800FCF48(ix, iy) >> 4) & 0xfff;
                                if (bestScore < score) {
                                    bestScore = score;
                                    chosenX = (s16)ix;
                                    chosenY = (s16)iy;
                                }
                            }
                        }
                    }
                }
            }

            if ((u32)(bestScore + 0x80000000) == 0) {
                continue;
            }

            sp18 = lbl_80273BB8;
            sp18.p = unit;
            sp18.b4 = *((u8 *)unit + 0x19e);
            sp18.b5 = *((u8 *)unit + 0x19f);
            sp18.b6 = fn_80037E00(unit);
            sp28 = lbl_80273BA8;
            sp28.p = arg0;
            sp28.b4 = (u8)(s8)chosenX;
            sp28.b5 = (u8)(s8)chosenY;
            fn_801A7A68(lbl_80330EAC, &sp28, &sp18);
            fn_801A49AC(lbl_80330EAC, (s8)slot);

            ciff = fn_8003CFF0(arg0, unit);
            if (ciff < 5) {
                continue;
            }
            if ((s32)bestRank > (s32)(ciff + fn_8003863C(unit))) {
                continue;
            }
            bestRank = (u8)(ciff + fn_8003863C(unit));
            bestX = chosenX;
            bestY = chosenY;
            best = unit;
        }
    }

    if (best != NULL) {
        fn_800FB96C(0x10, (s8)bestX, (s8)bestY, best,
                    *((u8 *)best + 0x19e), *((u8 *)best + 0x19f), (s8)slot, 0, 0);
    }
    return best != NULL;
}

#pragma use_lmw_stmw on
s32 fn_8010D984(void *arg0, s32 arg1, u8 (*arg2)(void *)) {
    s32 fn_8001DD54(void *, void *);
    void fn_80022DAC(void*, u32, u32);
    void fn_80022FD8(void *, s32);
    void **fn_80037BBC(void *, s32);
    s8 fn_80037E00(void *);
    s8 fn_8003A398(void *);
    s8 fn_8003AFA0(void *);
    s8 fn_8003CFF0(void *, void *);
    u8 fn_800934CC(void *, void *);
    u64 *fn_8001CB64(void *);
    s32 fn_800F7838(void *, s8, s8);
    s32 fn_800F7994(void *, s8, s8);
    void fn_800FB96C(s32, s8, s8, void *, u8, u8, s8, s32, s32);
    u32 fn_800FCF48(s8, s8);
    void fn_800FDDBC(s8, s8, u8, u8, s32);
    void fn_800FE2A0(void *, s32, s32);
    u8 fn_800FE84C(s8, s8);
    void fn_80100D18(void *, void *, s32);
    void fn_801A49AC(void *, s8);
    void fn_801A7A68(void *, void *, void *);
    extern u8 lbl_8032B3C0[];
    extern u8 lbl_802CA518[];
    extern u16 lbl_802B14E4[];
    extern AiParam lbl_80273B98;
    extern AiParam lbl_80273B88;
    extern u8 lbl_80330EAC[];

    AiParam sp28;
    AiParam sp18;
    u8 *flags;
    u8 *map;
    s32 slot;
    void **weapon;
    u8 bestRank;
    void *best;
    s16 bestY;
    s16 bestX;
    s32 minX;
    s32 maxX;
    s32 maxY;
    s32 row;
    s32 minY;
    u8 *map9;
    long x;
    s32 y;
    u8 extra;
    s32 range;
    void *item;
    void *unit;
    s32 score;
    s32 bestScore;
    s32 i;
    s16 chosenX;
    s16 chosenY;
    u8 *pMaxX;
    u8 *map11;
    s8 iy;
    s8 ix;

    flags = lbl_8032B3C0;
    map = lbl_802CA518;
    slot = arg1;

    if ((flags[1] & 2) || (*(u32 *)((u8 *)arg0 + 0x254) & 0x03000000)) {
        fn_80022DAC(map, 5, -1);
        fn_80022FD8(map, 5);
        (*(s16 **)(map + 0x14190))[(s8)*((u8 *)arg0 + 0x19e) + ((s8)*((u8 *)arg0 + 0x19f) << 6)] = 0;
    } else {
        fn_800FE2A0(arg0, 5, -1);
    }

    weapon = fn_80037BBC(arg0, slot);
    fn_80100D18(arg0, weapon, -1);
    bestRank = 0;
    best = NULL;
    x = *(s8 *)((u8 *)arg0 + 0x19e);
    y = *(s8 *)((u8 *)arg0 + 0x19f);
    item = *weapon;
    if (item) {
        extra = fn_8001DD54(item, arg0);
    } else {
        extra = 0;
    }
    range = (s8)fn_8003A398(arg0);
    range += (u8)extra;

    minX = x - range;
    if (minX < (s8)lbl_802CA518[8]) {
        minX = (s8)lbl_802CA518[8];
    }
    minY = y - range;
    map9 = lbl_802CA518;
    if (minY < (s8)map9[9]) {
        minY = (s8)map9[9];
    }
    maxX = x + range;
    pMaxX = &lbl_802CA518[10];
    if (maxX > (s8)*pMaxX - 1) {
        maxX = (s8)*pMaxX - 1;
    }
    maxY = y + range;
    map11 = lbl_802CA518;
    if (maxY > (s8)map11[11] - 1) {
        maxY = (s8)map11[11] - 1;
    }

    for (row = minY; row <= maxY; row++) {
        for (x = minX; x <= maxX; x++) {
            u8 id = map[((s8)row << 6) + (s8)x + 0xD];
            u8 ok;
            u8 wextra, wrange;
            s8 ciff;

            if (id == 0 || id == *((u8 *)arg0 + 0x198)) {
                continue;
            }
            if (id != 0) {
                unit = (u8 *)lbl_802B14E4 + (id - 1) * 0x280;
            } else {
                unit = NULL;
            }
            if (!(flags[1] & 4) && arg2 != NULL && arg2(unit) == 0) {
                continue;
            }
            if (((*((u8 *)unit + 0x1A5) >> 4) & 7) != 0) {
                continue;
            }
            if ((*(u16 *)((u8 *)*(void **)((u8 *)unit + 0x18C) + 0x3A) & 1) == 0) {
                continue;
            }

            for (i = 0; i < 4; i++) {
                void **sp = fn_80037BBC(unit, i);
                if (*sp == NULL) {
                    break;
                }
                if ((*fn_8001CB64(sp) & 6ULL) != 0 && fn_800934CC(unit, *sp) != 0) {
                    ok = 1;
                    goto ok_done;
                }
            }
            ok = 0;
ok_done:
            if (ok == 0) {
                continue;
            }

            item = *weapon;
            if (item != NULL) {
                wextra = fn_8001DD54(item, arg0);
            } else {
                wextra = 0;
            }
            item = *weapon;
            if (item != NULL) {
                wrange = *((u8 *)item + 0x1d);
            } else {
                wrange = 0;
            }
            fn_800FDDBC((s8)*((u8 *)unit + 0x19e), (s8)*((u8 *)unit + 0x19f), wrange, wextra, 6);

            {
                u8 *grid2 = lbl_802CA518;
                bestScore = 0x80000000;
                for (iy = (s8)map9[9]; iy <= (s8)map11[11] - 1; iy++) {
                    s32 yoff = (s8)iy << 6;
                    u8 *rowY = ((u8 *)lbl_802CA518) + yoff;
                    u8 *rowY2 = grid2 + yoff;
                    for (ix = (s8)lbl_802CA518[8]; ix <= (s8)*pMaxX - 1; ix++) {
                        s32 t = (s8)ix + yoff;
                        s32 t2 = t * 2;
                        if (*(s16 *)(((u8 *)lbl_802CA518) + t2 + 0x610e) >= 0
                            && (s8)rowY[(s32)ix + 0xe18e] == 0
                            && fn_800FE84C(ix, iy) == 0
                            && *(u16 *)(grid2 + t2 + 0xc18e) != 0) {
                            u8 occ = rowY2[(s8)ix + 0xd];
                            if (occ == 0 || occ == *((u8 *)arg0 + 0x198)) {
                                score = fn_800F7994(arg0, ix, iy);
                                score += fn_800F7838(arg0, ix, iy);
                                score -= (fn_800FCF48(ix, iy) >> 4) & 0xfff;
                                if (bestScore < score) {
                                    bestScore = score;
                                    chosenX = (s16)ix;
                                    chosenY = (s16)iy;
                                }
                            }
                        }
                    }
                }
            }

            if ((u32)(bestScore + 0x80000000) == 0) {
                continue;
            }

            sp18 = lbl_80273B98;
            sp18.p = unit;
            sp18.b4 = *((u8 *)unit + 0x19e);
            sp18.b5 = *((u8 *)unit + 0x19f);
            sp18.b6 = fn_80037E00(unit);
            sp28 = lbl_80273B88;
            sp28.p = arg0;
            sp28.b4 = (u8)(s8)chosenX;
            sp28.b5 = (u8)(s8)chosenY;
            fn_801A7A68(lbl_80330EAC, &sp28, &sp18);
            fn_801A49AC(lbl_80330EAC, (s8)slot);

            ciff = fn_8003CFF0(arg0, unit);
            if (ciff < 5) {
                continue;
            }
            if ((s32)bestRank > (s32)(ciff + fn_8003AFA0(unit))) {
                continue;
            }
            bestRank = (u8)(ciff + fn_8003AFA0(unit));
            bestX = chosenX;
            bestY = chosenY;
            best = unit;
        }
    }

    if (best != NULL) {
        fn_800FB96C(0x10, (s8)bestX, (s8)bestY, best,
                    *((u8 *)best + 0x19e), *((u8 *)best + 0x19f), (s8)slot, 0, 0);
    }
    return best != NULL;
}
#pragma use_lmw_stmw reset

static inline s32 fn_8010F3F4_inline(void *arg0, s16 arg1, s16 arg2, s16 *arg3, s16 *arg4) {
    extern u8 lbl_802CA518[];
    extern s16 lbl_80273B78[];
    extern s32 fn_800F7994(void *, s32, s32);
    extern s32 fn_800F7838(void *, s32, s32);
    extern u16 fn_800FCF48(s8, s8);
    u8 *base = lbl_802CA518;
    const s16 *direction = lbl_80273B78;
    s32 ax = arg1;
    s32 ay = arg2;
    s16 x, y;
    s32 bestScore;
    s32 score;
    s32 i;
    bestScore = (s32)0x80000000;
    score = 0;
    for (i = 0; i < 4; i++, score = 0, direction += 2) {
        s32 index;
        x = ax + direction[0];
        y = ay + direction[1];
        if ((s16)(*(s16 **)(base + 0x14190))[(index = (s8)x + ((s8)y << 6))] < 0) continue;
        if ((s8)base[0xE18E + index] != 0) continue;
        {
            u8 value = base[0xD + index];
            if (value != 0 && value != *((u8 *)arg0 + 0x198)) continue;
        }
        score += fn_800F7994(arg0, x, y);
        score += fn_800F7838(arg0, x, y);
        score -= (fn_800FCF48((s8)x, (s8)y) >> 4) & 0xFFF;
        if (bestScore < score) {
            *arg3 = x;
            *arg4 = y;
            bestScore = score;
        }
    }
    return bestScore != (s32)0x80000000;
}
#pragma opt_propagation off
s32 fn_8010DFC0(void *arg0, s32 arg1, u8 (*arg2)(void *)) {
    s32 fn_8001DD54(void *,void *);
    void fn_80022DAC(void*, u32, u32); void fn_80022FD8(void *,s32);
    void **fn_80037BBC(void *,s32);
    s8 fn_8003A398(void *); u8 fn_8003863C(void *); u8 fn_801044FC(void *);
    s32 fn_800F7838(void *,s16,s16); s32 fn_800F7994(void *,s16,s16);
    void fn_800FB96C(s32,s8,s8,void *,u8,u8,s8,s32,s32);
    u32 fn_800FCF48(s8,s8);
    void fn_800FE2A0(void *,s32,s32); void fn_80100D18(void *,void *,s32);
    extern u8 lbl_8032B3C0[],lbl_802CA518[];
    extern u16 lbl_802B14E4[];
    extern s16 lbl_80273B78[];
    u8 *flags=lbl_8032B3C0;
    u8 *map=lbl_802CA518;
    s16 bestX,bestY;
    void *best;
    s32 minX,maxX,maxY,row;
    s32 slot=arg1;
    s32 range,minY;
    s32 startX,startY;
    void *item;
    void *unit;
    u8 extra;
    u8 rank;
    s16 chosenX,chosenY;
    s32 x;
    if ((flags[1]&2) || (*(u32 *)((u8 *)arg0+0x254)&0x03000000)) {
        fn_80022DAC(map,5,-1); fn_80022FD8(map,5);
        (*(s16 **)(map+0x14190))[(s8)*((u8 *)arg0+0x19e)+((s8)*((u8 *)arg0+0x19f)<<6)]=0;
    } else fn_800FE2A0(arg0,5,-1);
    fn_80100D18(arg0,fn_80037BBC(arg0,slot),-1);
    startX=*(s8 *)((u8 *)arg0+0x19e); startY=*(s8 *)((u8 *)arg0+0x19f);
    rank=0; best=NULL;
    item=*fn_80037BBC(arg0,slot);
    if(item) extra=fn_8001DD54(item,arg0); else extra=0;
    range=(s8)fn_8003A398(arg0); range+=(u8)extra;
    minX=startX-range; if(minX<(s8)lbl_802CA518[8]) minX=(s8)lbl_802CA518[8];
    minY=startY-range; if(minY<(s8)lbl_802CA518[9]) minY=(s8)lbl_802CA518[9];
    maxX=startX+range; if(maxX>(s8)lbl_802CA518[10]-1) maxX=(s8)lbl_802CA518[10]-1;
    maxY=startY+range; if(maxY>(s8)lbl_802CA518[11]-1) maxY=(s8)lbl_802CA518[11]-1;
    for(row=minY;row<=maxY;row++) {
        for(x=minX;x<=maxX;x++) {
            u8 id=map[((s8)row<<6)+(s8)x+13];
            if(id && id!=*((u8 *)arg0+0x198)) {
                if(id) unit=(u8 *)lbl_802B14E4+(id-1)*0x280; else unit=NULL;
                if(!(flags[1]&4) && arg2 && arg2(unit)) continue;
                if(!fn_801044FC((u8 *)unit+0x1a4)) continue;
                if((u8)rank>fn_8003863C(unit)) continue;
                if (fn_8010F3F4_inline(arg0, (s16)x, (s16)row, &chosenX, &chosenY)) {
                    rank=fn_8003863C(unit);bestX=chosenX;bestY=chosenY;best=unit;
                }
            }
        }
    }
    if(best) {
        fn_800FB96C(16,(s8)bestX,(s8)bestY,best,*((u8 *)best+0x19e),*((u8 *)best+0x19f),(s8)slot,0,0);
    }
    return best!=NULL;
}

#pragma use_lmw_stmw on
u32 fn_8010E3F0(void *arg0, s32 arg1) {
    u8 fn_80015610(s32, s32);
    u8 fn_8001DD54(void *, void *);
    void fn_80022DAC(void*, u32, u32);
    void fn_80022FD8(void *, s32);
    void *fn_80037BBC(void *, s32);
    s8 fn_8003A398(void *);
    s32 fn_800F7838(void *, s16, s16);
    s32 fn_800F7994(void *, s16, s16);
    void fn_800FB96C(s32, s8, s8, s32, s8, s8, s8, s32, s32);
    u32 fn_800FCF48(s8, s8);
    void fn_800FE2A0(void *, s32, s32);
    u8 fn_800FE84C(s8, s8);
    s32 fn_8010E804(void *, s16, s16, s32, u8);
    extern u8 lbl_8032B3C0[];
    extern u8 lbl_802CA518[151280];
    extern u16 lbl_802B14E4[];

    s32 sp14;
    s32 sp8;
    s32 sp10;
    s16 bestY;
    s16 bestX;
    s32 bestScore;
    void *list;
    s8 range;
    s32 yMax;
    s32 xMax;
    s8 yCur;
    s32 xCur;
    s32 rowOff;
    u8 *row;
    u8 id;
    u8 ok;
    s32 score;
    s32 a;
    s32 b;
    s8 y;
    s8 x;
    s32 count;
    void *other;
    u8 *mapBase;
    void *self;
    u8 *map;
    s32 *pSp10;

    map = lbl_802CA518;
    self = arg0;
    sp10 = arg1;
    pSp10 = &sp10;
    mapBase = map;
    if ((((u8 *)lbl_8032B3C0)[1] & 4) != 0) {
        return 0;
    }
    count = 0;
    for (y = (s8)map[9]; y <= (s8)map[0xB] - 1; y++) {
        row = map + ((s8)y << 6);
        for (x = *(s8 *)(map + 8); x <= (s8)map[0xA] - 1; x++) {
            id = row[(s8)x + 0xD];
            if (id != 0) {
                if (id != 0) {
                    other = (u8 *)lbl_802B14E4 + (id - 1) * 0x280;
                } else {
                    other = NULL;
                }
                if ((fn_80015610(*(s32 *)((u8 *)self + 0x190), *(s32 *)((u8 *)other + 0x190)) != 1)
                    && ((*(u32 *)((u8 *)other + 0x254) & 1) != 0)) {
                    count += 1;
                }
            }
        }
    }
    if (count < 3) {
        return 0;
    }
    if (((((u8 *)lbl_8032B3C0)[1] & 2) != 0) || ((*(u32 *)((u8 *)self + 0x254) & 0x03000000) != 0)) {
        fn_80022DAC(mapBase, 5, -1);
        fn_80022FD8(mapBase, 5);
        {
            s8 uy = (s8)((u8 *)self)[0x19F];
            s8 ux = (s8)((u8 *)self)[0x19E];
            s16 *tbl = *(s16 **)(mapBase + 0x14190);
            tbl[(s8)ux + ((s8)uy << 6)] = 0;
        }
    } else {
        fn_800FE2A0(self, 5, -1);
    }
    bestScore = -1;
    bestX = -1;
    list = fn_80037BBC(self, sp10);
    {
        s8 ux = (s8)((u8 *)self)[0x19E];
        s8 uy = (s8)((u8 *)self)[0x19F];
        range = fn_8003A398(self);
        sp14 = ux - range;
        if (sp14 < (s8)map[8]) {
            sp14 = (s8)map[8];
        }
        yCur = uy - range;
        if (yCur < (s8)map[9]) {
            yCur = (s8)map[9];
        }
        xMax = ux + range;
        if (xMax > (s8)map[0xA] - 1) {
            xMax = (s8)map[0xA] - 1;
        }
        yMax = uy + range;
        if (yMax > (s8)map[0xB] - 1) {
            yMax = (s8)map[0xB] - 1;
        }
    }
    for (; yCur <= yMax; yCur++) {
        xCur = sp14;
        rowOff = (s8)yCur << 6;
        for (; xCur <= xMax; xCur++) {
            if (((s16 *)(map + 0x610E))[(s8)xCur + rowOff] >= 0
                && (s8)map[rowOff + ((s8)xCur + 0xE18E)] == 0
                && fn_800FE84C((s8)xCur, (s8)yCur) == 0) {
                id = map[rowOff + ((s8)xCur + 0xD)];
                if (id == 0 || id == ((u8 *)self)[0x198]) {
                    if (*(u32 *)list != 0) {
                        ok = fn_8001DD54(*(void **)list, self);
                    } else {
                        ok = 0;
                    }
                    score = fn_8010E804(self, (s16)xCur, (s16)yCur, 1, ok);
                    if (score != 0 && score > bestScore) {
                        bestScore = score;
                        bestX = (s16)xCur;
                        bestY = (s16)yCur;
                    } else if (score == bestScore) {
                        a = fn_800F7994(self, bestX, bestY) + fn_800F7838(self, bestX, bestY);
                        a -= (fn_800FCF48((s8)bestX, (s8)bestY) >> 4) & 0xFFF;
                        b = fn_800F7994(self, (s16)xCur, (s16)yCur) + fn_800F7838(self, (s16)xCur, (s16)yCur);
                        b -= (fn_800FCF48((s8)(s16)xCur, (s8)(s16)yCur) >> 4) & 0xFFF;
                        if (a < b) {
                            bestX = (s16)xCur;
                            bestY = (s16)yCur;
                        }
                    }
                }
            }
        }
    }
    if (bestScore != -1) {
        sp8 = 0;
        fn_800FB96C(0x10, (s8)bestX, (s8)bestY, 0, (s8)bestX, (s8)bestY, (s8)*pSp10, 0, 0);
    }
    return (u32)((-1 - bestScore) | (bestScore + 1)) >> 31;
}
#pragma push
#pragma optimization_level 3
s32 fn_8010E804(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 fn_80015610(s32, s32);
    void fn_8001F9C4(u8 *, s8, s8, s8, s32);
    void fn_80022DAC(u8 *, s32, s32);
    void fn_80022FD8(u8 *, s32);
    u8 fn_800FE84C(s8, s8);
    extern u8 lbl_802CA518[151280];
    extern u16 lbl_802B14E4[];
    s32 count = 0;
    s16 r, cx, cy;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s32 iy;
    s32 ix;
    u8 *cell;
    u8 id;
    u8 *unit;

    fn_80022FD8(lbl_802CA518, 6);
    fn_80022DAC(lbl_802CA518, 0xB, -1);
    fn_8001F9C4(lbl_802CA518, arg1, arg2, arg4, 1);
    fn_8001F9C4(lbl_802CA518, arg1, arg2, arg3 - 1, -1);
    fn_80022FD8(lbl_802CA518, 5);

    r = arg4;
    cx = arg1;
    x0 = cx - r;
    if (x0 < (s8)lbl_802CA518[8]) {
        x0 = (s8)lbl_802CA518[8];
    }
    cy = arg2;
    y0 = cy - r;
    if (y0 < (s8)lbl_802CA518[9]) {
        y0 = (s8)lbl_802CA518[9];
    }
    x1 = cx + r;
    if (x1 > (s8)lbl_802CA518[0xA] - 1) {
        x1 = (s8)lbl_802CA518[0xA] - 1;
    }
    y1 = cy + r;
    if (y1 > (s8)lbl_802CA518[0xB] - 1) {
        y1 = (s8)lbl_802CA518[0xB] - 1;
    }

    for (iy = y0; iy <= y1; iy++) {
        for (ix = x0; ix <= x1; ix++) {
            if (*(s16 *)(lbl_802CA518 + (((s8)ix + ((s8)iy << 6)) * 2) + 0x818E) >= 0) {
                cell = lbl_802CA518 + ((s8)iy << 6) + (s8)ix;
                if ((s8)cell[0xE18E] == 0 && fn_800FE84C(ix, iy) == 0) {
                    id = cell[0xD];
                    if (id) {
                        unit = id ? (u8 *)lbl_802B14E4 + (id - 1) * 0x280 : NULL;
                        if (fn_80015610(*(s32 *)((u8 *)arg0 + 0x190), *(s32 *)(unit + 0x190)) != 1
                            && (*(s32 *)(unit + 0x254) & 1)) {
                            count++;
                        }
                    }
                }
            }
        }
    }
    return count;
}
#pragma optimization_level reset
#pragma pop

#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
s32 fn_8010EA20(void *arg0, s32 slot, u8 (*arg2)(void *)) {
    u8 fn_8001DD54(void *, void *);
    void fn_80022DAC(void*, u32, u32);
    void fn_80022FD8(void *, s32);
    void **fn_80037BBC(void *, s32);
    s8 fn_8003A398(void *);
    s8 fn_8003B2D0(void *);
    s32 fn_800F7838(void *, s8, s8);
    s32 fn_800F7994(void *, s8, s8);
    void fn_800FB96C(s32, s8, s8, void *, u8, u8, s8, s32, s32);
    u32 fn_800FCF48(s8, s8);
    void fn_800FDDBC(s8, s8, u8, u8, s32);
    void fn_800FE2A0(void *, s32, s32);
    u8 fn_800FE84C(s8, s8);
    extern u8 lbl_8032B3C0[];
    extern u8 lbl_802CA518[];
    extern u16 lbl_802B14E4[];
    extern f32 lbl_8036A170;

    u8 *flags;
    u8 *map;
    u8 (*cb)(void *);
    u8 bestCost;
    s16 bestX;
    s16 bestY;
    void *best;
    s32 minX;
    s32 maxX;
    s32 maxY;
    s32 minY;
    void **itemSlot_store[1];
    s8 ax;
    s8 ay;
    u8 extra;
    s32 range;
    s32 x;
    s32 y;
    void *unit;
    u8 id;
    u8 extra2;
    u8 kind;
    s32 bestScore;
    s8 iy;
    s8 ix;
    s32 score;
    s32 idx;
    s32 idx2;
    s8 maximum;
    f32 numerator;
    s32 ratio;
    s16 chosenX;
    s16 chosenY;
    u8 occ;
    u8 *mapBase;
    u8 *rowY;
    void *item;
    u8 *map2;
    u8 *map3;

    flags = lbl_8032B3C0;
    cb = arg2;
    map = lbl_802CA518;
    if ((flags[1] & 2) || (*(u32 *)((u8 *)arg0 + 0x254) & 0x03000000)) {
        fn_80022DAC(map, 5, -1);
        fn_80022FD8(map, 5);
        (*(s16 **)(map + 0x14190))[(s8)*((u8 *)arg0 + 0x19e) + ((s8)*((u8 *)arg0 + 0x19f) << 6)] = 0;
    } else {
        fn_800FE2A0(arg0, 5, -1);
    }
    bestCost = 0x64;
    best = NULL;
    itemSlot_store[0] = fn_80037BBC(arg0, slot);
    item = *itemSlot_store[0];
    ax = (s8)*((u8 *)arg0 + 0x19e);
    ay = (s8)*((u8 *)arg0 + 0x19f);
    if (item != NULL) {
        extra = (u8)fn_8001DD54(item, arg0);
    } else {
        extra = 0;
    }
    range = (s8)fn_8003A398(arg0);
    range += (u8)extra;
    minX = ax - range;
    if (minX < (s8)lbl_802CA518[8]) {
        minX = (s8)lbl_802CA518[8];
    }
    minY = ay - range;
    mapBase = lbl_802CA518;
    if (minY < (s8)mapBase[9]) {
        minY = (s8)mapBase[9];
    }
    maxX = ax + range;
    if (maxX > (s8)lbl_802CA518[10] - 1) {
        maxX = (s8)lbl_802CA518[10] - 1;
    }
    maxY = ay + range;
    if (maxY > (s8)lbl_802CA518[11] - 1) {
        maxY = (s8)lbl_802CA518[11] - 1;
    }
    map2 = lbl_802CA518;
    map3 = lbl_802CA518;
    for (y = minY; y <= maxY; y++) {
        for (x = minX; x <= maxX; x++) {
            id = map3[((s8)y << 6) + (s8)x + 0xD];
            if (id != 0) {
                if (id != 0) {
                    unit = (u8 *)lbl_802B14E4 + (id - 1) * 0x280;
                } else {
                    unit = NULL;
                }
                if (unit != arg0) {
                    if ((flags[1] & 4) || cb == NULL || cb(unit) == 0) {
                        if (*(u32 *)((u8 *)unit + 0x254) & 1) {
                            item = *itemSlot_store[0];
                            if (item != NULL) {
                                extra2 = (u8)fn_8001DD54(item, arg0);
                            } else {
                                extra2 = 0;
                            }
                            if ((item = *itemSlot_store[0]) != NULL) {
                                kind = *((u8 *)item + 0x1D);
                            } else {
                                kind = 0;
                            }
                            fn_800FDDBC((s8)*((u8 *)unit + 0x19e), (s8)*((u8 *)unit + 0x19f), kind, extra2, 6);
                            bestScore = 0x80000000;
                            for (iy = (s8)mapBase[9]; iy <= (s8)lbl_802CA518[11] - 1; iy++) {
                                rowY = map + ((s8)iy << 6);
                                for (ix = (s8)lbl_802CA518[8]; ix <= (s8)lbl_802CA518[10] - 1; ix++) {
                                    idx = (s8)ix + ((s8)iy << 6);
                                    idx2 = idx * 2;
                                    if (*(s16 *)(map + idx2 + 0x610e) >= 0
                                        && (s8)rowY[(s32)ix + 0xE18E] == 0
                                        && fn_800FE84C(ix, iy) == 0
                                        && *(u16 *)(map2 + idx2 + 0xC18E) != 0) {
                                        occ = rowY[(s8)ix + 0xD];
                                        if (occ == 0 || occ == *((u8 *)arg0 + 0x198)) {
                                            score = fn_800F7994(arg0, ix, iy);
                                            score += fn_800F7838(arg0, ix, iy);
                                            score -= (fn_800FCF48(ix, iy) >> 4) & 0xFFF;
                                            if (bestScore < score) {
                                                bestScore = score;
                                                chosenX = (s16)ix;
                                                chosenY = (s16)iy;
                                            }
                                        }
                                    }
                                }
                            }
                            if ((u32)(bestScore + 0x80000000) != 0) {
                                maximum = fn_8003B2D0(unit);
                                numerator = (f32)(s8)*((u8 *)unit + 0x1A8);
                                ratio = (s32)((lbl_8036A170 * numerator) / ((f32)maximum));
                                if ((u8)ratio <= bestCost) {
                                    bestCost = (u8)ratio;
                                    bestX = chosenX;
                                    bestY = chosenY;
                                    best = unit;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (best != NULL) {
        fn_800FB96C(0x10, (s8)bestX, (s8)bestY, best,
            *((u8 *)best + 0x19e), *((u8 *)best + 0x19f), (s8)slot, 0, 0);
    }
    return best != NULL;
}
#pragma opt_strength_reduction reset
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

void fn_8010EF34(void *, s32, u8 (*)(void *));


void fn_8010EF54(void *, s32, u8 (*)(void *));
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
s32 fn_8010EF74(void *arg0, s32 arg1, u8 (*arg2)(void *));


s32 fn_8010F3F4(void *arg0, s16 arg1, s16 arg2, s16 *arg3, s16 *arg4);
#pragma opt_strength_reduction reset

u8 fn_8010F52C(void *arg0, s32 arg1);
#pragma use_lmw_stmw on


void fn_8010F970(void);


void *fn_8010F9BC(void *arg0, s8 arg1, s8 arg2, u8 arg3);


extern u8 lbl_803679E0;
extern M2C_UNK lbl_803679E4;
void fn_8001C5F8(void);
extern u8 lbl_8032BDDC[];
M2C_UNK *fn_8010FA2C(void *arg0);


void fn_8010FAA8(void);


void fn_8010FB7C(s32 arg0, s32 arg1);


void fn_8010FBA8(s32 arg0, s32 arg1);


void fn_8010FBD4(void);


extern u8 lbl_8028F2D0[];
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8010FBD8(void *arg0);
#pragma global_optimizer on
void fn_8010FD70(void *arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4);
#pragma global_optimizer off
void fn_8010FDB8(void *arg0, s8 arg1, s8 arg2, s8 arg3, void *arg4);
#pragma global_optimizer reset
void fn_8010FE08(void *arg0, s8 arg1, s8 arg2, u8 arg3);


void *fn_8010FEEC(void *arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4);


void *fn_8010FF24(void *arg0, s8 arg1, s8 arg2, u8 arg3);


s32 fn_8010FF88(void *arg0);


void fn_8010FF90(void *arg0);


s32 fn_80110030(void *arg0);


s32 fn_80110048(void *arg0);
#pragma peephole off
s32 fn_80110094(void);
#pragma peephole reset
#include "global.h"
extern u16 lbl_8028F3AC;
#include "common.h"
#include "units.h"
extern u8 D_801A39D4;
extern u8 D_8017C3CC;

#pragma optimization_level 3
#pragma use_lmw_stmw on
u8 fn_8010F670(void *arg0, s32 arg1);
#pragma cplusplus on
#pragma cplusplus reset
#pragma optimization_level reset
u8 fn_8010F7B4(void *arg0, s32 arg1);
#pragma cplusplus on
#pragma cplusplus reset
