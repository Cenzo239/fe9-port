// Segment 0x80109ce8-0x8010a4d4 of fepor unit text_80109CE8 (tools/carve.py).
// Cut from fepor-decomp unit auto__text_8010554C.c (tools/cut_fepor.py).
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

static inline void Cycler_Draw(struct UnkCycler *outer, f32 pos) {
    s32 i;
    s32 rem;
    f32 f1_2;

    if (outer->unk5 == 0) {
        for (i = outer->unk4 - 1; i >= 0; i--) {
            outer->unk14[i]->v1(0xFF);
        }
    } else if (outer->unk5 == 2) {
        i = (s32)pos;
        rem = (i + 1) % outer->unk4;
        f1_2 = (255.99f) * (pos - (f32)i);
        if (f1_2 != (0.0f)) {
            outer->unk14[rem]->v1((s32)f1_2);
        }
        outer->unk14[i]->v1(0xFF);
    } else if (outer->unk5 == 1) {
        outer->unk14[(s32)pos]->v1(0xFF);
    }
}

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
#pragma push
#pragma optimization_level 4
void fn_80106290(u8 *arg0);
#pragma pop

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

static inline void Dispos_GetAvgPos_inline(void *name, s8 *outX, s8 *outY) {
    u32 fn_8000D2BC(void *);
    u8 fn_8001B940(u32 *);
    u32 fn_8001B894(u32 *);
    void fn_80107B54(u32 *, u32 *, u8);
    u8 parsed[0x68];
    u8 new_var2;
    u32 header;
    u32 cursor;
    u8 new_var;
    u32 data;
    u8 flags;
    u8 countByte;
    s32 sumX = 0;
    s32 sumY = 0;
    s32 count;
    header = fn_8000D2BC(name);
    if (!header) {
        data = 0;
    } else {
        countByte = fn_8001B940(&header);
        switch (fn_8001B940(&header)) {
        case 2:
            flags = 0;
            break;
        case 3:
            fn_8001B940(&header);
            flags = fn_8001B940(&header);
            fn_8001B894(&header);
            break;
        case 4:
            fn_8001B940(&header);
            flags = fn_8001B940(&header);
            break;
        }
        header = (header + 3) & (~3);
        data = header;
    }
    cursor = data;
    if (data) {
        s32 i;
        count = countByte;
        for (i = 0; i < 8; i++) {
            *((u32 *)((parsed + 0x10) + (i * 4))) = 0;
            parsed[0x30 + i] = 0;
            *((u32 *)((parsed + 0x48) + (i * 4))) = 0;
        }
        for (i = 0; i < count; i++) {
            fn_80107B54(&cursor, (u32 *)parsed, flags);
            sumX += (s8)parsed[0xD];
            new_var2 = parsed[0xE];
            sumY += (s8)new_var2;
        }
        *outX = sumX / count;
        *outY = sumY / count;
    }
}

#pragma use_lmw_stmw on
void fn_801069A0(u8 *arg0);
#pragma push
#pragma optimization_level 4
u8 fn_80106BCC(void *name);
#pragma pop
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
#pragma push
#pragma opt_propagation off
void fn_80107294(void *name, s32 arg1);
#pragma pop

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


s32 fn_80107D64(void *arg0, s8 *arg1, s8 *arg2, u8 arg3, s32 arg4, void *arg5);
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
#pragma push
#pragma cplusplus on
#pragma optimization_level 4
#pragma common_subs off
void fn_80108CB8(void *arg0);
#pragma pop
#pragma cplusplus reset
void fn_80108F38(void);


void fn_80108F58(void *arg0);


void fn_80108FA8(s8 *);


void fn_80109020(u8 *arg0);


s32 fn_801090C0(s8 *arg0);


void fn_8010913C(void *arg0);


void *fn_80109180(s32 arg0, u32 arg1);
#pragma cplusplus on
extern "C" void fn_801091D8(void *arg0);
#pragma cplusplus reset
void fn_80009B80(s8 arg0);
void fn_80009B8C(s8 arg0);
void fn_80009C20(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8);
#pragma push
#pragma optimization_level 3
void fn_80109244(struct Arg0 *arg0);
#pragma pop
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
#pragma global_optimizer off
void fn_80109B54(void *arg0, f32 farg0);
#pragma global_optimizer on
f32 fn_80109BA8(void *arg0);


void fn_80109BB4(void *arg0, u8 arg1);


void fn_80109C1C(void *arg0, u8 arg1);


void fn_80109C80(void *arg0, u8 arg1);


/* Process tick: ease the sound object's volume byte (+0x60), then clear when done. */
void fn_80109CE8(void *proc) {
    f32 fn_800067BC(M2C_UNK, f32, f32, f32, f32);
    M2C_UNK fn_8000C188(void *);
    void *sound;

    sound = M2C_FIELD(proc, void **, 0x30);
    M2C_FIELD(proc, s32 *, 0x34) = (s32)(M2C_FIELD(proc, s32 *, 0x34) + 1);
    M2C_FIELD(sound, s8 *, 0x60) = (s8)fn_800067BC(
        0,
        (f32)M2C_FIELD(proc, s32 *, 0x3C),
        (f32)M2C_FIELD(proc, s32 *, 0x40),
        (f32)M2C_FIELD(proc, s32 *, 0x34),
        (f32)M2C_FIELD(proc, s32 *, 0x38));
    if ((s32)M2C_FIELD(proc, s32 *, 0x34) >= (s32)M2C_FIELD(proc, s32 *, 0x38)) {
        fn_8000C188(proc);
    }
}

void fn_80109DC0(void *arg0, u32 kind) {
    f32 width;
    f32 height;
    f32 x,y,cx,cy;
    u8 *image=*(u8**)(*(u8**)((u8*)arg0+0x30)+0x14);
    width=height=0.0f;
    switch(image[0]) {
    case 1:
        width=(f32)(*(u16*)(image+0x20)-*(u16*)(image+0x1C));
        height=(f32)(*(u16*)(image+0x22)-*(u16*)(image+0x1E));
        break;
    }
    x=608.0f-width; y=448.0f-height;
    cx=x/2.0f; cy=y/2.0f;
    switch(kind) {
case 1: *(f32*)((u8*)arg0+0x40)=0.0f; *(f32*)((u8*)arg0+0x44)=y; break;
case 2: *(f32*)((u8*)arg0+0x40)=cx; *(f32*)((u8*)arg0+0x44)=y; break;
case 3: *(f32*)((u8*)arg0+0x40)=x; *(f32*)((u8*)arg0+0x44)=y; break;
case 4: *(f32*)((u8*)arg0+0x40)=0.0f; *(f32*)((u8*)arg0+0x44)=cy; break;
case 5: *(f32*)((u8*)arg0+0x40)=cx; *(f32*)((u8*)arg0+0x44)=cy; break;
case 6: *(f32*)((u8*)arg0+0x40)=x; *(f32*)((u8*)arg0+0x44)=cy; break;
case 7: *(f32*)((u8*)arg0+0x40)=0.0f; *(f32*)((u8*)arg0+0x44)=0.0f; break;
case 8: *(f32*)((u8*)arg0+0x40)=cx; *(f32*)((u8*)arg0+0x44)=0.0f; break;
case 9: *(f32*)((u8*)arg0+0x40)=x; *(f32*)((u8*)arg0+0x44)=0.0f; break;
    }
}

void fn_80109EEC(void *arg0) {
    f32 zero;
    void *temp_r4;
    u8 *temp_r6;
    s32 kind;
    f32 t;
    f32 scale;

    zero = (0.0f);
    temp_r4 = *(void **)((u8 *)arg0 + 0x30);
    *(f32 *)((u8 *)arg0 + 0x50) = zero;
    *(f32 *)((u8 *)arg0 + 0x4C) = zero;
    temp_r6 = *(u8 **)((u8 *)temp_r4 + 0x14);
    kind = temp_r6[0];
    switch (kind) {
    case 1:
        *(f32 *)((u8 *)arg0 + 0x4C) = (f32)(s32)(*(u16 *)(temp_r6 + 0x20) - *(u16 *)(temp_r6 + 0x1C));
        *(f32 *)((u8 *)arg0 + 0x50) = (f32)(s32)(*(u16 *)(temp_r6 + 0x22) - *(u16 *)(temp_r6 + 0x1E));
        break;
    }
    t = *(f32 *)((u8 *)arg0 + 0x4C);
    *(f32 *)((u8 *)arg0 + 0x4C) = t * (scale = (0.5f));
    t = *(f32 *)((u8 *)arg0 + 0x50);
    *(f32 *)((u8 *)arg0 + 0x50) = t * scale;
}

#pragma push
#pragma cplusplus on
#pragma optimization_level 4
#pragma opt_strength_reduction off
/* Each element is constructed in place by an inline placement `new` (vtable at +4); only
   the construction is guarded, the type and size bytes are stored after it (the draft
   guarded them too). */
extern "C" void fn_80109F88(void *arg0, void *arg1) {
    void *fn_8000D2BC(void *);
    void fn_801FDA70(void *);
    void fn_801FCC68(void *);
    void fn_801FC6E0(void *, f32);
    void fn_801FC634(void *, f32);
    extern u32 lbl_8028F594[];
    extern u32 lbl_8028F5E4[];
    extern u32 lbl_8028FEEC[];
    extern u32 lbl_8028F5BC[];
    extern u32 lbl_8028F5A8[];
    extern u32 lbl_8028F3F8[];
    extern u32 lbl_8028F5D0[];
    struct Obj {
        u8 pad[4];
        virtual void v0();
    };
    f32 one;
    f32 zerof;
    s32 var_r31;
    void *temp_r30;
    void *var_r29;
    u8 *temp_r3;
    u8 temp_r0;
    u8 *temp_r6;
    f32 scale;
    f32 *p;
    u8 temp_r0_3;
    u8 temp_r4;
    void *temp_r3_3;

    one = (0.0f);
    zerof = (1.0f);
    *(f32 *)((u8 *)arg0 + 0x48) = one;
    *(f32 *)((u8 *)arg0 + 0x44) = one;
    *(f32 *)((u8 *)arg0 + 0x40) = one;
    *(f32 *)((u8 *)arg0 + 0x50) = one;
    *(f32 *)((u8 *)arg0 + 0x4C) = one;
    *(f32 *)((u8 *)arg0 + 0x58) = zerof;
    *(f32 *)((u8 *)arg0 + 0x54) = zerof;
    *(f32 *)((u8 *)arg0 + 0x5C) = one;
    *((u8 *)arg0 + 0x60) = 0xFF;
    *((u8 *)arg0 + 0x61) = 0x80;
    *(void **)((u8 *)arg0 + 0x30) = fn_8000D2BC(arg1);
    var_r31 = 0;
    temp_r30 = *(void **)((u8 *)arg0 + 0x30);
    var_r29 = temp_r30;
    while (var_r31 < (s32)*((u8 *)temp_r30 + 4)) {
        temp_r3 = (u8 *)*(void **)((u8 *)var_r29 + 0x14);
        temp_r0 = temp_r3[0];
        switch ((s32)temp_r0) {
        case 1:
            if (temp_r3) {
                *(void **)(temp_r3 + 4) = lbl_8028F594;
                *(void **)(temp_r3 + 4) = lbl_8028F5E4;
            }
            temp_r3[0] = temp_r0;
            temp_r3[1] = 0x24;
            break;
        case 2:
            if (temp_r3) {
                *(void **)(temp_r3 + 4) = lbl_8028F594;
                *(void **)(temp_r3 + 4) = lbl_8028FEEC;
            }
            temp_r3[0] = temp_r0;
            temp_r3[1] = 0x28;
            break;
        case 3:
            if (temp_r3) {
                *(void **)(temp_r3 + 4) = lbl_8028F594;
                *(void **)(temp_r3 + 4) = lbl_8028F5BC;
            }
            temp_r3[0] = temp_r0;
            temp_r3[1] = 0x18;
            break;
        case 4:
            if (temp_r3) {
                *(void **)(temp_r3 + 4) = lbl_8028F594;
                *(void **)(temp_r3 + 4) = lbl_8028F5A8;
            }
            temp_r3[0] = temp_r0;
            temp_r3[1] = 0x14;
            break;
        case 5:
            if (temp_r3) {
                *(void **)(temp_r3 + 4) = lbl_8028F594;
                *(void **)(temp_r3 + 4) = lbl_8028F3F8;
            }
            temp_r3[0] = temp_r0;
            temp_r3[1] = 0x20;
            break;
        case 6:
            if (temp_r3) {
                *(void **)(temp_r3 + 4) = lbl_8028F594;
                *(void **)(temp_r3 + 4) = lbl_8028F5E4;
                *(void **)(temp_r3 + 4) = lbl_8028F5D0;
            }
            temp_r3[0] = temp_r0;
            temp_r3[1] = 0x34;
            break;
        }
        ((Obj *)*(void **)((u8 *)var_r29 + 0x14))->v0();
        var_r29 = (u8 *)var_r29 + 4;
        var_r31 += 1;
    }
    switch ((s32)*((u8 *)*(void **)((u8 *)arg0 + 0x30) + 0xE)) {
    case 1:
        fn_801FDA70(arg0);
        break;
    case 2:
        fn_801FCC68(arg0);
        break;
    case 3:
        fn_801FC6E0(arg0, (-1.0f));
        break;
    case 4:
        fn_801FC634(arg0, (-1.0f));
        break;
    }
    temp_r3_3 = *(void **)((u8 *)arg0 + 0x30);
    *(f32 *)((u8 *)arg0 + 0x50) = (0.0f);
    *(f32 *)((u8 *)arg0 + 0x4C) = (0.0f);
    temp_r6 = *(u8 **)((u8 *)temp_r3_3 + 0x14);
    switch ((s32)temp_r6[0]) {
    case 1:
        *(f32 *)((u8 *)arg0 + 0x4C) = (f32)(s32)(*(u16 *)(temp_r6 + 0x20) - *(u16 *)(temp_r6 + 0x1C));
        *(f32 *)((u8 *)arg0 + 0x50) = (f32)(s32)(*(u16 *)(temp_r6 + 0x22) - *(u16 *)(temp_r6 + 0x1E));
        break;
    }
    scale = (0.5f);
    p = (f32 *)((u8 *)arg0 + 0x4C);
    *p = *p * scale;
    p = (f32 *)((u8 *)arg0 + 0x50);
    *p = *p * scale;
    temp_r0_3 = *((u8 *)*(void **)((u8 *)arg0 + 0x30) + 0xC);
    if (temp_r0_3 != 0 && temp_r0_3 != 0xFF) {
        *((u8 *)arg0 + 0x61) = (u8)((temp_r0_3 >> 1) + 1);
    }
    *(f32 *)((u8 *)arg0 + 0x3C) = (0.0f);
    temp_r4 = *((u8 *)*(void **)((u8 *)arg0 + 0x30) + 4);
    if (temp_r4 == 1 || (0.0f) == *(f32 *)((u8 *)*(void **)((u8 *)arg0 + 0x30) + 8)) {
        *(f32 *)((u8 *)arg0 + 0x34) = (1.0f);
        *(f32 *)((u8 *)arg0 + 0x38) = (0.0f);
    } else {
        *(f32 *)((u8 *)arg0 + 0x34) = (f32)(u32)temp_r4;
        *(f32 *)((u8 *)arg0 + 0x38) = *(f32 *)((u8 *)arg0 + 0x34) / ((60.0f) * *(f32 *)((u8 *)*(void **)((u8 *)arg0 + 0x30) + 8));
    }
}
#pragma push
#pragma optimization_level 4
#pragma opt_dead_assignments off
struct UiPackedColor {
    u32 value;
    UiPackedColor() {}
    UiPackedColor(u32 v) : value(v) {}
    UiPackedColor(u8 r, u8 g, u8 b, u8 a) : value((r << 24) + ((g << 16) + (b << 8) + a)) {}
    UiPackedColor(const UiPackedColor &v) : value(v.value) {}
};
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
extern "C" void fn_8010A330(void *arg0) {
    void fn_8000A258(void);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_80007790(f32, f32, f32, f32);
    void fn_800075D8(void);
    void fn_800072B0(s32 *, s32 *, s32 *, s32 *);
    void fn_80007884(void);
    UiPackedColor sp24, sp20, sp1C, sp18;
    UiPackedColor sp14, sp10, spC, sp8;
    u8 *p;

    p = (u8 *)arg0;
    fn_8000A258();
    fn_8000A174(0, 0x10);
    fn_8000A248();
    fn_80007898(3);
    fn_80007790(
        (f32)*(s16 *)(p + 8),
        (f32)*(s16 *)(p + 0xA),
        (f32)*(s16 *)(p + 0xC),
        (f32)*(s16 *)(p + 0xE)
    );
    fn_800075D8();
#if TARGET_PC /* the colours are read back byte by byte (r, g, b, a): keep the bytes in memory
   order, a big-endian word composed here was stored reversed (talk window fill: alpha in red) */
    sp18.value = p[0x10] + (p[0x11] << 8) + (p[0x12] << 16) + ((u32)p[0x13] << 24);
    sp1C.value = p[0x14] + (p[0x15] << 8) + (p[0x16] << 16) + ((u32)p[0x17] << 24);
    sp20.value = p[0x18] + (p[0x19] << 8) + (p[0x1A] << 16) + ((u32)p[0x1B] << 24);
    sp24.value = p[0x1C] + (p[0x1D] << 8) + (p[0x1E] << 16) + ((u32)p[0x1F] << 24);
#else
    sp18.value = (p[0x10] << 24) + (p[0x11] << 16) + (p[0x12] << 8) + p[0x13];
    sp1C.value = (p[0x14] << 24) + (p[0x15] << 16) + (p[0x16] << 8) + p[0x17];
    sp20.value = (p[0x18] << 24) + (p[0x19] << 16) + (p[0x1A] << 8) + p[0x1B];
    sp24.value = (p[0x1C] << 24) + (p[0x1D] << 16) + (p[0x1E] << 8) + p[0x1F];
#endif
    sp8.value = sp24.value;
    spC.value = sp20.value;
    sp10.value = sp1C.value;
    sp14.value = sp18.value;
    fn_800072B0((s32 *)&sp14, (s32 *)&sp10, (s32 *)&spC, (s32 *)&sp8);
    fn_80007884();
}
#pragma pop
#pragma cplusplus off

extern u16 lbl_80312060[32];
#pragma global_optimizer off
void fn_8010A4D4(void *arg0);
#pragma global_optimizer on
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
#pragma push
#pragma use_lmw_stmw on
#pragma optimization_level 3
s32 fn_8010B01C(void *arg0, s8 arg1, s8 arg2);
#pragma push
#pragma global_optimizer off
#pragma opt_lifetimes on
u8 fn_8010B30C(void *arg0, s16 arg1, s16 arg2);
#pragma pop

s32 fn_8010B60C(void *arg0, void *arg1);
#pragma push
#pragma optimization_level 4
#pragma opt_lifetimes off
u8 fn_8010B658(void *arg0);
#pragma pop
/* AI: pick a reachable approach tile and set the unit's move destination. */
u8 fn_8010B8E4(void *unit);
#pragma use_lmw_stmw on
u8 fn_8010BB74(void *arg0);
#pragma use_lmw_stmw reset

u8 fn_8010BDE0(s32 unit);
#pragma push
#pragma optimization_level 2
#pragma opt_lifetimes off
u8 fn_8010BEB8(void *arg0);
#pragma pop

static inline s8 Ai_GetHealAmount(void *unit, void *item, void *iid1, void *iid2) {
    void *fn_80019E04(void *);
    s8 fn_8003B2D0(void *);

    if (item == fn_80019E04(iid1)) {
        return 0xA;
    }
    if (item == fn_80019E04(iid2)) {
        return fn_8003B2D0(unit);
    }
    return 0;
}

static inline void *Ai_PickBetterHealItem(void *unit, void *best, void *slot) {
    s8 fn_8003B2D0(void *);
    s32 fn_80230BCC(s32);
    extern u8 lbl_80273B40[];
    s8 valBest;
    void *chosen;
    s8 temp;
    s8 valCur;

    chosen = best;
    valBest = Ai_GetHealAmount(unit, *(void **)best, (u8 *)lbl_80273B40 + 0x1D, &lbl_80273B40[0x2B]);
    temp = valBest;
    valCur = Ai_GetHealAmount(unit, *(void **)slot, &lbl_80273B40[0x1D], (u8 *)lbl_80273B40 + 0x2B);

    if (valBest != valCur) {
        s32 missing;
        s32 a;
        if (valBest > valCur) {
            temp = valCur;
            valCur = valBest;
            chosen = slot;
            slot = best;
        }
        missing = (s8)(fn_8003B2D0(unit) - ((u8 *)unit)[0x1A8]);
        a = fn_80230BCC(missing - valCur);
        if (fn_80230BCC(missing - temp) <= a) {
            return chosen;
        }
        return slot;
    }
    if (*(u8 *)((u8 *)best + 4) < *(u8 *)((u8 *)slot + 4)) {
        return best;
    }
    if (*(u8 *)((u8 *)best + 4) > *(u8 *)((u8 *)slot + 4)) {
        return slot;
    }
    return best;
}

#pragma optimization_level 2
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 fn_8010C244(void *arg0);
#pragma opt_lifetimes on
#pragma opt_strength_reduction on
#pragma use_lmw_stmw reset
#pragma optimization_level reset

s32 fn_8010C4B0(void *arg0);


/* Latch and return whether unit HP is below the AI low-HP threshold (hysteresis via flag bit0). */
s32 fn_8010C504(void *unit);
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_common_subs off
s32 fn_8010C674(void *arg0, s32 arg1, u8 (*arg2)(void *));
#pragma pop

s32 fn_8010CA94(void);


s32 fn_8010CA9C(void);


s32 fn_8010CAA4(void);


void fn_8010CAAC(void *, s32, u8 (*)(void *));
#pragma push
#pragma optimization_level 3
s32 fn_8010CACC(void *arg0, s32 arg1, u8 (*arg2)(void *));
#pragma pop

#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
s32 fn_8010CF28(s32 arg0, void *arg1, s16 *arg2, s16 *arg3);
#pragma opt_strength_reduction reset

void fn_8010D364(void *, s32, u8 (*)(void *));
#pragma push
#pragma optimization_level 4
s32 fn_8010D384(void *arg0, s32 arg1, u8 (*arg2)(void *));
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
s32 fn_8010D984(void *arg0, s32 arg1, u8 (*arg2)(void *));
#pragma pop

#pragma push
#pragma opt_common_subs off
s32 fn_8010DFC0(void *arg0, s32 arg1, u8 (*arg2)(void *));
#pragma pop
u32 fn_8010E3F0(void *self, s32 arg1);
#pragma optimization_level 3
s32 fn_8010E804(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
#pragma optimization_level reset
s32 fn_8010EA20(void *arg0, s32 arg1, u8 (*arg2)(void *));
#pragma opt_strength_reduction reset
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

void fn_8010EF34(void *, s32, u8 (*)(void *));


void fn_8010EF54(void *, s32, u8 (*)(void *));
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
s32 fn_8010EF74(void *arg0, s32 arg1, u8 (*arg2)(void *));
#pragma pop
s32 fn_8010F3F4(void *arg0, s16 arg1, s16 arg2, s16 *arg3, s16 *arg4);
#pragma opt_strength_reduction reset

u8 fn_8010F52C(void *arg0, s32 arg1);
#pragma cplusplus on
#pragma cplusplus reset


void fn_8010F970(void);


void *fn_8010F9BC(void *arg0, s8 arg1, s8 arg2, u8 arg3);


extern u8 lbl_803679E0;
extern M2C_UNK lbl_803679E4;
void fn_8001C5F8(void);
extern u8 lbl_8032BDDC[];
M2C_UNK *fn_8010FA2C(void *arg0);
#pragma opt_lifetimes off
void fn_8010FAA8(void);
#pragma opt_lifetimes reset
void fn_8010FB7C(s32 arg0, s32 arg1);


void fn_8010FBA8(s32 arg0, s32 arg1);


void fn_8010FBD4(void);


extern u8 lbl_8028F2D0[];
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8010FBD8(void *arg0);
#pragma pop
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
