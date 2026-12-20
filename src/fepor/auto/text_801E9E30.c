// Segment 0x801e9e30-0x801ea514 of fepor unit text_801E4540 (tools/carve.py).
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

void fn_801E9E30(s32 *arg0, const u8 *arg1) {
    void fn_800C428C(void *);
    void fn_801EA7BC(s32 *, s32 *, u8 *);
    struct {s32 count; void *prev,*next;} list;
    struct Key { u8 value; } sp10,spC,sp8;
    u32 var_r0;
    void *var_r29;
    u32 n;
    u32 temp_r6;
    u32 temp_r8;
    void *temp_r9;
    u32 temp_r5;
    u32 node8;
    void *tmp;
    void *var_r7;
    s32 temp_r0;
    u32 var_r3;
    u32 half;
    void *temp_r3;

    temp_r0 = arg0[0];
    switch (temp_r0) {
    case 0: case 1: break;
    case 2: {
        temp_r6 = (u32)arg0[2];
        temp_r8 = *(u32 *)(temp_r6 + 4);
        temp_r5 = *(u32 *)(temp_r6 + 8);
        node8 = *(u32 *)(temp_r8 + 8);
        if ((s8)*(u8 *)(node8 + 3) < (s8)*(u8 *)(temp_r5 + 3)) {
            tmp = *(void **)temp_r6;
            *(void **)temp_r6 = *(void **)((u8 *)temp_r6 + 4);
            *(void **)((u8 *)temp_r6 + 4) = tmp;
            tmp = *(void **)temp_r8;
            *(void **)temp_r8 = *(void **)((u8 *)temp_r8 + 4);
            *(void **)((u8 *)temp_r8 + 4) = tmp;
            tmp = (void *)arg0[1];
            arg0[1] = arg0[2];
            arg0[2] = (s32)tmp;
        }
        break;
    }
    default: {
        typedef struct N9 { struct N9 *prev; struct N9 *next; } N9;
        typedef struct L9 { s32 count; N9 s; } L9;
        N9 *node;
        u32 h;
        N9 *last;
        h = (u32)temp_r0 >> 1;
        node = ((L9 *)arg0)->s.next;
        for (n=h;n!=0;--n) node=node->next;
        list.count = 0;
        list.next = &list.prev;
        list.prev = &list.prev;
        last = ((L9 *)arg0)->s.prev;
        node->prev->next = last->next;
        last->next->prev = node->prev;
        ((N9 *)list.prev)->next = node;
        node->prev = (N9 *)list.prev;
        list.prev = last;
        last->next = (N9 *)&list.prev;
        list.count = ((L9 *)arg0)->count - h;
        ((L9 *)arg0)->count = h;
        sp10.value = *arg1;
        fn_801E9E30(arg0, &sp10.value);
        spC.value = *arg1;
        fn_801E9E30(&list.count, &spC.value);
        sp8.value = *arg1;
        fn_801EA7BC(arg0, &list.count, &sp8.value);
        var_r29 = list.next;
        if (var_r29 != &list.prev) {
            void *last = list.prev;
            *(void **)((u8 *)*(void **)var_r29 + 4) = *(void **)((u8 *)last + 4);
            **(void ***)((u8 *)last + 4) = *(void **)var_r29;
            while (var_r29 != &list.prev) {
                temp_r3 = var_r29;
                var_r29 = *(void **)((u8 *)var_r29 + 4);
                fn_800C428C(temp_r3);
                list.count -= 1;
            }
        }
    }
    }
}

static inline void SwapPtr(void **a, void **b) { void *t = *a; *a = *b; *b = t; }
void fn_801EA018(void *arg0, const u8 *arg1) {
    typedef struct Node {
        struct Node *prev;
        struct Node *next;
        u8 *data;
    } Node;

    typedef struct Sentinel {
        struct Node *prev;
        struct Node *next;
    } Sentinel;

    typedef struct List {
        s32 count;
        Sentinel sentinel;
    } List;

    typedef struct Cmp {
        u8 v;
        u8 pad[3];
    } Cmp;

    void fn_800C428C(void *);
    void fn_801EA618(void *, void *, u8 *);

    List other;
    Cmp cmp0;
    Cmp cmp1;
    Cmp cmp2;
    Node *first;
    Node *second;
    Node *node;
    u32 half;
    Node *last;
    Node *cur;
    Node *temp;
    u32 n;

    switch (((List *)arg0)->count) {
    case 0:
    case 1:
        break;
    case 2: {
        u8 *a;
        u8 *b;
        u8 lt;

        first = ((List *)arg0)->sentinel.next;
        second = first->next;
        a = first->data;
        b = second->data;
        if ((s8)b[1] == (s8)a[1]) {
            lt = (s8)b[3] < (s8)a[3];
        } else {
            lt = (s8)b[1] < (s8)a[1];
        }
        if (lt) {
            SwapPtr((void **)&first->prev, (void **)&first->next);
            SwapPtr((void **)&second->prev, (void **)&second->next);
            SwapPtr((void **)&((List *)arg0)->sentinel.prev, (void **)&((List *)arg0)->sentinel.next);
        }
        break;
    }
    default:
        half = (u32)((List *)arg0)->count >> 1;
        node = ((List *)arg0)->sentinel.next;
        for (n = half; n != 0; --n) {
            node = node->next;
        }
        other.count = 0;
        other.sentinel.next = (Node *)&other.sentinel;
        other.sentinel.prev = (Node *)&other.sentinel;
        last = ((List *)arg0)->sentinel.prev;
        node->prev->next = last->next;
        last->next->prev = node->prev;
        other.sentinel.prev->next = node;
        node->prev = other.sentinel.prev;
        other.sentinel.prev = last;
        last->next = (Node *)&other.sentinel;
        other.count = ((List *)arg0)->count - half;
        ((List *)arg0)->count = half;
        cmp0.v = *arg1;
        fn_801EA018(arg0, &cmp0.v);
        cmp1.v = *arg1;
        fn_801EA018(&other, &cmp1.v);
        cmp2.v = *arg1;
        fn_801EA618(arg0, &other, &cmp2.v);
        first = other.sentinel.next;
        if (first != (Node *)&other.sentinel) {
            last = other.sentinel.prev;
            first->prev->next = last->next;
            last->next->prev = first->prev;
            while (first != (Node *)&other.sentinel) {
                cur = first;
                first = first->next;
                fn_800C428C(cur);
                other.count--;
            }
        }
        break;
    }
}

void fn_801EA248(s32 *arg0, const u8 *arg1) {
    void fn_800C428C(void *);
    void fn_801EA514(s32 *, s32 *, u8 *);
    struct {s32 count; void *prev,*next;} list;
    struct Key { u8 value; } sp10,spC,sp8;
    void *temp_r3;
    void *var_r29;
    void *node8;
    unsigned n;
    void *temp_r8;
    void *tmp;
    void *temp_r5;
    void *temp_r9;
    void *var_r7;
    s32 temp_r0;
    void *temp_r6;
    u32 half;

    temp_r0 = arg0[0];
    switch (temp_r0) {
    case 0:
    case 1:
        break;
    case 2: {
        typedef struct N8 { struct N8 *prev; struct N8 *next; u8 *data; } N8;
        u8 *a;
        N8 *f;
        u8 *b;
        N8 *s;
        f = (N8 *)arg0[2];
        s = f->next;
        a = f->data;
        b = s->data;
        if ((s8)*b < (s8)*a) {
            SwapPtr((void **)&f->prev, (void **)&f->next);
            SwapPtr((void **)&s->prev, (void **)&s->next);
            SwapPtr((void **)&arg0[1], (void **)&arg0[2]);
        }
        break;
    }
    default: {
        typedef struct N9 { struct N9 *prev; struct N9 *next; } N9;
        typedef struct L9 { s32 count; N9 s; } L9;
        N9 *node;
        u32 h;
        N9 *last;
        h = (u32)temp_r0 >> 1;
        node = ((L9 *)arg0)->s.next;
        for (n = h; n != 0; --n) {
            node = node->next;
        }
        list.count = 0;
        list.next = &list.prev;
        list.prev = &list.prev;
        last = ((L9 *)arg0)->s.prev;
        node->prev->next = last->next;
        last->next->prev = node->prev;
        ((N9 *)list.prev)->next = node;
        node->prev = (N9 *)list.prev;
        list.prev = last;
        last->next = (N9 *)&list.prev;
        list.count = ((L9 *)arg0)->count - h;
        ((L9 *)arg0)->count = h;
        sp10.value = *arg1;
        fn_801EA248(arg0, &sp10.value);
        spC.value = *arg1;
        fn_801EA248(&list.count, &spC.value);
        sp8.value = *arg1;
        fn_801EA514(arg0, &list.count, &sp8.value);
        var_r29 = list.next;
        if (var_r29 != &list.prev) {
            void *last = list.prev;
            *(void **)((u8 *)*(void **)var_r29 + 4) = *(void **)((u8 *)last + 4);
            **(void ***)((u8 *)last + 4) = *(void **)var_r29;
            while (var_r29 != &list.prev) {
                temp_r3 = var_r29;
                var_r29 = *(void **)((u8 *)var_r29 + 4);
                fn_800C428C(temp_r3);
                list.count--;
            }
        }
    }
    }
}
void fn_801EA430(void *arg0) {
    void fn_800C428C(void *);
    void *head;
    void *cur;
    void *end;
    void *self = arg0;
    void *node;
    void *a;
    head = (u8 *)self + 4;
    cur = *(void **)((u8 *)self + 8);
    while (cur != head) {
        if ((s8)*(u8 *)*(void **)((u8 *)cur + 8) < 0) {
            end = *(void **)((u8 *)cur + 4);
            while (end != head) {
                if ((s8)*(u8 *)*(void **)((u8 *)end + 8) >= 0) break;
                end = *(void **)((u8 *)end + 4);
            }
            if (cur != end) goto erase;
            goto done;
erase:
            a = *(void **)end;
            *(void **)((u8 *)*(void **)cur + 4) = *(void **)((u8 *)a + 4);
            **(void ***)((u8 *)a + 4) = *(void **)cur;
            while (cur != end) {
                node = cur;
                cur = *(void **)((u8 *)cur + 4);
                fn_800C428C(node);
                --*(s32 *)self;
            }
done:
            cur = end;
            if (end == head) break;
        }
        cur = *(void **)((u8 *)cur + 4);
    }
}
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
