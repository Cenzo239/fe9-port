// Segment 0x801a601c-0x801a6c18 of fepor unit text_801A55D4 (tools/carve.py).
// Cut from fepor-decomp unit auto__text_801A2AC4.c (tools/cut_fepor.py).
/* Functions from 0x801A2AC4 to 0x801A7D3C, found by decomp-toolkit. */
#include "common.h"
#if TARGET_PC /* the unit's status bytes 0x1A4/0x1A5 are written byte by byte (console order):
   a 16-bit read of the pair must be big-endian */
#define FE9_BE16(p) fe9_ld16(p)
#else
#define FE9_BE16(p) (*(u16 *)(p))
#endif

static inline s32 Battle_CollectStatus(void **members, s32 status) {
extern void *lbl_802CA264[25]; u8 fn_80105BC0(void *,s32);
void *node=lbl_802CA264[0]; s32 count=0;
while(node) { void *next=M2C_FIELD(node,void **,0x184);
if(fn_80105BC0((u8*)node+0x1bc,status) && count<3) members[count++]=node;
node=next;
} return count;
}
static inline u8 Battle_CrossInside(s32 *cross) {
if(cross[0]==0 && cross[1]==0) return 0;
if(cross[0]<=0 && cross[1]<=0 && cross[2]<=0) return 1;
if(cross[0]>=0 && cross[1]>=0 && cross[2]>=0) return 1;
return 0;
}
static inline u8 Battle_ItemReach(void *data) { if(data) return M2C_FIELD(data,u8 *,0x1d); return 0; }
static inline u8 Battle_ItemRange(void *data,void *unit) { u8 fn_8001DD54(void *,void *); if(data) return fn_8001DD54(data,unit); return 0; }

static inline u8 Battle_ItemClass(s32 unit) {
    u8 *item = *(u8 **)(unit + 0x28C);
    return item ? item[0x13] : 0xC;
}

void fn_801A2AC4(void);


s32 fn_801A2C30(s32 arg0);
#pragma global_optimizer off
s32 fn_801A2CC0(void);
#pragma global_optimizer reset
s32 fn_801A2D2C(s32 arg0);


extern u8 lbl_80297144[16];
void fn_801A2E3C(s32 arg0);


s32 fn_801A2E68(void *);


void fn_801A2EA0(s32 arg0);


s32 fn_801A2EEC(void);


s32 fn_801A2F54(s32 arg0);


/* Full-heal units on allegiance mask mode 2 (non-foe factions) and clear +0x1A4 status bits. */
void fn_801A2FE0(void);


s32 fn_801A30B8(void);


s32 fn_801A30C0(s32 arg0);


void fn_801A3164(s32 arg0);


s32 fn_801A3190(void *);


s32 fn_801A31C8(s32 arg0);


s32 fn_801A32C0(void *, u8 *);


s32 fn_801A32F8(s32 arg0);


/* Setup UI attacker/defender, roll hit, and start the map combat anim. */
s32 fn_801A3390(s32 parent);


/* Setup UI attacker/defender, roll hit (set battle+0x485 mid=5 on hit), and start map combat anim. */
s32 fn_801A3478(s32 parent);


/* Setup UI attacker/defender battle, roll hit, and start the map combat anim. */
s32 fn_801A3570(s32 parent);


s32 fn_801A3668(void *, u8 *);


s32 fn_801A36A0(s32 arg0);


extern u16 lbl_80330EAC[];
void fn_801A372C(void);


s32 fn_801A376C(void *, u8 *);


s32 fn_801A37A4(s32 arg0);


s32 fn_801A3978(s32 arg0);


s32 fn_801A3B08(void *, u8 *);


/* Dispatch a map-object IID to the matching map-anim process starter. */
void fn_801A3B40(void *iidDef, s32 parent, s32 extra);


/* Return base HP healed by a known potion/staff item def (10/20/80), or 0 if unrecognized. */
s32 fn_801A3E24(void *itemDef);
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_loop_invariants off
s32 fn_801A3F14(void *self);
#pragma pop
void fn_801A442C(void *arg0);


s32 fn_801A44AC(void *arg0,s32 arg1);


void *fn_801A4624(void *arg0);


void *fn_801A46BC(u8 *arg0);


void fn_801A4714(void *arg0, u8 arg1);


void fn_801A47B0(void *arg0, s32 arg1, s32 arg2);


void fn_801A48A4(s32 arg0);


void fn_801A4958(void *arg0);


void fn_801A49AC(void *arg0, u8 arg1);


void fn_801A4A24(s32 arg0, u8 arg1);
#pragma opt_common_subs off
void fn_801A4A88(u8 *obj, s32 a1);
#pragma opt_common_subs reset
void fn_801A4B40(u8 *obj, s8 a1);
#pragma opt_common_subs reset
void fn_801A4BE0(void *arg0);


/* Decide attack order (Vantage skill 0x29, doubles) and run rounds; award kill counts on death. */
void fn_801A4C8C(s32 battle);
#pragma opt_strength_reduction off
void fn_801A5008(s32 arg0);
#pragma opt_strength_reduction off
/* Run a full combat: init both sides, resolve rounds, clear hit tables, set result flags. */
void fn_801A5268(s32 battle, u8 arg1);


static inline u8 Battle_RollChance_801A55D4(s32 chance) {
    u8 fn_8000CE68(s32);
    extern u16 lbl_80330EAC[];
    if (*(u32 *)((u8 *)lbl_80330EAC + 0xCAC) & 0x4000) {
        return 0;
    }
    return fn_8000CE68(chance);
}

#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_801A55D4(void *arg0, void *arg1, void *arg2, s32 arg3);
#pragma push
#pragma optimization_level 3
#pragma opt_propagation off
#pragma push
#pragma opt_common_subs off
void fn_801A601C(s32 self, s32 u1, s32 u2, u8 flag) {
    u64 *fn_8001CB64(void *);
    void fn_80033E70(s32);
    void fn_80033E90(s32, s32);
    void fn_80034068(s32, s32, s32);
    s32 fn_8003B2D0(s32);
    u8 fn_80105BC0(s32, s32);
    void fn_801A859C(s32);
    void fn_801A8AF4(s32);
    void fn_801A8B48(s32, s32);
    void fn_801A8DA4(s32);
    void fn_801A8F14(s32, s32);
    void fn_801A8F80(s32, s32);

    extern s8 lbl_80297240[];
    extern u16 lbl_80330EAC[];

    void *p;
    s8 *row;
    u8 cur;
    u8 cls;


    if (!(*(u32 *)(self + 0xCAC) & 1)) {
        row = lbl_80297240;
        *(s16 *)(u1 + 0x2C2) = 0;
        *(s16 *)(u1 + 0x2C4) = 0;
        *(s16 *)(u2 + 0x2C2) = 0;
        *(s16 *)(u2 + 0x2C4) = 0;
        if (*(void **)(u1 + 0x28C) != NULL) {
            if (*(void **)(u2 + 0x28C) != NULL) {
                goto loop_test;
            }
        }
        goto after_table;
    loop_body:
        cls = Battle_ItemClass(u1);
        if (cls == (s8)cur) {
            cls = Battle_ItemClass(u2);
            if ((s32)cls == *(s8 *)(row + 1)) {
                *(s16 *)(u1 + 0x2C2) = *(s8 *)(row + 3);
                *(s16 *)(u1 + 0x2C4) = *(s8 *)(row + 2);
            }
        }
        cls = Battle_ItemClass(u2);
        if ((s32)cls == *(s8 *)(row + 0)) {
            cls = Battle_ItemClass(u1);
            if (*(s8 *)(row + 1) == (s32)cls) {
                *(s16 *)(u2 + 0x2C2) = *(s8 *)(row + 3);
                *(s16 *)(u2 + 0x2C4) = *(s8 *)(row + 2);
            }
        }
    loop_incr:
        row += 4;
    loop_test:
        cur = *(u8 *)row;
        if ((s8)cur >= 0) {
            goto loop_body;
        }
        if ((*fn_8001CB64((void *)(u1 + 0x28C)) & 0x80ULL) != 0) {
            *(s16 *)(u1 + 0x2C4) *= -1;
            *(s16 *)(u1 + 0x2C2) *= -1;
            *(s16 *)(u2 + 0x2C4) *= -1;
            *(s16 *)(u2 + 0x2C2) *= -1;
        }
        if ((*fn_8001CB64((void *)(u2 + 0x28C)) & 0x80ULL) != 0) {
            *(s16 *)(u2 + 0x2C4) *= -1;
            *(s16 *)(u2 + 0x2C2) *= -1;
            *(s16 *)(u1 + 0x2C4) *= -1;
            *(s16 *)(u1 + 0x2C2) *= -1;
        }
    }
 after_table:
    fn_801A8F80(u1, u2);
    if (!(*(u32 *)(self + 0xCAC) & 1)) {
        fn_801A8F80(u2, u1);
    }
    if (fn_80105BC0(u1 + 0x1BC, 0x41) == 0) {
        fn_801A8DA4(u1);
        if (!(*(u32 *)(self + 0xCAC) & 1)) {
            fn_801A8DA4(u2);
        }
    }
    if (!(*(u32 *)(self + 0xCAC) & 1)) {
        fn_801A8F14(u1, u2);
        fn_801A8F14(u2, u1);
        fn_801A8B48(u1, u2);
        fn_801A8B48(u2, u1);
        fn_801A8AF4(u1);
        fn_801A8AF4(u2);
    }
    if (*(u32 *)((u8 *)lbl_80330EAC + 0xCAC) & 0x100) {
        *(s16 *)(u1 + 0x2A2) = 0x64;
        *(s16 *)(u1 + 0x2A8) = 0;
    }
    if (flag == 0) {
        fn_80033E90(self + 0x8A0, 0x55);
        if (*(u8 *)(u1 + 0x2B7) != (s8)fn_8003B2D0(u1)) {
            fn_80034068(self + 0x8A0, 0x59, fn_8003B2D0(u1));
        }
        {
            u8 t = *(u8 *)(u1 + 0x1A8);
            if (*(u8 *)(u1 + 0x2B8) != (s8)t) {
                fn_80034068(self + 0x8A0, 0x5A, t);
            }
        }
        {
            s16 a = *(s16 *)(u1 + 0x2BA);
            s16 b = *(s16 *)(u1 + 0x298);
            if (a != b) {
                fn_80034068(self + 0x8A0, 0x5B, (s8)b);
            }
        }
        {
            s16 a = *(s16 *)(u1 + 0x2BC);
            s16 b = *(s16 *)(u1 + 0x29A);
            if (a != b) {
                fn_80034068(self + 0x8A0, 0x5C, (s8)b);
            }
        }
        {
            s16 a = *(s16 *)(u1 + 0x2BE);
            s16 b = *(s16 *)(u1 + 0x2A2);
            if (a != b) {
                fn_80034068(self + 0x8A0, 0x5D, (s8)b);
            }
        }
        {
            s16 a = *(s16 *)(u1 + 0x2C0);
            s16 b = *(s16 *)(u1 + 0x2A8);
            if (a != b) {
                fn_80034068(self + 0x8A0, 0x5E, (s8)b);
            }
        }
        if (!(*(u32 *)(self + 0xCAC) & 1)) {
            if (*(u8 *)(u2 + 0x2B7) != (s8)fn_8003B2D0(u2)) {
                fn_80034068(self + 0x8A0, 0x60, fn_8003B2D0(u2));
            }
            {
                u8 t = *(u8 *)(u2 + 0x1A8);
                if (*(u8 *)(u2 + 0x2B8) != (s8)t) {
                    fn_80034068(self + 0x8A0, 0x61, t);
                }
            }
            {
                s16 a = *(s16 *)(u2 + 0x2BA);
                s16 b = *(s16 *)(u2 + 0x298);
                if (a != b) {
                    fn_80034068(self + 0x8A0, 0x62, (s8)b);
                }
            }
            {
                s16 a = *(s16 *)(u2 + 0x2BC);
                s16 b = *(s16 *)(u2 + 0x29A);
                if (a != b) {
                    fn_80034068(self + 0x8A0, 0x63, (s8)b);
                }
            }
            {
                s16 a = *(s16 *)(u2 + 0x2BE);
                s16 b = *(s16 *)(u2 + 0x2A2);
                if (a != b) {
                    fn_80034068(self + 0x8A0, 0x64, (s8)b);
                }
            }
            {
                s16 a = *(s16 *)(u2 + 0x2C0);
                s16 b = *(s16 *)(u2 + 0x2A8);
                if (a != b) {
                    fn_80034068(self + 0x8A0, 0x65, (s8)b);
                }
            }
            fn_801A859C(u2);
        }
        fn_801A859C(u1);
        fn_80033E70(self + 0x8A0);
    }
}
#pragma pop
#pragma use_lmw_stmw on
#pragma opt_common_subs off
#pragma opt_loop_invariants off
void fn_801A64F8(void *arg0, void *arg1, void *arg2) {
    u8 fn_8000CE68(s32);
    u64 *fn_8001CB64(void *);
    void fn_800331D4(void *, s32);
    void fn_8003333C(void *, s32);
    void fn_800333DC(void *, s32);
    void fn_80033E70(void *);
    void fn_80033E90(void *, s32);
    void fn_80034068(void*, s32, s8);
    void fn_80034120(void *);
    void fn_800381EC(void *, s32);
    s8 fn_8003AF28(void *);
    s8 fn_8003B2D0(void *);
    u8 fn_80105BC0(void *, s32);
    void fn_801A55D4(void *, void *, void *, s32);
    void fn_801A601C(void *, void *, void *, s32);
    void *fn_801A7FF4(void *);
    void fn_801A8010(void *);
    void fn_801A895C(void *, void *);
    u8 fn_801A8A28(void *);
    extern u8 lbl_802EFDB8[];
    extern u16 lbl_80330EAC[];

    s32 i;
    s32 add;
    s32 lv;
    s32 idx;
    s32 lim;
    s32 hp;
    s32 deal;
    s32 tmp;
    s32 cur;
    s32 v2ac;
    s16 v2aa;
    s16 lim2;
    s16 cap;
    u8 kind;
    u8 ok;
    u8 *tbl;
    u8 *tbl2;
    u8 *g;
    u8 *p;
    s32 rate;

    *(u8 *)((u8 *)arg1 + 0x2CB) = 0;
    if (*(u32 *)fn_801A7FF4(arg1) != 0
        && ((FE9_BE16((u8 *)arg1 + 0x1A4) >> 7) & 7) == 0
        && (*(u8 *)((u8 *)arg1 + 0x1A5) & 7) == 0
        && fn_80105BC0((u8 *)arg1 + 0x1BC, 0x60) == 0) {
        lim = 1;
        if ((*fn_8001CB64(fn_801A7FF4(arg1)) & 0x20ULL) != 0) {
            lim = 2;
        }
        add = 0;
        lv = 0;
        if (*(u32 *)fn_801A7FF4(arg1) != 0) {
            lv = ((u8 *)fn_801A7FF4(arg1))[4];
        }
        tbl = lbl_802EFDB8;
        g = (u8 *)lbl_80330EAC;
        for (i = 0; i < lim; i++) {
            idx = i + add;
            p = tbl + ((tbl[0x60] + idx) << 1);
            if ((*(u16 *)(p + 0x20) & 1) != 0
                || (fn_80105BC0((u8 *)arg1 + 0x1BC, 0x31) != 0
                    && ((rate = (s32)fn_8003AF28(arg1) / 2), ((*(u32 *)(g + 0xCAC) & 0x4000) ? (u8)0 : fn_8000CE68(rate))) != 0
                    && lv >= idx + 5)) {
                fn_8003333C(lbl_802EFDB8, idx);
                add += 4;
            }
        }
        if (add > 0) {
            lim += add;
        } else {
            tbl2 = lbl_802EFDB8;
            for (i = 0; i < lim; i++) {
                idx = i + add;
                p = tbl2 + ((tbl[0x60] + idx) << 1);
                if ((*(u16 *)(p + 0x20) & 0x4000) != 0
                    || (fn_80105BC0((u8 *)arg1 + 0x1BC, 0x4C) != 0
                        && ((rate = fn_8003AF28(arg1)), ((*(u32 *)(g + 0xCAC) & 0x4000) ? (u8)0 : fn_8000CE68(rate))) != 0
                        && lv >= idx + 2)) {
                    fn_800333DC(lbl_802EFDB8, idx);
                    add += 1;
                }
            }
            if (add > 0) {
                lim += add;
            } else {
                p = lbl_802EFDB8 + (tbl[0x60] << 1);
                if ((*(u16 *)(p + 0x20) & 8) != 0
                    || (fn_80105BC0((u8 *)arg1 + 0x1BC, 0x32) != 0
                        && ((rate = fn_8003AF28(arg1)), ((*(u32 *)(g + 0xCAC) & 0x4000) ? (u8)0 : fn_8000CE68(rate))) != 0
                        && lv >= lim * 2)) {
                    fn_800331D4(lbl_802EFDB8, lim);
                    lim *= 2;
                }
            }
        }
        fn_801A895C(arg1, fn_801A7FF4(arg1));
        *(u8 *)((u8 *)arg1 + 0x2CC) = 0;
        *(s16 *)((u8 *)arg1 + 0x2CE) = 0;
        for (i = 0; i < lim; i++) {
            fn_801A601C(arg0, arg1, arg2, 0);
            if (fn_80105BC0((u8 *)arg1 + 0x1BC, 0x2B) != 0) {
                hp = (s8)*(u8 *)((u8 *)arg1 + 0x1A8);
                if (hp <= (s32)fn_8003B2D0(arg1) / 2) {
                    *(s16 *)((u8 *)arg1 + 0x2A8) = (s16)(*(s16 *)((u8 *)arg1 + 0x2A8) + 0x32);
                    if (*(s16 *)((u8 *)arg1 + 0x2A8) > 0x64) {
                        *(s16 *)((u8 *)arg1 + 0x2A8) = 0x64;
                    }
                }
            }
            *(s16 *)((u8 *)arg1 + 0x2AA) =
                (s16)(*(s16 *)((u8 *)arg1 + 0x298) - *(s16 *)((u8 *)arg2 + 0x29A));
            if (*(s16 *)((u8 *)arg1 + 0x2AA) < 0) {
                *(s16 *)((u8 *)arg1 + 0x2AA) = 0;
            }
            *(s16 *)((u8 *)arg1 + 0x2AC) = 0;
            *(u8 *)((u8 *)arg1 + 0x295) = fn_801A8A28(arg1);
            kind = *(u8 *)((u8 *)arg1 + 0x295);
            switch (kind) {
            case 0x52:
                *(s16 *)((u8 *)arg1 + 0x2AA) = 0;
                break;
            case 0x51:
                *(s16 *)((u8 *)arg1 + 0x2AA) = (s16)(*(s16 *)((u8 *)arg1 + 0x2AA) * 3);
                break;
            }
            fn_80033E90((u8 *)arg0 + 0x8A0, 0x56);
            fn_801A55D4(arg0, arg1, arg2, i);
            fn_80033E70((u8 *)arg0 + 0x8A0);
            fn_80033E90((u8 *)arg0 + 0x8A0, 0x57);
            v2aa = *(s16 *)((u8 *)arg1 + 0x2AA);
            v2ac = *(s16 *)((u8 *)arg1 + 0x2AC);
            kind = *(u8 *)((u8 *)arg1 + 0x295);
            if (v2aa == -0x8000) {
                v2aa = (s16)(*(s16 *)((u8 *)arg1 + 0x298) - *(s16 *)((u8 *)arg2 + 0x29A));
                if (v2aa < 0) {
                    v2aa = 0;
                }
            }
            if (v2aa != 0) {
                *(u8 *)((u8 *)arg1 + 0x2D6) = 1;
            }
            hp = (s8)*(u8 *)((u8 *)arg2 + 0x1A8);
            deal = hp - v2aa;
            if (deal < 0) {
                deal = 0;
            }
            lim2 = (s16)(hp - deal);
            fn_800381EC(arg2, deal);
            tmp = v2ac + (s8)*(u8 *)((u8 *)arg1 + 0x1A8);
            if (tmp > fn_8003B2D0(arg1)) {
                tmp = fn_8003B2D0(arg1);
            }
            cap = (s16)(tmp - (s8)*(u8 *)((u8 *)arg1 + 0x1A8));
            if (cap > lim2) {
                cap = lim2;
            }
            if (cap != 0) {
                fn_80034068((u8 *)arg0 + 0x8A0, 0x5F, (s8)cap);
            }
            fn_800381EC(arg1, tmp);
            fn_80034068((u8 *)arg0 + 0x8A0, 0x66, (s8)-lim2);
            fn_80034068((u8 *)arg0 + 0x8A0, kind, 0);
            fn_801A8010(arg1);
            fn_80033E70((u8 *)arg0 + 0x8A0);
            fn_80034120(lbl_802EFDB8);
            if ((s8)*(u8 *)((u8 *)arg0 + 0x1A8) == 0) {
                ok = 1;
            } else if ((s8)*(u8 *)((u8 *)arg0 + 0x488) == 0) {
                ok = 1;
            } else {
                ok = 0;
            }
            if (ok != 0) {
                return;
            }
            if (*(u32 *)fn_801A7FF4(arg1) == 0) {
                break;
            }
        }
        if (*(u8 *)((u8 *)arg1 + 0x2CC) != 0
            && *(s16 *)((u8 *)arg1 + 0x2CE) >= 2
            && *(u32 *)fn_801A7FF4(arg2) != 0) {
            tmp = *(s16 *)((u8 *)arg1 + 0x2CE);
            *(s16 *)((u8 *)arg1 + 0x2CE) = (s16)(tmp / 2);
            if (*(s16 *)((u8 *)arg1 + 0x2CE) > 0x7F) {
                *(s16 *)((u8 *)arg1 + 0x2CE) = 0x7F;
            }
            fn_80034068((u8 *)arg0 + 0x8A0, 0x24, 0);
            fn_801A601C(arg0, arg1, arg2, 0);
            fn_80033E90((u8 *)arg0 + 0x8A0, 0x56);
            fn_80034068((u8 *)arg0 + 0x8A0, 0x49, 0);
            fn_80033E70((u8 *)arg0 + 0x8A0);
            *(u8 *)((u8 *)arg0 + 0xCA4) ^= 1;
            fn_80033E90((u8 *)arg0 + 0x8A0, 0x57);
            v2aa = *(s16 *)((u8 *)arg1 + 0x2CE);
            if (v2aa == -0x8000) {
                v2aa = (s16)(*(s16 *)((u8 *)arg2 + 0x298) - *(s16 *)((u8 *)arg1 + 0x29A));
                if (v2aa < 0) {
                    v2aa = 0;
                }
            }
            if (v2aa != 0) {
                *(u8 *)((u8 *)arg2 + 0x2D6) = 1;
            }
            hp = (s8)*(u8 *)((u8 *)arg1 + 0x1A8);
            deal = hp - v2aa;
            if (deal < 0) {
                deal = 0;
            }
            lim2 = (s16)(hp - deal);
            fn_800381EC(arg1, deal);
            cur = *(s8 *)((u8 *)arg2 + 0x1A8);
            if (cur > fn_8003B2D0(arg2)) {
                cur = fn_8003B2D0(arg2);
            }
            cap = (s16)(cur - (s8)*(u8 *)((u8 *)arg2 + 0x1A8));
            if (cap > lim2) {
                cap = lim2;
            }
            if (cap != 0) {
                fn_80034068((u8 *)arg0 + 0x8A0, 0x5F, (s8)cap);
            }
            fn_800381EC(arg2, cur);
            fn_80034068((u8 *)arg0 + 0x8A0, 0x66, (s8)-lim2);
            fn_80034068((u8 *)arg0 + 0x8A0, 0x50, 0);
            fn_80033E70((u8 *)arg0 + 0x8A0);
        }
    } else {
        fn_80034068((u8 *)arg0 + 0x8A0, 0x53, 0);
    }
}
#pragma optimization_level reset
#pragma use_lmw_stmw reset
void fn_801A6C18(s32 battle, u8 skillId, u8 skillParam);


void fn_801A6F34(u8 *arg0, void *arg1);
#pragma opt_strength_reduction off
void fn_801A6FB4(void *arg0, void *arg1, void *arg2);


void fn_801A7218(void *arg0, void *arg1, s32 arg2);


void fn_801A73E4(void *arg0, void *arg1, void *arg2);
#pragma opt_strength_reduction off
void fn_801A7528(void *arg0, void *arg1);


void fn_801A75DC(void *arg0, void *arg1, s32 arg2);
#pragma push
#pragma opt_lifetimes off
void fn_801A7794(s32 arg0, void *arg1, void *arg2);
#pragma push
#pragma opt_common_subs off
void fn_801A7A68(s32 arg0, void *arg1, void *arg2);
#pragma pop
void fn_801A7CDC(void *arg0);
#include "global.h"
extern u16 lbl_802EF4E0;
#include "common.h"

extern u16 lbl_802EF4E0;
#include "global.h"

extern u16 lbl_802EF4E0;
