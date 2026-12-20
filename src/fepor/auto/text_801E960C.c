// Segment 0x801e960c-0x801e9e30 of fepor unit text_801E4540 (tools/carve.py).
/* Functions from 0x801E4540 to 0x801EA8C0, found by decomp-toolkit. */
#include "common.h"
#include "global.h"


struct UnkStruct {
    u32 field_0[0x10];
    u32 field_8;
};

#pragma global_optimizer off
void fn_801E4540(void);
#pragma global_optimizer on
s32 fn_801E45FC(void);


void fn_801E460C(void *arg0);


void fn_801E4900(s16 *arg0, void *arg1);


s8 fn_801E4A60(void *arg0, u8 arg1);
#pragma global_optimizer off
void fn_801E4C48(void *arg0, s8 arg1);
#pragma global_optimizer on
void fn_801E4CF8(void *arg0);


void fn_801E4D54(void *arg0);
#pragma global_optimizer off
void fn_801E4E8C(void *arg0);
#pragma global_optimizer on

#pragma global_optimizer off
#pragma use_lmw_stmw on
void fn_801E4FB8(void *arg0);
#pragma use_lmw_stmw reset
#pragma global_optimizer on
/* Draw the 3-tab menu frame (header + tabs) and the selected tab's contents. */
void fn_801E50E4(void *menu);

void fn_801E551C(void);
#pragma use_lmw_stmw on
void fn_801E554C(void *arg0);

void fn_801E5C1C(s32 unused, s16 arg1, s16 arg2, s16 arg3, s16 arg4, u8 arg5, void *arg6);
#pragma use_lmw_stmw on
void fn_801E601C(void *arg0);
#pragma use_lmw_stmw on
void fn_801E6694(void *arg0);
#pragma peephole off
void fn_801E6CEC(void *arg0);
#pragma peephole on
void fn_801E7D18(void *arg0);


void fn_801E7FC0(void *arg0);


void fn_801E80B4(void *arg0);
#pragma global_optimizer on
s32 fn_801E85A4(void *arg0, s32 arg1);


s32 fn_801E8734(void *arg0);


s32 fn_801E87EC(void *arg0, s32 arg1);
#pragma opt_propagation off
s8 fn_801E8920(void *arg0, s32 arg1);
#pragma opt_propagation on
s32 fn_801E8B38(void *arg0, u8 *arg1, s8 arg2);
#pragma optimization_level reset
#pragma global_optimizer on
void fn_801E8D34(u8 *arg0);
#pragma optimization_level 2
#pragma optimization_level reset
#pragma optimization_level 2
#pragma optimization_level reset


s32 fn_801E91E8(void *arg0, u8 *arg1);
#pragma opt_propagation off
s32 fn_801E9410(void *arg0);

/* Clear the status under the tab-menu cursor and run its clear event. */
void fn_801E960C(void *menu) {
    void fn_80105D4C(void *, u8);
    void fn_80013A90(void *);
    void fn_80013A6C(void *);
    void fn_800138F4(void);
    void fn_800C08AC(void *, void *);
    extern u8 lbl_80330708[];
    extern u8 lbl_8027EB78[];
    void **node;
    s8 idx;
    u8 cursor;

    cursor = *(u8 *)((u8 *)menu + 0x33);
    node = *(void ***)((u8 *)menu + 0x58);
    idx = (s8)cursor;
    if (idx >= 0) {
        while (idx > 0) {
            node = (void **)node[1];
            idx -= 1;
        }
    } else {
        while (idx < 0) {
            node = (void **)*node;
            idx += 1;
        }
    }
    fn_80105D4C(lbl_80330708 + 0x84, *(u8 *)node[2]);
    fn_80013A90(lbl_8027EB78 + 0x1C7);
    fn_80013A6C(*(void **)((u8 *)node[2] + 0x10));
    fn_80013A6C(*(void **)((u8 *)node[2] + 0x14));
    fn_800138F4();
    fn_800C08AC(lbl_8027EB78 + 0x1D6, menu);
}

void fn_801E96D0(void *menu) {
u8 fn_80105BC0(void *,u8);
void fn_8000C070(void *,s32);
void fn_801475FC(void *,s32);
extern u8 lbl_80330708[],lbl_8027EB78[];
void **node;
s8 idx;
u8 cursor;
cursor=*(u8 *)((u8 *)menu+0x33);
node=*(void ***)((u8 *)menu+0x58);
idx=(s8)cursor;
if(idx>=0) {
while(idx>0) { node=(void **)node[1]; idx--; }
} else {
while(idx<0) { node=(void **)*node; idx++; }
}
if(!fn_80105BC0(lbl_80330708+0x74,*(u8 *)node[2])) {
fn_8000C070(menu,1);
fn_801475FC(lbl_8027EB78+0x1e3,100);
} else if(!*(void **)((u8 *)node[2]+0x10) || !*(void **)((u8 *)node[2]+0x14)) {
fn_8000C070(menu,1);
fn_801475FC(lbl_8027EB78+0x1e3,100);
} else {
fn_801475FC(lbl_8027EB78+0x1f1,100);
}
}

#pragma optimization_level 2
void fn_801E97D4(void *arg0) {
    void fn_8000C188(void *);
    void fn_80057860(s32, s16);
    s32 a;
    s32 b;
    s16 t;

    a = *(s16 *)((u8 *)arg0 + 0x36);
    b = *(s16 *)((u8 *)arg0 + 0x38);
    if (a == b) {
        fn_8000C188(arg0);
        return;
    }
    if ((s16)a < (s16)b) {
        *(s16 *)((u8 *)arg0 + 0x36) = (s16)(*(s16 *)((u8 *)arg0 + 0x3A) + a);
    } else {
        *(s16 *)((u8 *)arg0 + 0x36) = (s16)(a - *(s16 *)((u8 *)arg0 + 0x3A));
    }
    t = *(s16 *)((u8 *)arg0 + 0x36);
    fn_80057860(*(s32 *)((u8 *)arg0 + 0x5C), t);
    if (*(s16 *)((u8 *)arg0 + 0x36) == *(s16 *)((u8 *)arg0 + 0x38)) {
        fn_8000C188(arg0);
    }
}

void fn_801E9864(void *arg0)
{
    typedef struct ListNode {
        struct ListNode *prev;
        struct ListNode *next;
        void *val;
    } ListNode;
    typedef struct Owner {
        u8 pad[0x50];
        u32 list;
        ListNode node;
    } Owner;
    extern u8 lbl_8036835C;
    extern u8 lbl_8036835D;
    extern u8 lbl_8036835E;
    extern u8 lbl_8036835F;
    extern u8 lbl_80368360;
    extern s16 lbl_80368362;
    extern s16 lbl_80368364;
    extern s16 lbl_80368368;
    void fn_8003F670(void *);
    void fn_8006D8E8(void *);
    void fn_80056A04(void *, s32);
    void fn_80136F2C(void *, void *, void *, void *);
    Owner *self;
    s16 *p68;
    void *obj;
    ListNode *sp10;
    ListNode *spC;
    u8 sp8[4];
    ListNode *end;

    self = (Owner *)arg0;
    p68 = &lbl_80368368;
    lbl_8036835C = *(u8 *)((u8 *)arg0 + 0x30);
    lbl_8036835D = *(u8 *)((u8 *)arg0 + 0x31);
    lbl_8036835E = *(u8 *)((u8 *)arg0 + 0x32);
    lbl_8036835F = *(u8 *)((u8 *)arg0 + 0x33);
    lbl_80368360 = *(u8 *)((u8 *)arg0 + 0x34);
    lbl_80368362 = *(s16 *)((u8 *)arg0 + 0x36);
    lbl_80368364 = *(s16 *)((u8 *)arg0 + 0x38);
    lbl_80368368 = *(s16 *)((u8 *)arg0 + 0x3C);
    p68[1] = *(s16 *)((u8 *)arg0 + 0x3E);
    fn_8003F670(*(void **)((u8 *)arg0 + 0x40));
    fn_8006D8E8(*(void **)((u8 *)arg0 + 0x64));
    obj = *(void **)((u8 *)arg0 + 0x5C);
    if (obj != NULL) {
#pragma cplusplus on
        struct Widget {
            u8 pad[0x2C];
            virtual void v0(s32) = 0;
            virtual void v1(s32) = 0;
            virtual void v2(s32) = 0;
            virtual void v3(s32) = 0;
            virtual void v4(s32) = 0;
            virtual void v5(s32) = 0;
            virtual void v6(s32) = 0;
        };
        ((Widget *)obj)->v6(1);
#pragma cplusplus reset
    }
    fn_80056A04(*(void **)((u8 *)arg0 + 0x60), 1);
    if (arg0 != NULL) {
        if (&self->list != NULL) {
            if (&self->list != NULL) {
                if (&self->list != NULL) {
                    end = &self->node;
                    sp10 = end;
                    spC = end->next;
                    fn_80136F2C(sp8, &self->list, &spC, &sp10);
                }
            }
        }
    }
}

#pragma optimization_level reset
void fn_801E9958(void *menu) {
    void fn_801E9978(void *);
    fn_801E9978(menu);
}

#pragma use_lmw_stmw on
#pragma global_optimizer off
/* Initialize a tab menu: look up assets, copy defaults, build text widgets, attach draw callbacks. */
void fn_801E9978(void *menu) {
    void *fn_8000D2BC(void *);
    void *fn_8000E0E4(void *);
    void *fn_80056A60(void *);
    void fn_80056AE0(void *, void *);
    void fn_800576D4(void *, s32);
    void fn_80057860(void *, s16);
    void fn_80057880(void *, s32);
    void fn_800578A0(void *, f32);
    void fn_800578A8(void *, s32, s32, s32);
    void *fn_80057998(void *);
    void fn_80059208(void (*)(void), void *);
    void *fn_800C42D8(s32);
    void fn_8013FCE0(void *, void *, void **, void **);
    void fn_801E4CF8(void *);
    void fn_801E50E4(void);
    void fn_801E7D18(void);
    extern u8 lbl_8027EB78[];
    extern void *lbl_802981AC[];
    extern u8 lbl_8036835C;
    extern u8 lbl_8036835D;
    extern u8 lbl_8036835E;
    extern u8 lbl_8036835F;
    extern u8 lbl_80368360;
    extern s16 lbl_80368362;
    extern s16 lbl_80368364;
    extern s16 lbl_80368368;
    extern f32 lbl_8036B714;

    void *sp10;
    void *spC;
    void *sp8;
    void *entry;
    void *listHead;
    u32 count;
    u32 i;
    u32 *table;
    void *textBox;
    void *caption;
    s16 scroll;
    s16 *cursor;

    *(void **)((u8 *)menu + 0x44) = fn_8000D2BC(lbl_8027EB78 + 0x201);
    *(void **)((u8 *)menu + 0x48) = fn_8000D2BC(lbl_8027EB78 + 0x20D);
    *(void **)((u8 *)menu + 0x4C) = fn_8000D2BC(lbl_8027EB78 + 0x21A);
    table = (u32 *)fn_8000D2BC(lbl_8027EB78 + 0x226);
    count = table[0];
    entry = table + 1;
    listHead = (u8 *)menu + 0x54;
    for (i = 0; i < count; i += 1) {
        sp10 = entry;
        spC = listHead;
        fn_8013FCE0(&sp8, (u8 *)menu + 0x50, &spC, &sp10);
        entry = (u8 *)entry + 0x18;
    }
    *(u8 *)((u8 *)menu + 0x30) = lbl_8036835C;
    *(u8 *)((u8 *)menu + 0x31) = lbl_8036835D;
    *(u8 *)((u8 *)menu + 0x32) = lbl_8036835E;
    *(u8 *)((u8 *)menu + 0x33) = lbl_8036835F;
    *(u8 *)((u8 *)menu + 0x34) = lbl_80368360;
    *(s16 *)((u8 *)menu + 0x36) = lbl_80368362;
    *(s16 *)((u8 *)menu + 0x38) = lbl_80368364;
    cursor = &lbl_80368368;
    *(s16 *)((u8 *)menu + 0x3C) = cursor[0];
    *(s16 *)((u8 *)menu + 0x3E) = cursor[1];
    textBox = fn_800C42D8(0x30);
    if (textBox == 0) {
        goto skip_obj;
    }
    fn_80057998(textBox);
    *(void **)((u8 *)textBox + 0x2C) = lbl_802981AC;
skip_obj:
    *(void **)((u8 *)menu + 0x5C) = textBox;
    fn_800578A8(*(void **)((u8 *)menu + 0x5C), 0x22A, 0x6A, 0x110);
    fn_800576D4(*(void **)((u8 *)menu + 0x5C), 1);
    caption = fn_800C42D8(0x18);
    if (caption == 0) {
        goto skip_sub;
    }
    caption = fn_80056A60(caption);
skip_sub:
    *(void **)((u8 *)menu + 0x60) = caption;
    switch ((s8)*(u8 *)((u8 *)menu + 0x31)) {
    case 0:
        fn_80056AE0(*(void **)((u8 *)menu + 0x60), fn_8000E0E4(lbl_8027EB78 + 0x182));
        break;
    case 1:
        fn_80056AE0(*(void **)((u8 *)menu + 0x60), fn_8000E0E4(lbl_8027EB78 + 0x18D));
        break;
    }
    fn_801E4CF8(menu);
    fn_80057880(*(void **)((u8 *)menu + 0x5C), 0x120);
    scroll = *(s16 *)((u8 *)menu + 0x36);
    fn_80057860(*(void **)((u8 *)menu + 0x5C), scroll);
    fn_800578A0(*(void **)((u8 *)menu + 0x5C), lbl_8036B714);
    fn_80059208(fn_801E50E4, menu);
    fn_80059208(fn_801E7D18, menu);
}

void fn_801E9B80(void *arg0) {
 u8 fn_8005BA10(void *); s32 fn_8003FCCC(void *); s32 fn_8006D948(void *); void fn_8000C188(void *);
 extern u32 lbl_80299FA8[],lbl_80299FC4[]; extern u8 lbl_8027EB78[];
 u32 *a; u32 *b;
 a=lbl_80299FA8;
 if(!fn_8005BA10((void *)a[1]) || (b=lbl_80299FC4,!fn_8005BA10((void *)b[1])) || !fn_8005BA10(lbl_8027EB78+0x22f)) return;
 {
 *(s32 *)((u8 *)arg0+0x40)=fn_8003FCCC((void *)a[1]);
 *(s32 *)((u8 *)arg0+0x64)=fn_8006D948((void *)b[1]);
 fn_8000C188(arg0);
 }
}

#pragma global_optimizer reset
#pragma use_lmw_stmw reset

void fn_801E9C24(void) {
      void fn_8005C8B4(void *);
      extern u32 lbl_80299FA8[];
      extern u32 lbl_80299FC4[];
      extern u8 lbl_8027EB78[];

      fn_8005C8B4((void *)lbl_80299FA8[1]);
    fn_8005C8B4((void *)lbl_80299FC4[1]);
    fn_8005C8B4(&lbl_8027EB78[0x22f]);
}

void *fn_801E9C70(void *arg0)
{
    void *fn_8000CAA0(void *, void *);
    void fn_80142060(void *);

    extern u8 lbl_80299FE0[];

    u8 *ptr;

    ptr = (u8 *)fn_8000CAA0(lbl_80299FE0, arg0);

    if (ptr != 0) {
        *(u8 *)(ptr + 0x30) = 0;
        *(u8 *)(ptr + 0x31) = 0;
        *(u8 *)(ptr + 0x32) = 0;
        *(u8 *)(ptr + 0x33) = 0;
        *(u8 *)(ptr + 0x34) = 0;

        *(u16 *)(ptr + 0x36) = 0;
        *(u16 *)(ptr + 0x38) = 0;
        *(u16 *)(ptr + 0x3A) = 8;
        *(s16 *)(ptr + 0x3C) = -1;
        *(s16 *)(ptr + 0x3E) = -1;

        *(u32 *)(ptr + 0x40) = 0;
        *(u32 *)(ptr + 0x44) = 0;
        *(u32 *)(ptr + 0x48) = 0;
        *(u32 *)(ptr + 0x4C) = 0;

        fn_80142060(ptr + 0x50);

        *(u32 *)(ptr + 0x5C) = 0;
        *(u32 *)(ptr + 0x60) = 0;
        *(u32 *)(ptr + 0x64) = 0;
    }

    return ptr;
}

void fn_801E9D0C(void) {
    extern u16 lbl_8027EB78[40];
    fn_80013A90(&lbl_8027EB78[0x244 / 2]);
    fn_800138F4();
}

void fn_801E9D3C(s32 arg0) {
    void fn_8014C718(void *, s32);
    extern u8 lbl_80330708[16];
    fn_8014C718(lbl_80330708, arg0);
}

#pragma use_lmw_stmw on
#pragma global_optimizer off
/* Reload four map resources and refresh the unit map, preserving unit bitmasks. */
void fn_801E9D68(void) {
    extern u8 lbl_8027EB78[];
    extern u8 lbl_80330708[];
    extern u8 lbl_802CA518[];
    void fn_80013A90(void *);
    void fn_800138F4(void);
    void fn_8002297C(void *);

    u8 *battle;
    u32 mask84;
    u32 mask90;
    u32 mask8c;
    u32 mask88;

    battle = lbl_80330708;
    mask84 = *(u32 *)(battle + 0x84);
    mask88 = *(u32 *)(battle + 0x88);
    mask8c = *(u32 *)(battle + 0x8C);
    mask90 = *(u32 *)(battle + 0x90);

    fn_80013A90(lbl_8027EB78 + 0x24C);
    fn_800138F4();
    fn_80013A90(lbl_8027EB78 + 0x253);
    fn_800138F4();
    fn_80013A90(lbl_8027EB78 + 0x25D);
    fn_800138F4();
    fn_80013A90(lbl_8027EB78 + 0x26C);
    fn_800138F4();
    fn_8002297C(lbl_802CA518);

    *(u32 *)(battle + 0x84) = *(u32 *)(battle + 0x84) | mask84;
    *(u32 *)(battle + 0x88) = *(u32 *)(battle + 0x88) | mask88;
    *(u32 *)(battle + 0x8C) = *(u32 *)(battle + 0x8C) | mask8c;
    *(u32 *)(battle + 0x90) = *(u32 *)(battle + 0x90) | mask90;
}
#pragma global_optimizer on
#pragma use_lmw_stmw reset

void fn_801E9E30(s32 *arg0, u8 *arg1);


void fn_801EA018(s32 *arg0, u8 *arg1);
#pragma optimization_level 3
void fn_801EA248(s32 *arg0, u8 *arg1);
#pragma optimization_level reset
void fn_801EA430(void *arg0);
#pragma optimization_level reset
void fn_801EA514(s32 *arg0, s32 *arg1);


void fn_801EA618(s32 *arg0,s32 *arg1,u8 *unused);


void fn_801EA7BC(void *arg0, void *arg1);


/* Functions from 0x801E4540 to 0x801EA8C0, found by decomp-toolkit. */
#include "common.h"
#include "global.h"

extern f32 lbl_8036B6E8;
#include "global.h"
#include "ef.h"

extern u16* lbl_80332020;
