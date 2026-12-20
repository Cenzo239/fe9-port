#include "m2c_prelude.h"

extern "C" {
typedef struct Ev { u8 pad[0xc]; u8 type; u8 pad2[7]; s16 x14, x16, x18, x1a, x1c, x1e; } Ev;
typedef struct Unit { u8 pad[0x188]; void *x188; } Unit;
Ev *fn_80013B60(Ev *);
s32 fn_800C273C(Ev *, u16);
void *fn_80019E8C(s32);
Unit *fn_801A46BC(void *);
u8 *fn_8000CAA0(void *, void *);
s32 fn_800BA96C(void);
s32 fn_800BA9BC(void);
s32 fn_800BFECC(Ev *);
extern u8 lbl_80330708[];
extern u8 lbl_80330EAC[];
extern u8 lbl_8028D544[];
extern u32 lbl_80367110;

}
static inline bool Check(Ev *e) {
    void *pid = fn_80019E8C(fn_800C273C(e, e->x14));
    Unit *u = fn_801A46BC(lbl_80330EAC);
    if (u == 0) return 0;
return u->x188 == pid;
}
static inline u8 Find(s32 type) {
    Ev *e;
    for (e = fn_80013B60(0); e != 0; e = fn_80013B60(e)) {
        if ((s32)e->type == type) {
            if (Check(e)) return 1;
        }
    }
    return 0;
}
extern "C" s32 fn_800BFB10(void) {
    if (fn_801A46BC(lbl_80330EAC) == 0) return 0;
    if (Find(0xb)) return 1;
    if (lbl_80330708[0x9f] >> 3 & 1) return 0;
    if (Find(0xa)) return 1;
    return fn_800BA96C();
}
extern "C" s32 fn_800BFCA8(void *proc) {
    u8 *p;
    s32 r;
    if (fn_801A46BC(lbl_80330EAC) == 0) return 0;
    if (Find(0xb)) {
        p = fn_8000CAA0(lbl_8028D544, proc);
        *(s32 *)(p + 0x34) = 0xb;
        *(void **)(p + 0x38) = fn_800BFECC;
        lbl_80367110 |= 4;
        return 1;
    }
    if (lbl_80330708[0x9f] >> 3 & 1) return 0;
    if (Find(0xa)) {
        p = fn_8000CAA0(lbl_8028D544, proc);
        *(s32 *)(p + 0x34) = 0xa;
        *(void **)(p + 0x38) = fn_800BFECC;
        lbl_80367110 |= 4;
        return 1;
    }
r = fn_800BA9BC() != 0;
    if (r) lbl_80367110 |= 4;
    return r;
}

/* in fn_800BFB10.cpp */
