// Segment 0x801e4d54-0x801e551c of fepor unit text_801E4540 (tools/carve.py).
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


#pragma global_optimizer off
void fn_801E4D54(void *arg0) {
    void fn_801EA430(void *, void *);
    void fn_801E9E30(void *, void *);
    void fn_8013FCE0(void *, void *, void *, void *);
    void fn_80057898(void *, s32);
    extern u8 lbl_80332020[];
    struct Menu { u8 pad[0x50]; void *list; };
    struct Iter { void *node; };
    struct Iter iter;
    void *data;
    struct Iter copy;
    void *pos;
    u16 nextIdx;
    void *result;
    struct { u8 value; } initB, initA, key, keyCopy, bCopy, b, aCopy, a;
    u8 *entry;
    void *end;
    s32 index;
    void *node;
    u8 found;

    bCopy = initB; b = bCopy;
    fn_801EA430(&((struct Menu *)arg0)->list, &b);
    aCopy = initA; a = aCopy;
    fn_801E9E30(&((struct Menu *)arg0)->list, &a);
    end = (u8*)arg0+0x54;
    entry = lbl_80332020;
    index = 0;
    iter.node = *(void **)((u8*)arg0+0x58);
    for (;;) {
        nextIdx = index + 1;
        keyCopy.value = nextIdx; key = keyCopy;
        node = iter.node;
        goto search;
        next: node = *(void **)((u8*)node+4);
        search:
        if (node != end) {
            s8 *p = *(s8 **)((u8*)node+8);
            found = 0;
            if (p[0] >= 0 && (s8)key.value == p[4]) found = 1;
            if (!found) goto next;
        }
        copy.node = node; iter = copy;
        if (node == end) break;
        data = entry; entry[4] = index; entry[3] = (*(u8 **)((u8*)node+8))[3]; pos = node;
        fn_8013FCE0(&result, &((struct Menu *)arg0)->list, &pos, &data);
        entry += 0x18; index++;
    }
    fn_80057898(*(void **)((u8*)arg0+0x5C), *(s32*)((u8*)arg0+0x50)<<5);
}

#pragma global_optimizer off
void fn_801E4E8C(void *arg0)
{
  void fn_801EA430(void *, void *);
  void fn_801EA018(void *, void *);
  void fn_8013FCE0(void *, void *, void *, void *);
  void fn_80057898(void *, s32);
  extern u8 lbl_80332020[];
  struct _PermuterAnon1
  {
    void *node;
  } iter;
  struct _PermuterAnon1 data;
  struct _PermuterAnon1 copy;
  struct _PermuterAnon1 pos;
  unsigned short new_var;
  struct _PermuterAnon1 result;
  struct _PermuterAnon2
  {
    u8 value;
  } initB;
  struct _PermuterAnon2 initA;
  struct _PermuterAnon2 key;
  struct _PermuterAnon2 keyCopy;
  struct _PermuterAnon2 bCopy;
  struct _PermuterAnon2 b;
  struct _PermuterAnon2 aCopy;
  struct _PermuterAnon2 a;
  u8 *entry;
  void *end;
  s32 index;
  void *node;
  u8 found;
  bCopy = initB;
  b = bCopy;
  fn_801EA430(((u8 *) arg0) + 0x50, &b);
  aCopy = initA;
  a = aCopy;
  fn_801EA018(((u8 *) arg0) + 0x50, &a);
  ;
  end = ((u8 *) arg0) + 0x54;
  entry = lbl_80332020;
  index = 0;
  iter.node = *((void **) (((u8 *) arg0) + 0x58));
  for (;;)
  {
    new_var = index + 1;
    keyCopy.value = new_var;
    key = keyCopy;
    node = iter.node;
    goto search;
    next:
    node = *((void **) (((u8 *) node) + 4));

    search:
    if (node != end)
    {
      s8 *p = *((s8 **) (((u8 *) node) + 8));
      found = 0;
      if ((p[0] >= 0) && (((s8) key.value) == p[1]))
      {
        found = 1;
      }
      if (!found)
      {
        goto next;
      }
    }

    copy.node = node;
    iter = copy;
    if (node == end)
    {
      break;
    }
    data.node = entry;
    entry[1] = index;
    pos.node = node;
    fn_8013FCE0(&result, ((u8 *) arg0) + 0x50, &pos, &data);
    entry += 0x18;
    index++;
  }

  fn_80057898(*((void **) (((u8 *) arg0) + 0x5C)), (*((s32 *) (((u8 *) arg0) + 0x50))) << 5);
}
#pragma global_optimizer on

#pragma global_optimizer off
#pragma use_lmw_stmw on
void fn_801E4FB8(void *arg0) {
    void fn_801EA430(void *, void *);
    void fn_801EA248(void *, void *);
    void fn_8013FCE0(void *, void *, void *, void *);
    void fn_80057898(void *, s32);
    extern u8 lbl_80332020[];
    struct { u8 value; } initB, initA, keyCopy, key, bCopy, b, aCopy, a;
    void *sp[5];
    u8 *entry;
    void *end;
    s32 index;
    void *node;
    u8 found;

    bCopy = initB;
    b = bCopy;
    fn_801EA430((u8 *)arg0 + 0x50, &b);
    aCopy = initA;
    a = aCopy;
    fn_801EA248((u8 *)arg0 + 0x50, &a);
    end = (u8 *)arg0 + 0x54;
    index = 0;
    sp[4] = *(void **)((u8 *)arg0 + 0x58);
    entry = lbl_80332020;
    for (;;) {
        keyCopy.value = index + 1;
        key = keyCopy;
        node = sp[4];
        goto search;
    next:
        node = *(void **)((u8 *)node + 4);
    search:
        if (node != end) {
            s8 *p = *(s8 **)((u8 *)node + 8);
            found = 0;
            if (p[0] >= 0 && (s8)key.value == p[2]) {
                found = 1;
            }
            if (!found) {
                goto next;
            }
        }
        sp[2] = node;
        sp[4] = node;
        if (node == end) {
            break;
        }
        sp[3] = entry;
        entry[2] = index;
        sp[1] = node;
        fn_8013FCE0(&sp[0], (u8 *)arg0 + 0x50, &sp[1], &sp[3]);
        entry += 0x18;
        index++;
    }
    fn_80057898(*(void **)((u8 *)arg0 + 0x5C), *(s32 *)((u8 *)arg0 + 0x50) << 5);
}
#pragma use_lmw_stmw reset
#pragma global_optimizer on
/* Draw the 3-tab menu frame (header + tabs) and the selected tab's contents. */
void fn_801E50E4(void *menu)
{
    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_80009B8C(s32);
    void fn_8000A248(void);
    void fn_8006ECCC(s32, void *, s32);
    void fn_8000A174(void *, s32);
    void fn_80007898(s32);
    void fn_8000770C(f32, f32, f32, f32, f32, f32);
    void fn_80009B80(u8);
    void fn_80056B0C(s32);
    void fn_801E6CEC(void *);
    void fn_80009BC0(void *, s32);
    void fn_801E6694(void *);
    void fn_801E601C(void *);
    void fn_801E554C(void *);
    void fn_80009B98(void);
    void fn_801E551C(void);
    extern f32 lbl_8036B6EC;
    extern f32 lbl_8036B6F0;
    extern f32 lbl_8036B6E8;
    extern u8 lbl_80332000[];
    extern s16 lbl_803682FC;
    extern f64 lbl_8036B6E0;
    extern f32 lbl_8036B6F4;
    extern f32 lbl_8036B6F8;
    extern s16 lbl_8036830C;
    extern f32 lbl_8036B6FC;
    extern f32 lbl_8036B700;
    extern f32 lbl_8036B704;
    extern f32 lbl_8036B708;

    u8 *rect;
    s16 *p;
    s16 t2, t6, t0, t4;
    s32 alpha;

    fn_8000A258();
    fn_80009D74(lbl_8036B6EC, lbl_8036B6EC, lbl_8036B6F0, lbl_8036B6E8);
    fn_80009B8C(0xFF);
    fn_8000A248();
    fn_8006ECCC(*(s32 *)((u8 *)menu + 0x64), lbl_80332000, 0);
    fn_8000A258();
    fn_8000A174(lbl_80332000, 0x11);
    fn_8000A248();
    fn_80007898(1);
    p = &lbl_803682FC;
    t2 = p[1];
    t6 = p[3];
    t0 = lbl_803682FC;
    t4 = p[2];
    fn_8000770C(lbl_8036B6F4, lbl_8036B6F8, (f32)lbl_803682FC, (f32)p[1], (f32)(s16)(t4 - t0),
                     (f32)(s16)(t6 - t2));
    fn_8000A258();
    alpha = 0x40;
    if ((s8)*(u8 *)((u8 *)menu + 0x30) == 0) {
        alpha = 0x80;
    }
    fn_80009B80((u8)alpha);
    fn_8000A248();
    fn_8006ECCC(*(s32 *)((u8 *)menu + 0x64), lbl_80332000, 4);
    fn_8000A258();
    fn_8000A174(lbl_80332000, 0x11);
    fn_8000A248();
    fn_80007898(1);
    rect = (u8 *)&lbl_8036830C;
    t2 = *(s16 *)(rect + 2);
    t6 = *(s16 *)(rect + 6);
    t0 = lbl_8036830C;
    t4 = *(s16 *)(rect + 4);
    fn_8000770C(lbl_8036B6FC, lbl_8036B700, (f32)lbl_8036830C, (f32)*(s16 *)(rect + 2), (f32)(s16)(t4 - t0),
                     (f32)(s16)(t6 - t2));
    fn_8000A258();
    alpha = 0x40;
    if ((s32)*(u8 *)((u8 *)menu + 0x30) == 1) {
        alpha = 0x80;
    }
    fn_80009B80((u8)alpha);
    fn_8000A248();
    fn_8006ECCC(*(s32 *)((u8 *)menu + 0x64), lbl_80332000, 5);
    fn_8000A258();
    fn_8000A174(lbl_80332000, 0x11);
    fn_8000A248();
    fn_80007898(1);
    t2 = *(s16 *)(rect + 2);
    t6 = *(s16 *)(rect + 6);
    t0 = lbl_8036830C;
    t4 = *(s16 *)(rect + 4);
    fn_8000770C(lbl_8036B704, lbl_8036B700, (f32)lbl_8036830C, (f32)*(s16 *)(rect + 2), (f32)(s16)(t4 - t0),
                     (f32)(s16)(t6 - t2));
    fn_8000A258();
    alpha = 0x40;
    if ((s32)*(u8 *)((u8 *)menu + 0x30) == 2) {
        alpha = 0x80;
    }
    fn_80009B80((u8)alpha);
    fn_8000A248();
    fn_8006ECCC(*(s32 *)((u8 *)menu + 0x64), lbl_80332000, 6);
    fn_8000A258();
    fn_8000A174(lbl_80332000, 0x11);
    fn_8000A248();
    fn_80007898(1);
    t2 = *(s16 *)(rect + 2);
    t6 = *(s16 *)(rect + 6);
    t0 = lbl_8036830C;
    t4 = *(s16 *)(rect + 4);
    fn_8000770C(lbl_8036B708, lbl_8036B700, (f32)lbl_8036830C, (f32)*(s16 *)(rect + 2), (f32)(s16)(t4 - t0),
                     (f32)(s16)(t6 - t2));
    fn_8000A258();
    fn_80009B80(0x80);
    fn_8000A248();
    fn_80056B0C(*(s32 *)((u8 *)menu + 0x60));
    fn_801E6CEC(menu);
    fn_8000A258();
    fn_80009BC0((void *)fn_801E551C, 0);
    fn_8000A248();
    switch ((s8)*(u8 *)((u8 *)menu + 0x30)) {
    case 0:
        fn_801E6694(menu);
        break;
    case 1:
        fn_801E601C(menu);
        break;
    case 2:
        fn_801E554C(menu);
        break;
    }
    fn_8000A258();
    fn_80009B98();
    fn_8000A248();
}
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
void fn_801E960C(void *menu);


void fn_801E96D0(void *menu);
#pragma optimization_level 2
void fn_801E97D4(void *arg0);


void fn_801E9864(void *arg0);
#pragma cplusplus on
#pragma cplusplus reset
#pragma optimization_level reset
void fn_801E9958(void *);
#pragma use_lmw_stmw on
#pragma global_optimizer off
/* Initialize a tab menu: look up assets, copy defaults, build text widgets, attach draw callbacks. */
void fn_801E9978(void *menu);


void fn_801E9B80(void *arg0);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

void fn_801E9C24(void);


void *fn_801E9C70(void *arg0);


void fn_801E9D0C(void);


void fn_801E9D3C(s32 arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
/* Reload four map resources and refresh the unit map, preserving unit bitmasks. */
void fn_801E9D68(void);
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
