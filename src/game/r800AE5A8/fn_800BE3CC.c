#include "m2c_prelude.h"

#pragma use_lmw_stmw on

typedef struct Unit_800BE3CC {
    u8 pad00[0x18];
    u16 id; /* 0x18 */
} Unit_800BE3CC;

typedef struct Event_800BE3CC {
    u8 pad00[0x0C];
    u8 type;   /* 0x0C */
    u8 pad0D[7];
    s16 arg0;  /* 0x14 */
    s16 arg1;  /* 0x16 */
    s16 kind;  /* 0x18 */
} Event_800BE3CC;

typedef struct Proc_800BE3CC {
    u8 pad00[0x34];
    s32 type;  /* 0x34 */
    void *fn;  /* 0x38 */
} Proc_800BE3CC;

typedef struct TalkQuery_800BE3CC {
    s16 kind;  /* 0x00 */
    u16 pad02;
    u16 pad04;
    s16 id0;   /* 0x06 */
    s16 id1;   /* 0x08 */
    u8 pad0A[6];
} TalkQuery_800BE3CC;

Proc_800BE3CC *fn_8000CAA0(void *, s32);
void *fn_8000D354(void *);
Event_800BE3CC *fn_80013B60(Event_800BE3CC *);
u32 fn_80019E8C(const char *);
u32 fn_80019EAC(s16);
void *fn_800A8524(Unit_800BE3CC *, Unit_800BE3CC *, u8);
const char *fn_800C273C(Event_800BE3CC *, u16);
void fn_8011D908(void *, s32);
void fn_800BE57C(void);
extern u8 lbl_8028D544[0x1C];
extern TalkQuery_800BE3CC lbl_8031FFC0;

static inline u8 MatchEvent(Event_800BE3CC *ev) {
    u32 a, b, qa, qb;

    if (lbl_8031FFC0.kind != ev->kind) {
        return 0;
    }
    a = fn_80019E8C(fn_800C273C(ev, ev->arg0));
    b = fn_80019E8C(fn_800C273C(ev, ev->arg1));
    qa = fn_80019EAC(lbl_8031FFC0.id0);
    qb = fn_80019EAC(lbl_8031FFC0.id1);
    if (qa == a && qb == b) {
        return 1;
    }
    if (qa == b && qb == a) {
        return 1;
    }
    return 0;
}

static inline u8 HasTalkEvent(void) {
    Event_800BE3CC *ev;

    for (ev = fn_80013B60(NULL); ev != NULL; ev = fn_80013B60(ev)) {
        if ((s32)ev->type == 0xD && MatchEvent(ev)) {
            return 1;
        }
    }
    return 0;
}

s32 fn_800BE3CC(Unit_800BE3CC *u0, Unit_800BE3CC *u1, u8 kind, s32 arg3) {
    void *talk;

    if (u0 == NULL || u1 == NULL) {
        return 0;
    }
    lbl_8031FFC0.id0 = u0->id;
    lbl_8031FFC0.id1 = u1->id;
    lbl_8031FFC0.kind = kind;
    if (HasTalkEvent()) {
        Proc_800BE3CC *p = fn_8000CAA0(lbl_8028D544, arg3);
        p->type = 0xD;
        p->fn = fn_800BE57C;
        return 1;
    }
    talk = fn_800A8524(u0, u1, kind);
    if (fn_8000D354(talk) != 0) {
        fn_8011D908(talk, arg3);
        return 1;
    }
    return 0;
}
#pragma use_lmw_stmw reset
