// Segment 0x8000bf00-0x8000cc88 of fepor unit text_8000AA60 (tools/carve.py).
/* Functions from 0x80006264 to 0x80011968, found by decomp-toolkit. */
#include "common.h"
#include "process.h"

static inline u32 Process_CompareName(const s8 *a, const s8 *b)
{
    while (*a | *b) {
        if (*a != *b) return *a - *b;
        a++;
        b++;
    }
    return 0;
}

static inline u32 Process_CompareNameExt(const u8 *a, const u8 *b)
{
    u32 raw1;
    u32 raw2;
    s32 c1;
    s32 c2;
    goto ld;
cmp:
    if ((s8)raw1 != (s8)raw2)
        return (u32)(c1 - c2);
    a++;
    b++;
ld:
    raw1 = *a;
    raw2 = *b;
    c1 = (s8)raw1;
    c2 = (s8)raw2;
    if ((c1 | c2) != 0)
        goto cmp;
    return 0;
}

static inline void *Process_FindName(const s8 *source)
{
    extern u8 lbl_802A66D8[];
    u8 *entry = lbl_802A66D8;
    s32 i;
    for (i = 0; i < 256; i++, entry += 0x70) {
        if (*(u32 *)entry != 0 && Process_CompareName(*(s8 **)(entry + 0x14), source) == 0) return entry;
    }
    return 0;
}

typedef struct {
    void *unk0;
    void *unk4;
    s32 unk8;
} Struct_8000B090;

extern s32 lbl_802AEE20[5]; // array of 5 pointers
extern f64 lbl_80368C28;    // global float constant
extern u16 jumptable_80283AE8[];

#pragma optimization_level 2

#pragma optimization_level reset

#pragma opt_unroll off

#pragma global_optimizer reset

#pragma global_optimizer on
#pragma opt_strength_reduction on

#pragma optimization_level 4
#pragma scheduling on

#pragma scheduling reset
#pragma optimization_level reset

#pragma optimization_level 3

#pragma optimization_level reset

#pragma opt_unroll reset

#pragma global_optimizer off
#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset
#pragma global_optimizer reset
extern f64 lbl_80368C28;

#pragma global_optimizer off
#pragma scheduling off

#pragma scheduling reset
#pragma global_optimizer reset

#pragma use_lmw_stmw on
#pragma global_optimizer off

#pragma global_optimizer on

#pragma use_lmw_stmw on

extern u16 lbl_80367140;

/* Build XY(Z) translate and optional uniform scale into lbl_80367140's matrix; store z and clear flag 0x800. */

#pragma peephole off

#pragma peephole on

#pragma optimization_level 3

#pragma optimization_level reset

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma global_optimizer off

#pragma global_optimizer reset
void *MemAlloc(s32, void *, s32);

#pragma peephole on

#pragma peephole reset

s32 fn_8000AA60(void *arg0);
#pragma global_optimizer off
s32 fn_8000AB90(void *arg0);
#pragma global_optimizer on
s32 fn_8000ACA0(void *arg0);


s32 fn_8000ACD8(void);
#pragma global_optimizer off
#pragma opt_strength_reduction off
#pragma opt_common_subs off
s32 fn_8000ACE0(void *arg0);
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma global_optimizer reset
s32 fn_8000ADA0(void *arg0);


s32 fn_8000ADE4(void *arg0);


s32 fn_8000AEB4(void *arg0);


s32 fn_8000AF04(void *arg0);


s32 fn_8000AF4C(void *arg0);


s32 fn_8000AF94(void *arg0);


s32 fn_8000AFB4(void *arg0);


void fn_8000AFD4(void *arg0);


void fn_8000B018(void *arg0);


void fn_8000B050(void *arg0);


void fn_8000B090(void *arg0);


s32 fn_8000B0D0(void *arg0);


s32 fn_8000B128(void *arg0);


int fn_8000B180(void *arg0);


void fn_8000B1C0(void *arg0);


s32 fn_8000B1F4(void *arg0);


s32 fn_8000B29C(void *arg0);


s32 fn_8000B344(void *arg0);


s32 fn_8000B37C(void *arg0);
#pragma optimization_level 3
s32 fn_8000B39C(void *arg0);
#pragma optimization_level reset
s32 fn_8000B418(void *arg0);


s32 fn_8000B474(void *arg0);


s32 fn_8000B494(void *arg0);


void fn_8000B4D0(void);


s32 fn_8000B4D4(void *arg0);


s32 fn_8000B4E8(void *arg0);


s32 fn_8000B660(void *arg0);


s32 fn_8000B76C(void *arg0);


s32 fn_8000B78C(void *arg0);


s32 fn_8000B7AC(void *arg0);


s32 fn_8000B7CC(void *arg0);


s32 fn_8000B7EC(void *arg0);


s32 fn_8000B80C(void *arg0);


s32 fn_8000B82C(void *);


extern void *(*lbl_80366DA0)(s32);
extern f32 lbl_80368B94, lbl_80368BB8, lbl_80368B98;
extern u32 lbl_802ADAFC[9];
void fn_8000B850(void *arg0);


void *fn_8000B908(u8 arg0);


u8 fn_8000B920(void *arg0);


void fn_8000B950(void *arg0, void (*arg1)(void *));
#pragma use_lmw_stmw on
#pragma inline_depth(0)
#pragma optimization_level 3
void fn_8000B9A4(void *arg0, void (*arg1)(void *));


void *fn_8000BCA4(u8 *arg0);
#pragma optimization_level 4
void fn_8000BD98(u8 *arg0);
#pragma global_optimizer off
void fn_8000BE54(u32 arg0);
#pragma global_optimizer reset
void fn_8000BF00(u32 arg0) {
    extern u8 lbl_802A66D8[];
    void fn_8000C60C(void *);
    u8 *var_r31;
    s32 var_r30;

    var_r31 = lbl_802A66D8;
    var_r30 = 0;
    do {
        if (*(u32 *)var_r31 == arg0) {
            fn_8000C60C(var_r31);
        }
        var_r30 += 1;
        var_r31 += 0x70;
    } while (var_r30 < 0x100);
}

void fn_8000BF6C(u32 arg0, void (*arg1)(void *)) {
    extern u8 lbl_802A66D8[];
    u8 *var_r31;
    s32 var_r30;

    var_r31 = lbl_802A66D8;
    var_r30 = 0;
    do {
        if (*(u32 *)var_r31 == arg0) {
            arg1(var_r31);
        }
        var_r30 += 1;
        var_r31 += 0x70;
    } while (var_r30 < 0x100);
}

void fn_8000BFEC(void (*arg0)(void *)) {
    extern u8 lbl_802A66D8[];
    u8 *var_r31;
    s32 var_r30;

    var_r31 = lbl_802A66D8;
    var_r30 = 0;
    do {
        if (*(u32 *)var_r31 != 0) {
            arg0(var_r31);
        }
        var_r30 += 1;
        var_r31 += 0x70;
    } while (var_r30 < 0x100);
}

void fn_8000C060(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0xC) = arg1;
}

void fn_8000C068(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 8) = arg1;
}

void fn_8000C070(void *arg0, u32 arg1)
{
    u32 node;
    u32 *ptr;

    ptr = *(u32 **)arg0;
    goto load;
loop:
    if ((node & 0xFFF) == 1 && (s16)(node >> 16) == (s32)(u8)arg1) {
        *(u32 **)((u8 *)arg0 + 4) = ptr;
        *(s32 *)((u8 *)arg0 + 0x10) = 0;
        return;
    }
    ptr = (u32 *)((u8 *)ptr + ((node >> 10) & 0x3C));
load:
    node = *ptr;
    if (node != 0) {
        goto loop;
    }
}

/* Find the first process whose code pointer matches `code`. */
Process *fn_8000C0C0(u32 code) {
    extern u8 lbl_802A66D8[];
    u32 *p = (u32 *)lbl_802A66D8;
    s32 i;

    for (i = 0; i < PROCESS_POOL_COUNT; i++, p += 0x1C) {
        if (*p == code) {
            return (Process *)p;
        }
    }
    return NULL;
}

void fn_8000C188(void *arg0) {
    *(u32*)((char*)arg0 + 0x10) = 0;
}

void fn_8000C194(s32 arg0) {
    void fn_8000C1CC(u32);
    extern u32 lbl_802ADADC[];
    u32 v = lbl_802ADADC[arg0];
    if (v != 0) {
        fn_8000C1CC(v);
    }
}

void fn_8000B850(void *);
void fn_8000C188(void *);
/* Recursively tick a process subtree: run scripts/funcs with timers, then post callbacks and children. */
void fn_8000C1CC(void *arg0) {
    extern u32 lbl_802ADAFC[9];
    u8 *self;
    u8 *node;
    u8 *child;
    void (*cb)(void *);
    s32 t;
    u32 x;
    u32 y;

    self = (u8 *)arg0;
    node = *(u8 **)(self + 0x24);
    if (node != NULL) {
        child = *(u8 **)(node + 0x24);
        if (child != NULL) {
            fn_8000C1CC(child);
        }
        if (*(u32 *)node != 0 && node[0x2E] == 0) {
            if (node[0x2D] == 0 && ((node[0x2C] & 4) == 0 || (*(u8 **)(node + 0x18))[0x2D] == 0)) {
                for (;;) {
                    if (*(void **)(node + 0x10) == NULL) {
                        fn_8000B850(node);
                    }
                    if (*(void **)(node + 0x10) != NULL) {
                        t = *(s16 *)(node + 0x28);
                        if (t >= 0) {
                            *(s16 *)(node + 0x28) = (s16)(t - 1);
                            if (*(s16 *)(node + 0x28) < 0) {
                                fn_8000C188(node);
                                continue;
                            }
                        }
#if TARGET_PC
                        fe9_wide_proc(node);   /* 16:9: the picture edge its elements belong to */
#endif
                        (*(void (**)(void *))(node + 0x10))(node);
                    }
                    if (node[0x2C] & 1) {
                        goto done1;
                    }
                    break;
                }
            }
            cb = *(void (**)(void *))(node + 0xC);
            if (cb != NULL) {
#if TARGET_PC
                fe9_wide_proc(node);   /* 16:9: the picture edge its elements belong to */
#endif
                cb(node);
            }
            child = *(u8 **)(node + 0x1C);
            if (child != NULL) {
                fn_8000C1CC(child);
            }
        }
    }
done1:

    if (*(u32 *)self != 0 && self[0x2E] == 0) {
        if (self[0x2D] == 0 && ((self[0x2C] & 4) == 0 || (*(u8 **)(self + 0x18))[0x2D] == 0)) {
            for (;;) {
                if (*(void **)(self + 0x10) == NULL) {
                    if (*(u32 *)self != 0 && self[0x2D] == 0 && self[0x2E] == 0 && *(void **)(self + 0x10) == NULL) {
                        for (;;) {
                            x = **(u32 **)(self + 4);
                            y = lbl_802ADAFC[(x >> 8) & 7];
#if TARGET_PC /* opcode table of 32-bit code handles: look the handler up directly instead of a
               load fault plus a jump fault per script command */
                            if (((u8 (*)(void *))fe9_p32(*(u32 *)fe9_i2p(y + ((x & 0xFF) << 2))))(self)
#else
                            if (((u8 (*)(void *))(*(u32 *)(y + ((x & 0xFF) << 2))))(self)
#endif
                                && *(u32 *)self != 0 && self[0x2D] == 0) {
                                if (self[0x2E] == 0) {
                                    continue;
                                }
                            }
                            break;
                        }
                    }
                }
                if (*(void **)(self + 0x10) != NULL) {
                    t = *(s16 *)(self + 0x28);
                    if (t >= 0) {
                        *(s16 *)(self + 0x28) = (s16)(t - 1);
                        if (*(s16 *)(self + 0x28) < 0) {
                            *(void **)(self + 0x10) = NULL;
                            continue;
                        }
                    }
#if TARGET_PC
                    fe9_wide_proc(self);   /* 16:9: the picture edge its elements belong to */
#endif
                    (*(void (**)(void *))(self + 0x10))(self);
                }
                if (self[0x2C] & 1) {
                    goto done2;
                }
                break;
            }
        }
        cb = *(void (**)(void *))(self + 0xC);
        if (cb != NULL) {
#if TARGET_PC
            fe9_wide_proc(self);   /* 16:9: the picture edge its elements belong to */
#endif
            cb(self);
        }
        node = *(u8 **)(self + 0x1C);
        if (node != NULL) {
            child = *(u8 **)(node + 0x24);
            if (child != NULL) {
                fn_8000C1CC(child);
            }
            if (*(u32 *)node != 0 && node[0x2E] == 0) {
                if (node[0x2D] == 0 && ((node[0x2C] & 4) == 0 || (*(u8 **)(node + 0x18))[0x2D] == 0)) {
                    for (;;) {
                        if (*(void **)(node + 0x10) == NULL) {
                            fn_8000B850(node);
                        }
                        if (*(void **)(node + 0x10) != NULL) {
                            t = *(s16 *)(node + 0x28);
                            if (t >= 0) {
                                *(s16 *)(node + 0x28) = (s16)(t - 1);
                                if (*(s16 *)(node + 0x28) < 0) {
                                    fn_8000C188(node);
                                    continue;
                                }
                            }
#if TARGET_PC
                            fe9_wide_proc(node);   /* 16:9: the picture edge its elements belong to */
#endif
                            (*(void (**)(void *))(node + 0x10))(node);
                        }
                        if (node[0x2C] & 1) {
                            goto done2;
                        }
                        break;
                    }
                }
                cb = *(void (**)(void *))(node + 0xC);
                if (cb != NULL) {
#if TARGET_PC
                    fe9_wide_proc(node);   /* 16:9: the picture edge its elements belong to */
#endif
                    cb(node);
                }
                child = *(u8 **)(node + 0x1C);
                if (child != NULL) {
                    fn_8000C1CC(child);
                }
            }
        }
    }
done2:
#if TARGET_PC
    fe9_wide_proc(0);
#endif
    ;
}

s32 fn_8000C510(void) {
    extern void *lbl_80367148;
    extern u8 lbl_802AD6D8[];

    return ((s32)lbl_80367148 - (s32)lbl_802AD6D8) / 4;
}

void fn_8000C52C(s32 arg0) {
    extern s32 *lbl_80367148;
    s32 *temp_r4;

    temp_r4 = lbl_80367148 - 1;
    lbl_80367148 = temp_r4;
    *temp_r4 = arg0;
}

void *fn_8000C540(void) {
    void fn_8000C60C(void *);
    extern void **lbl_80367148;
    extern u8 lbl_802A66D8[];
    void **p;
    void *result;
    u8 *entry;
    s32 i;

    p = lbl_80367148;
    result = *p;
    if (result != NULL) {
        lbl_80367148 = p + 1;
        return result;
    }
    entry = lbl_802A66D8;
    for (i = 0x100; i != 0; i--) {
        if (*(void **)entry != NULL) {
            if ((entry[0x2C] & 0x10) != 0) {
                fn_8000C60C(entry);
                return fn_8000C540();
            }
        }
        entry += 0x70;
    }
    return NULL;
}

void fn_8000C5B8(void *arg0) {
    u8 temp_r4;
    void *temp_r4_2;

    temp_r4 = M2C_FIELD(arg0, u8 *, 0x2C);
    if (temp_r4 & 2) {
        M2C_FIELD(arg0, u8 *, 0x2C) = (u8) (temp_r4 & 0xFFFFFFFD);
        temp_r4_2 = M2C_FIELD(arg0, void **, 0x18);
        M2C_FIELD(temp_r4_2, u8 *, 0x2D) = (u8) (M2C_FIELD(temp_r4_2, u8 *, 0x2D) - 1);
    }
}

void fn_8000C5E0(void *arg0) {
    void *temp_r4;

    if ((void *) M2C_FIELD(arg0, void **, 0x18) != NULL) {
        M2C_FIELD(arg0, u8 *, 0x2C) = (u8) (M2C_FIELD(arg0, u8 *, 0x2C) | 2);
        temp_r4 = M2C_FIELD(arg0, void **, 0x18);
        M2C_FIELD(temp_r4, u8 *, 0x2D) = (u8) (M2C_FIELD(temp_r4, u8 *, 0x2D) + 1);
    }
}

int fn_8000C60C(void *arg0) {
    extern u32 lbl_802ADADC[8];
    int fn_8000C6AC(void *);
    u32 *p = (u32 *)arg0;
    u32 *q;
    u32 idx;
    u32 head;

    if (arg0) {
        q = (u32 *)p[8];
        if (q) {
            q[9] = p[9];
        }
        q = (u32 *)p[9];
        if (q) {
            q[8] = p[8];
        }
        idx = p[6];
        if (idx > 8) {
            q = (u32 *)idx;
            if (q[7] == (u32)arg0) {
                q[7] = p[9];
            }
        } else {
            head = lbl_802ADADC[idx];
            if (head == (u32)arg0) {
                lbl_802ADADC[idx] = p[9];
            }
        }
        p[8] = 0;
        p[9] = 0;
#if TARGET_PC
        ((void (*)(void *))fn_8000C6AC)(arg0); /* r3 still holds the process on the console */
#else
        fn_8000C6AC((void *)arg0);
#endif
    }
}

/* Recursively destroy a process tree (next and child), run destructors, and return nodes to the freelist. */
void fn_8000C6AC(Process *proc) {
    void fn_8000C52C(void *);
    extern void **lbl_80367148;
    Process *node;
    Process *child;
    void **slot;

    node = proc->next;
    if (node != NULL) {
        child = node->next;
        if (child != NULL) {
            if (child->next != NULL) {
                fn_8000C6AC(child->next);
            }
            if (child->child != NULL) {
                fn_8000C6AC(child->child);
            }
            if ((child->flags & PROCESS_FLAG_ENDED) == 0) {
                if (child->destructor != NULL) {
                    child->destructor(child);
                }
                fn_8000C52C(child);
                child->code = NULL;
                child->func = NULL;
                child->flags |= PROCESS_FLAG_ENDED;
                if (child->flags & PROCESS_FLAG_LOCKED) {
                    child->parent->lock_cnt -= 1;
                }
            }
        }
        child = node->child;
        if (child != NULL) {
            if (child->next != NULL) {
                fn_8000C6AC(child->next);
            }
            if (child->child != NULL) {
                fn_8000C6AC(child->child);
            }
            if ((child->flags & PROCESS_FLAG_ENDED) == 0) {
                if (child->destructor != NULL) {
                    child->destructor(child);
                }
                fn_8000C52C(child);
                child->code = NULL;
                child->func = NULL;
                child->flags |= PROCESS_FLAG_ENDED;
                if (child->flags & PROCESS_FLAG_LOCKED) {
                    child->parent->lock_cnt -= 1;
                }
            }
        }
        if ((node->flags & PROCESS_FLAG_ENDED) == 0) {
            if (node->destructor != NULL) {
                node->destructor(node);
            }
            slot = (void **)((u8 *)lbl_80367148 - 4);
            lbl_80367148 = slot;
            *slot = node;
            node->code = NULL;
            node->func = NULL;
            node->flags |= PROCESS_FLAG_ENDED;
            if (node->flags & PROCESS_FLAG_LOCKED) {
                node->parent->lock_cnt -= 1;
            }
        }
    }
    node = proc->child;
    if (node != NULL) {
        child = node->next;
        if (child != NULL) {
            if (child->next != NULL) {
                fn_8000C6AC(child->next);
            }
            if (child->child != NULL) {
                fn_8000C6AC(child->child);
            }
            if ((child->flags & PROCESS_FLAG_ENDED) == 0) {
                if (child->destructor != NULL) {
                    child->destructor(child);
                }
                fn_8000C52C(child);
                child->code = NULL;
                child->func = NULL;
                child->flags |= PROCESS_FLAG_ENDED;
                if (child->flags & PROCESS_FLAG_LOCKED) {
                    child->parent->lock_cnt -= 1;
                }
            }
        }
        child = node->child;
        if (child != NULL) {
            if (child->next != NULL) {
                fn_8000C6AC(child->next);
            }
            if (child->child != NULL) {
                fn_8000C6AC(child->child);
            }
            if ((child->flags & PROCESS_FLAG_ENDED) == 0) {
                if (child->destructor != NULL) {
                    child->destructor(child);
                }
                fn_8000C52C(child);
                child->code = NULL;
                child->func = NULL;
                child->flags |= PROCESS_FLAG_ENDED;
                if (child->flags & PROCESS_FLAG_LOCKED) {
                    child->parent->lock_cnt -= 1;
                }
            }
        }
        if ((node->flags & PROCESS_FLAG_ENDED) == 0) {
            if (node->destructor != NULL) {
                node->destructor(node);
            }
            slot = (void **)((u8 *)lbl_80367148 - 4);
            lbl_80367148 = slot;
            *slot = node;
            node->code = NULL;
            node->func = NULL;
            node->flags |= PROCESS_FLAG_ENDED;
            if (node->flags & PROCESS_FLAG_LOCKED) {
                node->parent->lock_cnt -= 1;
            }
        }
    }
    if ((proc->flags & PROCESS_FLAG_ENDED) == 0) {
        if (proc->destructor != NULL) {
            proc->destructor(proc);
        }
        slot = (void **)((u8 *)lbl_80367148 - 4);
        lbl_80367148 = slot;
        *slot = proc;
        proc->code = NULL;
        proc->func = NULL;
        proc->flags |= PROCESS_FLAG_ENDED;
        if (proc->flags & PROCESS_FLAG_LOCKED) {
            proc->parent->lock_cnt -= 1;
        }
    }
}

void *fn_8000CA64(u32 *code, u32 arg1) {
    void *fn_8000CAA0(u32 *code, s32 parent);
    void *fn_8000CAF0(u32 *code, s32 parent);
    u32 var_r4;

    var_r4 = arg1;
    if (var_r4 == 0U) {
        var_r4 = 3U;
    }
    if ((s32)var_r4 < 0) {
        return fn_8000CAA0(code, (s32)var_r4);
    }
    return fn_8000CAF0(code, (s32)var_r4);
}

void *fn_8000CAA0(u32 *code, s32 parent) {
    void *fn_8000CAF0(u32 *code, s32 parent);
    void *temp_r3;
    void *temp_r5;

    temp_r3 = fn_8000CAF0(code, parent);
    if ((u32) M2C_FIELD(temp_r3, u32 *, 0) == 0U) {
        return NULL;
    }
    M2C_FIELD(temp_r3, u8 *, 0x2C) = (u8) (M2C_FIELD(temp_r3, u8 *, 0x2C) | 2);
    temp_r5 = M2C_FIELD(temp_r3, void **, 0x18);
    M2C_FIELD(temp_r5, u8 *, 0x2D) = (u8) (M2C_FIELD(temp_r5, u8 *, 0x2D) + 1);
    return temp_r3;
}

void *fn_8000CAF0(u32 *code, s32 parent) {
    Process *fn_8000C540(void);
    extern u8 lbl_80267CB0[];
    extern Process *lbl_802ADADC[];
    Process *p;
    p = fn_8000C540();
    p->code = code;
    p->script = (u32 **)code;
    p->destructor = 0;
    p->post = 0;
    p->func = 0;
    p->name = (char *)lbl_80267CB0 + 0x78;
    p->parent = 0;
    p->child = 0;
    p->prev = 0;
    p->next = 0;
    p->timer = -1;
    p->unk_2A = 255;
    p->flags = 8;
    p->lock_cnt = 0;
    p->pause = 0;
    if ((u32)parent < 8) {
        p->unk_2B = 0;
        if (lbl_802ADADC[parent]) {
            lbl_802ADADC[parent]->prev = p;
            p->next = lbl_802ADADC[parent];
        }
        p->parent = (Process *)parent;
        lbl_802ADADC[parent] = p;
    } else {
        p->unk_2B = ((Process *)parent)->unk_2B;
        if (((Process *)parent)->child) {
            ((Process *)parent)->child->prev = p;
            p->next = ((Process *)parent)->child;
        }
        ((Process *)parent)->child = p;
        p->parent = (Process *)parent;
    }
    if (p->code && p->lock_cnt == 0 && p->pause == 0 && p->func == 0) {
        u32 *table = lbl_802ADAFC;
        for (;;) {
            u32 x = *(u32 *)p->script;
            u32 y = table[(x >> 8) & 7];
            if (((u8 (*)(void *))(*(u32 *)(y + ((x & 255) << 2))))(p)
                && p->code && p->lock_cnt == 0) {
                if (p->pause == 0) continue;
            }
            break;
        }
    }
    p->flags &= ~8;
    return p;
}

extern void *fn_8000A738(void *, s32);
extern void fn_8000B5F0(void *);
extern void fn_8000B70C(void *);
void fn_8000CC88(void);


u32 fn_8000CD60(void);


void fn_8000CD80(s32 arg0);


s32 fn_8000CD88(s32 arg0);
#pragma global_optimizer off
s32 fn_8000CE68(s32 arg0);
#pragma global_optimizer off
s32 fn_8000CEE4(s32 arg0);
#pragma global_optimizer reset
void fn_8000CF4C(u32 arg0);


void fn_8000D048(void);


s32 fn_8000D1B4(s32 arg0);


typedef struct HashKey {
    u32 h1;
    u32 h2;
} HashKey;

#pragma opt_strength_reduction reset
#pragma use_lmw_stmw reset
#pragma inline_depth reset
#pragma global_optimizer on
#pragma optimization_level 4
s32 fn_8000D1D0(s8 *str);

s32 fn_8000D2BC(s8 *str);
#pragma optimization_level reset
#pragma global_optimizer reset
extern struct UnkStruct_802AEE80 gUnk_802AEE80;

extern s32 gUnknown_0x80369C84;
extern s32 gUnknown_0x80369C88;

