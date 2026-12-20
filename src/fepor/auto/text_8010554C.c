// Segment 0x8010554c-0x80106290 of fepor unit text_8010554C (tools/carve.py).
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

void fn_8010554C(void) {
    extern u16 lbl_802737A0[];
    extern u16 lbl_8028F2D0[];
    
    fn_8000D3EC(&lbl_802737A0[0xCE/2], &lbl_8028F2D0[0], &lbl_802737A0[0]);
    fn_8000D3EC(&lbl_802737A0[0xE2/2], &lbl_8028F2D0[0], &lbl_802737A0[0]);
    fn_8000D3EC(&lbl_802737A0[0xF2/2], &lbl_8028F2D0[0], &lbl_802737A0[0]);
}

s32 fn_801055B0(s32 arg0) {
    void fn_800BEAC0(s32, s32, s32, s32);
    void fn_80094A08(s32, s32);
    extern struct {
        s32 unk0;
        s32 unk4;
        u8 unk8;
        u8 unk9;
        s8 unkA;
        u8 padB[4];
        u8 unkF;
        u8 unk10;
    } lbl_802EF4C8;
    extern u8 lbl_80330EAC[];
    s8 temp;

    fn_800BEAC0(arg0, lbl_802EF4C8.unk8, lbl_802EF4C8.unkF, lbl_802EF4C8.unk10);

    temp = lbl_802EF4C8.unkA;
    if (temp < 0) {
        return 1;
    }

    fn_80094A08(lbl_802EF4C8.unk0, temp);
    *(u32 *)(lbl_80330EAC + 0xCAC) |= 0x2000;
    return 1;
}

void fn_80105624(s32 arg0) {
    void *fn_800285C0(void *);
    void fn_8001EDB8(void *, s32);
    void fn_80026770(void *, void *);
    void fn_800319E8(s32);
    extern struct {
        s32 unk0;
        s32 unk4;
        u8 unk8;
        u8 unk9;
        s8 unkA;
        u8 padB[4];
        u8 unkF;
        u8 unk10;
    } lbl_802EF4C8;
    u8 sp8;
    void *temp;

    lbl_802EF4C8.unk8 = 0xA;
    temp = fn_800285C0(&lbl_802EF4C8);
    fn_8001EDB8(&sp8, *(s32 *)temp);
    fn_80026770(&lbl_802EF4C8, &sp8);
    fn_800319E8(arg0);
}

s32 fn_8010568C(s32 arg0, void *key) {
    void fn_8001EDA0(u8 *);
    void fn_8001EDB8(u8 *, void *);
    void fn_8002A784(s32, u8 *);
    u8 fn_80105BC0(s32, s32);
    extern s32 lbl_802EF4E0[];
    u32 sp10;
    u32 spC;
    u32 sp8;

    fn_8001EDB8((u8 *)&spC, key);
    *(u8 *)&sp10 = *(u8 *)&spC;
    if (fn_80105BC0(arg0 + 0x1BC, 0x3C) != 0) {
        fn_8001EDA0((u8 *)&sp10);
    }
    *(u8 *)&sp8 = *(u8 *)&sp10;
    fn_8002A784(arg0, (u8 *)&sp8);
    if (lbl_802EF4E0[0] != 0) {
        return 1;
    }
    return 0;
}

s32 fn_80105710(void *arg0) {
    u8 fn_80019CC0(void *);
    s32 fn_80019E04(void *);
    s32 off;
    s32 i;
    u8 status;

    if (*(u8 *)((u8 *)arg0 + 0x1B) == 0) {
        return 0;
    }
    i = 0;
    off = 0;
    while (i < *(u8 *)((u8 *)arg0 + 0x1B)) {
        status = fn_80019CC0(*(void **)((u8 *)*(void **)((u8 *)arg0 + 0x20) + off));
        switch (status) {
        case 3:
            return fn_80019E04(*(void **)((u8 *)*(void **)((u8 *)arg0 + 0x20) + (i * 4)));
        case 0:
        default:
            break;
        }
        off += 4;
        i += 1;
    }
    return 0;
}

void *fn_801057BC(void *arg0) {
    extern u8 lbl_802738A8[];
    void *fn_8000E0E4(u32);
    u8 *base;
    void *result;
    u32 value;

    base = lbl_802738A8 + 8;
    value = M2C_FIELD(arg0, u32 *, 0x10);
    if (value == 0) {
        return base;
    }
    result = fn_8000E0E4(value);
    if (result != NULL) {
        return result;
    }
    return base;
}

void *fn_80105814(void *arg0) {
    extern u8 lbl_802738A8[];
    void *fn_8000E0E4(u32);
    u8 *base;
    void *result;
    u32 value;

    base = lbl_802738A8 + 8;
    value = M2C_FIELD(arg0, u32 *, 0xC);
    if (value == 0) {
        return base;
    }
    result = fn_8000E0E4(value);
    if (result != NULL) {
        return result;
    }
    return base;
}

void *fn_8010586C(void *arg0) {
    extern u8 lbl_802738A8[];
    void *fn_8000E0E4(u32);
    u8 *base;
    void *result;
    u32 value;

    base = lbl_802738A8 + 0x2D;
    value = M2C_FIELD(arg0, u32 *, 8);
    if (value == 0) {
        return base;
    }
    result = fn_8000E0E4(value);
    if (result != NULL) {
        return result;
    }
    return base;
}

s32 fn_801058C4(void *arg0, void *arg1) {
#pragma use_lmw_stmw on
u8 fn_80037960(void *, void *);
u8 *skill=arg0;
s32 offset;
s32 count;
s32 i;
s32 result;
s32 j;
s32 off;
if(skill[0x19]==0) return 0;
if(skill[0x1B]==0) return 0;
count=0;
i=0;
offset=0;
while(i<skill[0x1B]) {
if(fn_80037960(arg1,*(void **)((u8*)*(void **)(skill+0x20)+offset))) count++;
offset+=4; i++;
}
if(count!=skill[0x1B]) return 0;
result=0; j=0; off=0;
while(j<skill[0x1C]) {
if(fn_80037960(arg1,*(void **)((u8*)*(void **)(skill+0x24)+off))) {result=1; break;}
off+=4; j++;
}
if(skill[0x1C]==0) result=1;
if(skill[0x18]==0x45) {
void *fn_80019DF0(u8);
void *entry;
s32 bit=0x44;
u32 *bits=(u32*)((u8*)arg1+0x1BC);
while(bit>=32) { bits++; bit-=32; }
if(*bits&(1<<bit)) entry=fn_80019DF0(0x44);
else entry=NULL;
if(entry==NULL) return 0;
}
return result;
}

void fn_80105A04(s32 arg0, s32 arg1) {
    M2C_UNK fn_8017A810(s32, M2C_UNK, s32);
    fn_8017A810(arg1, 0x10, arg0);
#if TARGET_PC /* save payload: raw block to/from big-endian (port/dol-extra/save_fmt.cpp) */
    { void fe9_save_raw(void *, int); u8 *fe9_save_stream_tail(const void *, u32); fe9_save_raw(fe9_p32((u32) arg0), 2); }
#endif
}

void fn_80105A30(s32 arg0, s32 arg1) {
    M2C_UNK fn_8017A430(s32, M2C_UNK, s32);
    fn_8017A430(arg1, 0x10, arg0);
#if TARGET_PC /* save payload: raw block to/from big-endian (port/dol-extra/save_fmt.cpp) */
    { void fe9_save_raw(void *, int); u8 *fe9_save_stream_tail(const void *, u32); fe9_save_raw(fe9_save_stream_tail(fe9_p32((u32) arg1), 0x10), 2); }
#endif
}

/* Sum Res entry byte 0x1A for every set bit in a status/ability mask (ids 0..0x61). */
s32 fn_80105A5C(s32 *bits) {
    s32 total = 0;
    u8 i;

    for (i = 0; i < 0x62; i++) {
        if (GetUnitIfBitSet((u32 *)bits, i) != NULL) {
            total += M2C_FIELD(GetUnitIfBitSet((u32 *)bits, i), u8 *, 0x1A);
        }
    }
    return total;
}

s32 fn_80105BC0(void *arg0, u8 arg1) {
    s32 fn_80019DF0(u8);
    u32 *p = arg0;
    s32 n = arg1;
    s32 r;

    if (n < 0) {
        r = 0;
    } else {
        while (n >= 32) {
            p++;
            n -= 32;
        }
        if (!(*p & (1 << n))) {
            r = 0;
        } else {
            r = fn_80019DF0(arg1);
        }
    }
    return r != 0;
}

s32 fn_80105C5C(s32 *arg0, u8 arg1) {
    s32 fn_80019DF0(u8);
    u32 *p = (u32 *)arg0;
    s32 n = arg1;

    if (n < 0) {
        return 0;
    }
    while (n >= 32) {
        p++;
        n -= 32;
    }
    if (*p & (1 << n)) {
        return fn_80019DF0(arg1);
    }
    return 0;
}

void fn_80105CEC(s32 *arg0, u8 arg1) {
    u32 *p = (u32 *)arg0;
    s32 n = arg1;

    if (n < 0) {
        return;
    }
    while (n >= 32) {
        p++;
        n -= 32;
    }
    *p &= ~(1 << n);
}

void fn_80105D4C(s32 *arg0, u8 arg1) {
    u32 *p = (u32 *)arg0;
    s32 n = arg1;

    if (n < 0) {
        return;
    }
    while (n >= 32) {
        p++;
        n -= 32;
    }
    *p |= 1 << n;
}

/* Set the status bit whose Res entry name matches name (ids 0..0x61). */
void fn_80105DAC(s32 *bits, s32 name) {
    s32 *fn_80019DF0(u8);
    s32 strcmp(s32, s32);
    u8 i;
    u32 *p;
    s32 n;

    if (name != 0) {
        for (i = 0; i < 0x62; i++) {
            if (strcmp(name, *fn_80019DF0(i)) == 0) {
                n = i;
                if (n >= 0) {
                    p = (u32 *)bits;
                    while (n >= 32) {
                        p++;
                        n -= 32;
                    }
                    *p |= 1 << n;
                }
                break;
            }
        }
    }
}

u8 fn_80105E88(s32 arg0, s32 arg1) {
    s32 fn_8000D354(s32);
    void *fn_80234198(void *, u8 *);
    extern u8 lbl_802738F8[];
    void *temp_r3;
    if (fn_8000D354(arg0) == 0U) {
        return 0U;
    }
    temp_r3 = fn_80234198((void *)arg0, lbl_802738F8 + 0x26);
    if (temp_r3 == NULL) {
        return 0U;
    }
    return (u8)((s8) * (u8 *)((u8 *)temp_r3 + 5) == (arg1 + 0x30));
}

#pragma use_lmw_stmw on
/* Load a dispos file and place units / build move paths; mode selects how entries are applied. */
void fn_80105F0C(void *path, u32 defer, s32 mode) {
    void ConsolePrintf(const char *, ...);
    void *fn_8000CAA0(void *, u32);
    u32 fn_8000D354(void *);
    void fn_80016180(void);
    void fn_800163F8(void);
    void *fn_80016BDC(void *);
    void fn_8002297C(void *);
    void fn_8003816C(void *, u8, u8);
    void fn_8004FE98(void *, s32);
    void fn_800C1BDC(void);
    void fn_800C4588(void *);
    void *fn_800C45B8(s32, void *, s32);
    void *fn_80107468(void *);
    s32 fn_80107874(void *, void *);
    void fn_80107B54(void *, u32 *, u8);
    u8 *fn_80107D64(void *, u8 *, u8 *, s32, s32, void *);
    void fn_80184750(void *, s32, s32, s32);
    s32 fn_801A1CC8(void);
    void strcpy(void *, void *);
    extern u8 lbl_802738F8[];
    extern u8 lbl_8028F2E0[];
    extern u16 lbl_802B14E4[];
    extern u8 lbl_802CA518[];
    extern u32 lbl_80367110;
    u8 sp8[0x68];
    void *self;
    u32 arg1b;
    s32 mode_local;
    s32 nibble;
    void *base;
    s32 count;
    u8 *entry;
    s32 i;
    void *obj;
    void *unit;
    u8 *src;
    u8 *dst;
    u8 t;
    u8 *p;
    u8 last;
    void *tmp;

    self = path;
    arg1b = defer;
    mode_local = mode;
    ConsolePrintf((const char *)(lbl_802738F8 + 0x33), self);
    if (fn_8000D354(self) != 0) {
        nibble = fn_801A1CC8() & 0xF;
        if (lbl_80367110 & 1) {
            arg1b = 0;
        }
        if (arg1b == 0) {
            base = fn_800C45B8(-0x6A40, lbl_802738F8 + 0x46, 0);
            count = fn_80107874(self, base);
            if (count > 0) {
                entry = (u8 *)base;
                i = 0;
                while (i < count) {
                    if (mode_local == 2) {
                        goto case2;
                    }
                    if (mode_local >= 2) {
                        goto check4;
                    }
                    if (mode_local == 0) {
                        goto case0;
                    }
                    if (mode_local >= 0) {
                        goto case1;
                    }
                    goto after_sw;
                check4:
                    if (mode_local >= 4) {
                        goto after_sw;
                    }
                case0:
                    if ((u8)(s32)fn_80107468(entry) != 0) {
                        src = fn_80107D64(*(void **)(entry + 4), entry + 0xA, entry + 0xB, 1, count, base);
                        dst = entry + 0xC;
                        if (src != 0) {
                        copy0:
                            t = *src;
                            if (t == 0x10) {
                                goto copy0_done;
                            }
                            *dst = t;
                            dst += 1;
                            src += 1;
                            goto copy0;
                        copy0_done:
                            ;
                        }
                        *dst = 0x10;
                    }
                    goto after_sw;
                case1:
                    if ((u8)(s32)fn_80107468(entry) != 0) {
                        entry[0xA] = entry[0x8];
                        entry[0xB] = entry[0x9];
                        entry[0xC] = 0x10;
                    }
                    goto after_sw;
                case2:
                    obj = *(void **)entry;
                    {
                        u32 *buf = (u32 *)sp8;
                        *(s32 *)(sp8 + 0x10) = 0;
                        sp8[0x30] = 0;
                        *(s32 *)(sp8 + 0x48) = 0;
                        *(s32 *)(sp8 + 0x14) = 0;
                        sp8[0x31] = 0;
                        *(s32 *)(sp8 + 0x4C) = 0;
                        *(s32 *)(sp8 + 0x18) = 0;
                        sp8[0x32] = 0;
                        *(s32 *)(sp8 + 0x50) = 0;
                        *(s32 *)(sp8 + 0x1C) = 0;
                        sp8[0x33] = 0;
                        *(s32 *)(sp8 + 0x54) = 0;
                        *(s32 *)(sp8 + 0x20) = 0;
                        sp8[0x34] = 0;
                        *(s32 *)(sp8 + 0x58) = 0;
                        *(s32 *)(sp8 + 0x24) = 0;
                        sp8[0x35] = 0;
                        *(s32 *)(sp8 + 0x5C) = 0;
                        *(s32 *)(sp8 + 0x28) = 0;
                        sp8[0x36] = 0;
                        *(s32 *)(sp8 + 0x60) = 0;
                        *(s32 *)(sp8 + 0x2C) = 0;
                        sp8[0x37] = 0;
                        *(s32 *)(sp8 + 0x64) = 0;
                        fn_80107B54(entry, buf, entry[0x10D]);
                    }
                    unit = 0;
                    {
                        u8 id = *(u8 *)((u8 *)obj + 0x3C);
                        if (id != 0) {
                            if (id != 0) {
                                unit = (u8 *)lbl_802B14E4 + (id - 1) * 0x280;
                            }
                        } else if (!(entry[0x10C] & 1) && *(u32 *)sp8 != 0) {
                            unit = fn_80016BDC(*(void **)sp8);
                            if (unit != 0) {
                                *(u8 *)((u8 *)obj + 0x3C) = *(u8 *)((u8 *)unit + 0x198);
                            }
                        }
                    }
                    if (unit != 0 && (*(u32 *)((u8 *)unit + 0x1A0) & 0x9D)) {
                        unit = 0;
                    }
                    *(void **)(entry + 4) = unit;
                    if (unit != 0) {
                        src = fn_80107D64(*(void **)(entry + 4), entry + 0xA, entry + 0xB, 1, count, base);
                        dst = entry + 0xC;
                        if (src != 0) {
                        copy2:
                            t = *src;
                            if (t == 0x10) {
                                goto copy2_done;
                            }
                            *dst = t;
                            dst += 1;
                            src += 1;
                            goto copy2;
                        copy2_done:
                            ;
                        }
                        *dst = 0x10;
                    }
                after_sw:
                    if (*(void **)(entry + 4) != 0) {
                        fn_8003816C(*(void **)(entry + 4), entry[0xA], entry[0xB]);
                    }
                    obj = *(void **)(entry + 4);
                    if (obj != 0) {
                        if (nibble != 0) {
                            fn_80184750(obj, nibble, 0, 0);
                        } else {
                            s32 ch;
                            p = entry + 0xC;
                            ch = 0x10;
                            last = 0x10;
                            goto scan_chk;
                        scan_lp:
                            ch = t;
                            last = t;
                            p += 1;
                        scan_chk:
                            t = *p;
                            if (t != 0x10) {
                                goto scan_lp;
                            }
                            fn_80184750(obj, ch, 0, 0);
                        }
                        fn_8004FE98(obj, 0);
                    }
                    i += 1;
                    entry += 0x110;
                }
            }
            fn_800C4588(base);
            fn_8002297C(lbl_802CA518);
            fn_800163F8();
            fn_80016180();
            fn_800C1BDC();
        } else {
            tmp = fn_8000CAA0(lbl_8028F2E0, arg1b);
            strcpy((u8 *)tmp + 0x30, self);
            *(u8 *)((u8 *)tmp + 0x60) = (u8)mode_local;
            *(u8 *)((u8 *)tmp + 0x64) = (u8)nibble;
        }
    }
}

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
s32 fn_8010D384(void *arg0, s32 arg1, u8 (*arg2)(void *));
#pragma use_lmw_stmw on
s32 fn_8010D984(void *arg0, s32 arg1, u8 (*arg2)(void *));
#pragma use_lmw_stmw reset

#pragma opt_propagation off
s32 fn_8010DFC0(void *arg0, s32 arg1, u8 (*arg2)(void *));
#pragma use_lmw_stmw on
u32 fn_8010E3F0(void *arg0, s32 arg1);

s32 fn_8010E804(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
s32 fn_8010EA20(void *arg0, s32 arg1, u8 (*arg2)(void *));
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
