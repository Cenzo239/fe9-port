// Segment 0x800aacdc-0x800ab73c of fepor unit text_800A9488 (tools/carve.py).
/* Functions from 0x800A9488 to 0x800AD1F4, found by decomp-toolkit. */
#include "common.h"
#pragma cplusplus on
extern "C" void fn_8001C76C(void *);
extern "C" void fn_8001C5F8(void *, s32);
struct ItemABA {
    u32 unk0, unk4;
    ItemABA() { fn_8001C76C(this); }
    ~ItemABA() { fn_8001C5F8(this, -1); }
};
#pragma cplusplus reset

#pragma use_lmw_stmw on

typedef struct {
    u8 flag : 1;
    u8 unk : 7;
} Entry9Bits;

static inline void *fn_800AA794_helper(void) {
    extern u8 lbl_802B14E4[101760];
    extern u8 lbl_802CA518[151280];
    extern u8 lbl_80330708[1400];
    s8 sx = *(float *)&lbl_80330708[0x524];
    s8 sy = *(float *)&lbl_80330708[0x528];
    u8 id = lbl_802CA518[sx + (sy << 6) + 0xD];
    if (id != 0) {
        return &lbl_802B14E4[(id - 1) * 0x280];
    }
    return NULL;
}

void *fn_800A9488(void);


s32 fn_800A9498(void);


s32 fn_800A94A0(void);


s32 fn_800A94A8(void);


s32 fn_800A94B0(void);


s32 fn_800A94B8(void);
#pragma cplusplus on
extern "C" void fn_800A94C0(void *arg0);
#pragma cplusplus reset

void *fn_800A9638(void);


s32 fn_800A9648(void);


void *fn_800A9670(void);


s32 fn_800A9680(void);


void *fn_800A96A8(void);


s32 fn_800A96B8(void);


s32 fn_800A96C0(void);


s32 fn_800A96C8(void);


s32 fn_800A96D0(void);


s32 fn_800A96D8(void);


s32 fn_800A9710(void);
#pragma cplusplus on
extern "C" M2C_UNK fn_800072B0(s32 *, s32 *, s32 *, s32 *, s32, s32, s32);
extern "C" M2C_UNK fn_800075D8();
extern "C" M2C_UNK fn_800077D8(f32, f32, f32, f32);
extern "C" M2C_UNK fn_80007884();
extern "C" M2C_UNK fn_80007898(M2C_UNK);
extern "C" M2C_UNK fn_80009B8C(M2C_UNK);
extern "C" M2C_UNK fn_80009D74(f32, f32, f32, f32);
extern "C" M2C_UNK fn_8000A174(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8000A248();
extern "C" M2C_UNK fn_8000A258();
extern "C" void fn_8001019C(s32, s32, s32, void *, ...);
extern "C" void fn_800A9728(M2C_UNK arg0, void *arg1);


extern "C" void fn_800A9950(void *unused, void *node);
#pragma cplusplus on
#pragma cplusplus reset
#pragma cplusplus reset

void *fn_800A9AFC(void);


s32 fn_800A9B0C(void);
#pragma cplusplus on
extern "C" void fn_800A9B38(void *unused, void *parent, void *item);
#pragma cplusplus reset

void *fn_800A9C5C(void);


s32 fn_800A9C6C(s32 unused, void *arg1);


void *fn_800A9C9C(void);


s32 fn_800A9CAC(void);


void *fn_800A9CE0(void);


s32 fn_800A9CF0(void);


void *fn_800A9D24(void);


s32 fn_800A9D34(void);


void *fn_800A9D90(void);


s32 fn_800A9DA0(void);


void *fn_800A9DC8(void);


s32 fn_800A9DD8(void);


void *fn_800A9E00(void);


s32 fn_800A9E10(void *arg0);


void fn_800A9EA0(void *arg0, void *parent, void *item);
#pragma cplusplus on
#pragma cplusplus reset


s32 fn_800AA078(void *arg0);


void fn_800AA134(void);


void fn_800AA15C(void);


u32 *fn_8000C0C0(u32 arg0);
s32 fn_800AA188(void);


void fn_800AA1CC(void);


void fn_800AA208(void);


void fn_800AA244(void);


s32 fn_800AA268(void *arg0);


void fn_800AA27C(void *arg0);



s32 fn_800AA288(s32 arg0);

s32 fn_800AA304(s8 arg0, s8 arg1);


void fn_800AA3C0(void);


/* Build and show the selected unit's move-range overlay (refresh or first setup). */
void fn_800AA4F8(void *unit);


void *fn_800AA5F0(void *unit);


s32 fn_800AA76C(s32 arg0, s32 arg1, s32 arg2);


void *fn_800AA794(void);


void fn_800AA80C(void *arg0);
#pragma use_lmw_stmw on
#pragma opt_strength_reduction off
void fn_800AA89C(void *arg0);
#pragma opt_strength_reduction reset
#pragma use_lmw_stmw reset

void fn_800AAB3C(void *arg0);


void fn_800AAC64(void *arg0);
void fn_800AACDC(void *unit)
{
    void fn_800227F8(void *, s32);
    void fn_80022FD8(void *, s32);
    void fn_80022748(void *, s32);
    void fn_800213D0(void *, u8, u8, s32, s32, s32);
    s8 fn_8003A398(void *);
    void fn_80022DAC(void *, s32, s32);
    void *fn_80019E24(s32);
    u8 fn_80105BC0(void *, s32);
    s32 fn_8001DDBC(void *);
    void fn_8002011C(void *, s32, s32, s32, s32);
    void fn_8001EF80(void *, s32, s32, s32);
    s32 fn_8010FF88(void *);
    void fn_800AA89C(void *);
    extern u8 lbl_802CA518[];
    extern u8 lbl_8032BB58[];

    u8 *list;
    void *self;
    u8 *entry;
    register long i;
    u8 minRange;
    u8 y;
    u8 x;
    void *item;

    self = unit;
    fn_80022FD8(lbl_802CA518, 5);
    fn_800227F8(lbl_802CA518, *(s32 *)((u8 *)self + 0x18C));
    fn_80022748(lbl_802CA518, *(s32 *)((u8 *)self + 0x190));
    list = (u8 *)(u32)((u8 *)self)[0x19F];
    entry = (u8 *)(u32)((u8 *)self)[0x19E];
    fn_800213D0(lbl_802CA518, (u32)entry, (u32)list, fn_8003A398(self), 0, 0);
    fn_80022FD8(lbl_802CA518, 6);
    fn_80022DAC(lbl_802CA518, 8, 0);

    if ((u8)fn_80105BC0((u8 *)self + 0x1BC, 0x4F) != 0) {
        entry = lbl_8032BB58;
        i = 0;
        list = entry;
        for (; i < fn_8010FF88(list); entry += 8, i++) {
            if (entry[2] == 7) {
                if (*(s16 *)(lbl_802CA518 + 0x610E +
                    (((s8)entry[0] + ((s8)entry[1] << 6)) << 1)) >= 0 &&
                    entry[5] != 0) {
                    item = fn_80019E24(entry[4]);
                    minRange = ((u8 *)item)[0x1D];
                    y = entry[1];
                    x = entry[0];
                    fn_8002011C(lbl_802CA518, x, y, minRange,
                                        fn_8001DDBC(item));
                    fn_8001EF80(lbl_802CA518, entry[0], entry[1],
                                          entry[3]);
                }
            }
        }
    }

    fn_800AA89C(self);
    fn_80022FD8(lbl_802CA518, 5);
}
void fn_800AAE78(void *arg0, s8 arg1, s8 arg2, s8 arg3) {
    void *fn_8000CAA0(void *, void *);
    void *fn_80037BD0(void *, s32);
    void fn_8001C4FC(void *, void *);
    void fn_80091CD8(void *);
    void fn_8018DBD8(void);
    void fn_800256A0(void *, s32);
    void fn_8000C070(void*, u32);
    extern u8 lbl_8028CEF8[];
    extern void *lbl_802EF4C8[];
    extern u8 lbl_80312ACC[];
    extern u8 lbl_80330708[];
    extern void *lbl_80367240;
    typedef struct {
        u8 pad[0x28];
        s16 unk28;
        u8 pad2A[0x30 - 0x2A];
        void *unk30;
        void *unk34;
        s16 unk38;
        s16 unk3A;
        u8 unk3C;
        u8 unk3D;
        u8 unk3E;
        u8 unk3F;
        u8 pad40;
        u8 unk41;
        u8 unk42;
        u8 unk43;
        u8 unk44;
        u8 unk45;
    } Obj;
    long col;
    s32 row;
    u8 *entry;
    register u8 *rowPtr;
    u8 *base;
    u8 *scan;
    Obj *self;

    {
        void *ret;
        void **ef;
        void *w1;
        void *w0;
        ret = fn_8000CAA0(lbl_8028CEF8, arg0);
        ef = lbl_802EF4C8;
        col = 0;
        row = 0;
        w1 = ef[1];
        base = lbl_80312ACC;
        entry = base;
        w0 = ef[0];
        self = ret;
        self->unk30 = w0;
        rowPtr = base;
        self->unk34 = w1;
        self->unk3A = -1;
        self->unk38 = -1;
        self->unk43 = 0;
        self->unk41 = 0;
    }
    do {
        col = 0;
        entry = rowPtr;
        do {
            *(s16 *)entry = 0x1E;
            *(s16 *)(entry + 2) = (s16)(((col & 3) * 0x1C) + 0x71);
            if (row != 0) {
                *(s16 *)entry = (s16)(*(s16 *)entry + 0x118);
            }
            if (col >= 4) {
                *(s16 *)(entry + 2) = (s16)(*(s16 *)(entry + 2) + 0x88);
            }
            if (row != 0) {
                fn_8001C4FC(entry + 4, fn_80037BD0(self->unk34, col));
            } else {
                fn_8001C4FC(entry + 4, fn_80037BD0(self->unk30, col));
            }
            col += 1;
            entry += 0x10;
        } while (col < 8);
        row += 1;
        rowPtr += 0x80;
    } while (row < 2);
    self->unk44 = 0;
    fn_80091CD8(self->unk30);
    fn_80091CD8(self->unk34);
    rowPtr = base;
    for (row = 0; row < 2; row++, rowPtr += 0x80) {
        for (entry = rowPtr, col = 0; col < 8; entry += 0x10, col++) {
            if (col < 4 && self->unk44 != 0) {
                entry[0xC] = 0;
            } else {
                entry[0xC] = (*(s32 *)(entry + 4) != 0);
            }
        }
    }
    col = 0;
    entry = base;
    self->unk3C = 0;
    while (1) {
        if (col >= 8) {
            col = -1;
            break;
        }
        if (entry[0xC] != 0) {
            break;
        }
        entry += 0x10;
        col += 1;
    }
    self->unk3D = col;
    if ((s8)self->unk3D < 0) {
        col = 0;
        self->unk3C = 1;
        scan = base;
        while (1) {
            if (col >= 8) {
                col = -1;
                break;
            }
            if (scan[0x8C] != 0) {
                break;
            }
            scan += 0x10;
            col += 1;
        }
        self->unk3D = col;
    }
    self->unk3E = 0;
    self->unk3F = 0;
    fn_8018DBD8();
    lbl_80330708[0x51D] = 0xF;
    self->unk42 = 1;
    self->unk45 = arg1;
    if (arg2 >= 0) {
        self->unk42 = 0;
        self->unk41 = 0;
        for (row = 0; row < 2; row++, base += 0x80) {
            for (entry = base, col = 0; col < 8; entry += 0x10, col++) {
                if (col < 4 && self->unk44 != 0) entry[0xC] = 0;
                else entry[0xC] = (*(s32 *)(entry + 4) != 0);
            }
        }
        self->unk3C = arg2;
        self->unk3D = arg3;
        fn_8000C070(self, 1);
    }
}

#pragma use_lmw_stmw on
void fn_800AB2A4(void *arg0) {
    void *fn_8000CAA0(void *, void *);
    void *fn_80037BD0(void *, s32);
    void fn_8001C4FC(void *, void *);
    void fn_80091CD8(void *);
    void fn_8018DBD8(void);
    void fn_800256A0(void *, s32);
    void fn_8000C070(void*, u32);
    extern u8 lbl_8028CE90[];
    extern void *lbl_802EF4C8[];
    extern u8 lbl_80312ACC[];
    extern u8 lbl_80330708[];
    extern void *lbl_80367240;
    typedef struct {
        u8 pad[0x28];
        s16 unk28;
        u8 pad2A[0x30 - 0x2A];
        void *unk30;
        void *unk34;
        s16 unk38;
        s16 unk3A;
        u8 unk3C;
        u8 unk3D;
        u8 unk3E;
        u8 unk3F;
        u8 pad40;
        u8 unk41;
        u8 unk42;
        u8 unk43;
        u8 unk44;
        u8 unk45;
    } Obj;
    s32 r;
    u8 *rp;
    u8 *b;
    Obj *s;
    s32 c;
    u8 *e;

    {
        void *ret;
        void **ef;
        void *w1;
        void *w0;
        ret = fn_8000CAA0(lbl_8028CE90, arg0);
        ef = lbl_802EF4C8;
        r = 0;
        w1 = ef[1];
        rp = lbl_80312ACC;
        w0 = ef[0];
        s = ret;
        s->unk30 = w0;
        b = rp;
        s->unk34 = w1;
        s->unk3A = -1;
        s->unk38 = -1;
        s->unk43 = r;
        s->unk41 = r;
    }
    do {
        c = 0;
        e = rp;
        do {
            *(s16 *)e = 0x1E;
            *(s16 *)(e + 2) = (s16)(((c & 3) * 0x1C) + 0x71);
            if (r != 0) {
                *(s16 *)e = (s16)(*(s16 *)e + 0x118);
            }
            if (c >= 4) {
                *(s16 *)(e + 2) = (s16)(*(s16 *)(e + 2) + 0x88);
            }
            if (r != 0) {
                fn_8001C4FC(e + 4, fn_80037BD0(s->unk34, c));
            } else {
                fn_8001C4FC(e + 4, fn_80037BD0(s->unk30, c));
            }
            c += 1;
            e += 0x10;
        } while (c < 8);
        r += 1;
        rp += 0x80;
    } while (r < 2);
    s->unk44 = 0;
    fn_80091CD8(s->unk30);
    fn_80091CD8(s->unk34);
    rp = b;
    for (r = 0; r < 2; r++, rp += 0x80) {
        for (e = rp, c = 0; c < 8; e += 0x10, c++) {
            if (c < 4 && s->unk44 != 0) {
                e[0xC] = 0;
            } else {
                e[0xC] = (*(s32 *)(e + 4) != 0);
            }
        }
    }
    c = 0;
    e = b;
    s->unk3C = 0;
    while (1) {
        if (c >= 8) {
            c = -1;
            break;
        }
        if (e[0xC] != 0) {
            break;
        }
        e += 0x10;
        c += 1;
    }
    s->unk3D = c;
    if ((s8)s->unk3D < 0) {
        c = 0;
        s->unk3C = 1;
        while (1) {
            if (c >= 8) {
                c = -1;
                break;
            }
            if (b[0x8C] != 0) {
                break;
            }
            b += 0x10;
            c += 1;
        }
        s->unk3D = c;
    }
    s->unk3E = 0;
    s->unk3F = 0;
    fn_8018DBD8();
    lbl_80330708[0x51D] = 0xF;
    s->unk42 = 1;
    s->unk28 = 4;
    s->unk45 = 0x9A;
    if (*((u8 *)lbl_802EF4C8 + 8) == 0x28) {
        fn_800256A0(lbl_80367240, 0x100);
        s->unk3C = 0;
        s->unk3D = *((u8 *)lbl_802EF4C8 + 0xA);
        fn_8000C070(s, 3);
    }
}

void fn_800AB5DC(void *arg0) {
void fn_800931E4(void*,u8,void*);
void fn_800931B0(void*,u8,void*);
s8 fn_80037E00(void*);
void fn_800951D0(void*,s32);
void fn_80037CCC(void*);
void fn_8001D580(void*);
extern u8 lbl_802EF4C8[];
extern u8 lbl_8036723A;
extern u8 lbl_80312ACC[];
s32 col;
u8 *entry;
s32 rowIndex;
u8 *other;
s32 slot;
u8 *base;
u8 *self;
u8 zero;
self=arg0;
if(self[0x43]==0) {
lbl_802EF4C8[8]=0x23;
lbl_8036723A=9;
} else {
base=lbl_80312ACC;
for(slot=0,entry=base;slot<4;++slot,entry+=0x10) {
fn_800931E4(*(void**)(self+0x30),(u8)slot,entry+4);
other=base+((slot+4)*0x10);
fn_800931B0(*(void**)(self+0x30),(u8)slot,other+4);
fn_800931E4(*(void**)(self+0x34),(u8)slot,entry+0x84);
fn_800931B0(*(void**)(self+0x34),(u8)slot,other+0x84);
}
if(fn_80037E00(*(void**)(self+0x30))<0) fn_800951D0(*(void**)(self+0x30),-1);
fn_80037CCC(*(void**)(self+0x30));
if(fn_80037E00(*(void**)(self+0x34))<0) fn_800951D0(*(void**)(self+0x34),-1);
fn_80037CCC(*(void**)(self+0x34));
lbl_8036723A=5;
}
self[0x42]=2;
entry=lbl_80312ACC;
rowIndex=0;
*(u16*)(self+0x28)=4;
zero=0;
for(;rowIndex<2;++rowIndex,entry+=0x80) {
for(slot=0,other=entry;slot<8;++slot,other+=0x10) {
fn_8001D580(other+4);
other[0xC]=zero;
}
}
}

void fn_800AB73C(void *);


void fn_800AB75C(void *arg0);
#pragma cplusplus on
#pragma opt_strength_reduction off
extern "C" void *fn_8001C4FC(void *, void *);
extern "C" void fn_8001D580(void *);
#pragma cplusplus off
void fn_800ABA3C(void);

void fn_800ABE74(void *arg0);


void fn_800AC0C0(void *arg0);
#pragma global_optimizer off
void fn_800AC400(u8 *arg0);
#pragma global_optimizer on
void fn_800AC5DC(void *arg0);
#pragma opt_common_subs off
void fn_800AC810(void *arg0);

void fn_800ACBD8(void *arg0);
#pragma optimization_level reset
void fn_800ACCF8(void *);
#pragma use_lmw_stmw on
void fn_800ACD18(void *arg0);
#include "common.h"

#pragma use_lmw_stmw on

extern u8 lbl_80312ACC[];
