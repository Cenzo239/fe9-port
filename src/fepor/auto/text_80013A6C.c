// Segment 0x80013a6c-0x80014790 of fepor unit text_800119C0 (tools/carve.py).
/* Functions from 0x800119C0 to 0x80016EE8, found by decomp-toolkit. */
#include "common.h"

u16 *fn_800119C0(void);


s32 fn_800119D0(void);


s32 fn_800119D8(void);


void *fn_800119E0(void *arg0, s16 arg1);


void fn_80011A5C(void *arg0);


void fn_80011D20(void);


void fn_80011EDC(void *arg0);
#pragma global_optimizer off
#pragma scheduling off
void fn_80013778(void *arg0, u8 *arg1);
#pragma scheduling reset
#pragma global_optimizer on
void fn_80013864(void);


void fn_80013874(void *arg0);


s32 fn_80013880(void);


s32 fn_800138BC(void *arg0);


u32 fn_800138F4(void);
#pragma dont_inline on
#pragma scheduling off
void fn_80013A6C(s32 arg0) {
    extern u8 *lbl_80367180;
    extern s32 lbl_80367188;

    s32 **top;

    top = (s32 **)(lbl_80367180 + 0x18);
    *(*top)++ = arg0;

    lbl_80367188++;
}

#pragma scheduling reset
s32 fn_80013A90(void *arg0) {
    extern s32 lbl_803671A4;
    extern s32 lbl_80367180;
    extern s32 lbl_8036718C;
    extern s32 lbl_80367184;
    extern s32 lbl_80367188;
    u32 fn_8000D354(void *);
    void fn_800142B0(s32);

    u32 result;
    s32 context;
    s32 zero;

    context = lbl_803671A4;
    lbl_80367180 = context;
    lbl_8036718C = *(s32 *)((u8 *)context + 0x18);
    result = fn_8000D354(arg0);
    lbl_80367184 = result;
    if (result == 0U) {
        fn_800142B0(5);
        return 0;
    }
    zero = 0;
    lbl_80367188 = zero;
    return 1;
}

#pragma global_optimizer off
s32 fn_80013AE8(void *arg0, void *arg1, u8 arg2)
{
    extern s16 lbl_8036719E;
    extern s16 lbl_8036719C;
    extern u8 *lbl_803671A0;
    extern s32 lbl_803671A8;
    void fn_8000D3EC(void *, void *);
    s32 index;
    s32 nextRaw;
    u8 *base;
    u8 *entry;

    index = lbl_8036719E;
    nextRaw = index + 1;
    base = lbl_803671A0;
    entry = base + (index << 4);
    lbl_8036719E = nextRaw;
    if ((s16)nextRaw > lbl_8036719C) {
        lbl_803671A8 = 9;
        return 0;
    }
    *(void **)(entry + 0) = arg0;
    *(void **)(entry + 4) = arg1;
    *(u32 *)(entry + 8) = 0;
    entry[0xD] = arg2;
    entry[0xC] = 0;
    fn_8000D3EC(arg0, entry);
    return 1;
}
#pragma global_optimizer on
u32 fn_80013B60(void *arg0) {
    extern void *lbl_80367190;
    void *owner;
    void *p;
    u32 ret;

    if (arg0 == NULL) {
        return **(u32 **)((u8 *)lbl_80367190 + 0x28);
    }
    owner = *(void **)((u8 *)arg0 + 8);
    ret = (*(u32 **)((u8 *)owner + 0x28))[*(s16 *)((u8 *)arg0 + 0x10) + 1];
    if (ret != 0) {
        return ret;
    }
    for (p = *(void **)((u8 *)owner + 0x1C); p != NULL; p = *(void **)((u8 *)p + 0x1C)) {
        if ((s32)*(u8 *)((u8 *)p + 3) != 0x53) {
            break;
        }
    }
    if (p == NULL) {
        return 0;
    }
    return **(u32 **)((u8 *)p + 0x28);
}

void fn_80013BD4(void) {
    extern void *lbl_80367190;
    void fn_8000D3EC(void *, void *);

    void *name;
    s32 offset;
    void *entry;
    u8 *node;

    node = (u8 *)lbl_80367190;
    while (node != NULL) {
        if ((s32)node[0] == 'c' && (s32)node[1] == 'm' &&
            (s32)node[2] == 'b' && (s32)node[3] == 'S') {
            offset = 0;
            node[3] = ' ';

            for (;;) {
                entry = *(void **)(*(u8 **)(node + 0x28) + offset);
                if (entry == NULL) {
                    break;
                }

                name = *(void **)entry;
                if (name != NULL) {
                    fn_8000D3EC(name, entry);
                }
                offset += 4;
            }
        }
        node = *(u8 **)(node + 0x1C);
    }
}

s32 fn_80013C78(char *name) {
    /* Mark a CM script sleeping (by name, or the last one) and unregister its hashed command names. */
    void fn_8000D1D0(void *);
    extern void *lbl_80367190;
    void *node;
    void *last;
    s32 i;
    u32 **entries;

    if (name == NULL || *name == 0) {
        last = lbl_80367190;
        while (M2C_FIELD(last, void **, 0x1C) != NULL) {
            last = M2C_FIELD(last, void **, 0x1C);
        }
        node = last;
        if (node == NULL) {
            return 0;
        }
    } else {
        for (node = lbl_80367190; node != NULL; node = M2C_FIELD(node, void **, 0x1C)) {
            if (strcmp((u8 *)node + 4, name) == 0) {
                goto found;
            }
        }
        return 0;
    }
found:
    M2C_FIELD(node, u8 *, 3) = 'S';
#if TARGET_PC /* the entry list and its entries are 32-bit slots */
    for (i = 0; ; i++) {
        u32 *list = (u32 *)fe9_p32(M2C_FIELD(node, u32 *, 0x28));
        u32 *e = (u32 *)fe9_p32(list[i]);
        if (e == NULL) {
            break;
        }
        if (*e != 0) {
            fn_8000D1D0(fe9_p32(*e));
        }
    }
#else
    for (i = 0; ; i++) {
        entries = M2C_FIELD(node, u32 ***, 0x28);
        if (entries[i] == NULL) {
            break;
        }
        if (*entries[i] != 0) {
            fn_8000D1D0((void *)*entries[i]);
        }
    }
#endif
    return 1;
}

s32 fn_80013D4C(void)
{
    /* Free the last loaded CM script: unregister its names, unlink it, and release its file. */
    extern void *lbl_80367190;
    extern u16 lbl_80367196;
    extern s32 lbl_803671A8;
    extern void fn_8000D1D0(void *);
    extern void fn_8005C7E8(void *);

    u8 *node;
    u8 *prev;
    u8 *next;
    u8 *head;
    void *entry;
    void *name;
    s32 offset;

    node = (u8 *)lbl_80367190;
    lbl_803671A8 = 0;

    while ((next = *(u8 **)(node + 0x1C)) != 0) {
        node = next;
    }

    if (node == 0) {
        lbl_803671A8 = 1;
        return 0;
    }

    lbl_80367196 -= *(u16 *)(node + 0x22);

    offset = 0;

    while (1) {
        entry = *(void **)(*(u8 **)(node + 0x28) + offset);

        if (entry == 0) {
            break;
        }

        name = *(void **)entry;

        if (name != 0) {
            fn_8000D1D0(name);
        }

        offset += 4;
    }

    head = (u8 *)lbl_80367190;

    if (head != node) {
        prev = head;
        while ((next = *(u8 **)(prev + 0x1C)) != node) {
            prev = next;
        }

        *(u32 *)(prev + 0x1C) = 0;
    }

    fn_8005C7E8(node);

    return 1;
}

s32 fn_80013E24(s32 arg0) {
    void fn_800140B4(void *, u8);
    u32 fn_8005C6A0(s32);
    void *fn_8005C84C(s32);
    void fn_8005C4C4(s32, u32);
    extern void *lbl_80367190;
    extern s32 lbl_803671A8;
    u32 loaded;
    u8 *p;
    u8 *node;
    u8 *next;
    u8 a,b,c;
    loaded=(fn_8005C6A0(arg0)>>14)&1;
    p=fn_8005C84C(arg0);
#if TARGET_PC
    /* the .cmb script file is little-endian on disc and the console swaps its header to its
       own (big-endian) order; the host is little-endian: no swap */
    if (0) {
#else
    if (!loaded) {
#endif
    a=p[26]; b=p[25]; c=p[24]; p[24]=p[27]; p[25]=a; p[26]=b; p[27]=c;
a=p[30]; b=p[29]; c=p[28]; p[28]=p[31]; p[29]=a; p[30]=b; p[31]=c;
a=p[0x22]; p[0x22]=p[0x23]; p[0x23]=a;
a=p[38]; b=p[37]; c=p[36]; p[36]=p[39]; p[37]=a; p[38]=b; p[39]=c;
a=p[42]; b=p[41]; c=p[40]; p[40]=p[43]; p[41]=a; p[42]=b; p[43]=c; }
    node=lbl_80367190;
    lbl_803671A8=0;
    if (node==0) lbl_80367190=p;
    else {
        while ((next=*(u8 **)(node+0x1c))!=0) node=next;
        *(u8 **)(node+0x1c)=p;
    }
    fn_800140B4(p, loaded);
    fn_8005C4C4(arg0,0x4000);
    return 1;
}

void fn_80013F48(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x18) = (s32) M2C_FIELD(arg0, s32 *, 0);
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s8 *, 0x1C) = 0;
}

s32 fn_80013F6C(void *arg0, s32 arg1) {
    extern u8 lbl_80267E28[];
    extern s32 lbl_803671A8;
    extern void *MemAlloc(s32, void *, s32);

    lbl_803671A8 = 0;

    M2C_FIELD(arg0, void **, 0) =
        MemAlloc(arg1 << 2, lbl_80267E28, 0);

    if (M2C_FIELD(arg0, void **, 0) == NULL) {
        lbl_803671A8 = 4;
        return 0;
    }

    M2C_FIELD(arg0, s32 *, 4) = arg1;
    M2C_FIELD(arg0, void **, 0x18) =
        M2C_FIELD(arg0, void **, 0);

    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x0C) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;

    return 1;
}

s32 fn_80014000(s32 arg0, s32 arg1) {
void *MemAlloc(s32, void *, s32);
extern u8 lbl_80267E28[];
extern s16 lbl_80367194, lbl_80367196, lbl_8036719C, lbl_8036719E;
extern s32 lbl_803671A8, lbl_80367190;
extern void *lbl_80367198, *lbl_803671A0;
void *temp;
s32 size=arg0<<2;
lbl_803671A8=0;
lbl_80367190=0;
lbl_80367194=arg0;
lbl_80367196=0;
temp=MemAlloc(size,lbl_80267E28,0);
lbl_80367198=temp;
if(!temp) {lbl_803671A8=4;return 0;}
lbl_8036719C=arg1;
lbl_8036719E=0;
temp=MemAlloc(arg1<<4,lbl_80267E28,0);
lbl_803671A0=temp;
if(!temp) {lbl_803671A8=4;return 0;}
return 1;
}

void fn_800140B4(void *arg0, u8 arg1) {
    void fn_8000D3EC(void *, void *);
    extern u16 lbl_80367196;
    extern u16 lbl_80367194;
    extern s32 lbl_803671A8;

    s32 i;
    u8 *self;
    u8 *entry;
    u8 *walk;
    s32 j;
    u8 pd, pa, pb, pc;
    u8 d, a, b, c;
    u8 *p;
    void *ptr;

    self = (u8 *)arg0;
    if (arg1 != 0) {
        for (i = 0;; i += 4) {
            ptr = *(void **)(*(u8 **)(self + 0x28) + i);
            if (ptr == 0) {
                break;
            }
            if (*(void **)ptr != 0) {
                fn_8000D3EC(*(void **)ptr, ptr);
            }
        }
        return;
    }

    if (*(u32 *)(self + 0x24) != 0) {
        *(u32 *)(self + 0x24) = *(u32 *)(self + 0x24) + (u32)self;
    }
    if (*(u32 *)(self + 0x28) != 0) {
        *(u32 *)(self + 0x28) = *(u32 *)(self + 0x28) + (u32)self;
    }
    *(u16 *)(self + 0x20) = lbl_80367196;
    lbl_80367196 = lbl_80367196 + *(u16 *)(self + 0x22);
    if (lbl_80367196 > lbl_80367194) {
        lbl_803671A8 = 8;
        return;
    }

    for (i = 0;; i += 4) {
        p = *(u8 **)(self + 0x28) + i;
        if (*(u32 *)p == 0) {
            break;
        }
#if !TARGET_PC  /* little-endian file data: the console swaps it, the host keeps it */
        pa = p[2];
        pb = p[1];
        pc = p[0];
        pd = p[3];
        p[0] = pd;
        p[1] = pa;
        p[2] = pb;
        p[3] = pc;

#endif
        *(u32 *)(*(u8 **)(self + 0x28) + i) += (u32)self;
        entry = *(u8 **)(*(u8 **)(self + 0x28) + i);

#if !TARGET_PC
        a = entry[2];
        b = entry[1];
        c = entry[0];
        d = entry[3];
        entry[0] = d;
        entry[1] = a;
        entry[2] = b;
        entry[3] = c;

        pa = entry[6];
        pb = entry[5];
        pc = entry[4];
        pd = entry[7];
        entry[4] = pd;
        entry[5] = pa;
        entry[6] = pb;
        entry[7] = pc;

        pa = entry[0x12];
        pd = entry[0x13];
        entry[0x12] = pd;
        entry[0x13] = pa;

        a = entry[0x10];
        d = entry[0x11];
        entry[0x10] = d;
        entry[0x11] = a;

        if ((s8)entry[0xC] != 0) {
            walk = entry;
            for (j = 0; j < (s8)entry[0xE];) {
                a = walk[0x14];
                j += 1;
                d = walk[0x15];
                walk[0x14] = d;
                walk[0x15] = a;
                walk += 2;
            }
        }

#endif
        *(void **)(entry + 8) = self;
        if (*(u32 *)entry != 0) {
            *(u32 *)entry = *(u32 *)entry + (u32)self;
            fn_8000D3EC(*(void **)entry, entry);
        }
        if (*(u32 *)(entry + 4) != 0) {
            *(u32 *)(entry + 4) = *(u32 *)(entry + 4) + (u32)self;
        }
    }
}

void fn_800142B0(s32 arg0) {
    extern s32 lbl_803671A8;
    lbl_803671A8 = arg0;
}

s32 fn_800142B8(void) {
    extern s32 lbl_803671A8;
    return lbl_803671A8;
}

void fn_800142C0(s32 *arg0, s16 *arg1) {
    extern s16 lbl_8036719E;
    extern s32 lbl_803671A0;
    *arg0 = lbl_803671A0;
    *arg1 = lbl_8036719E;
}

s32 fn_800142D4(s32 arg0) {
    extern s32 lbl_803671A4;

    s32 oldValue;

    oldValue = lbl_803671A4;
    lbl_803671A4 = arg0;

    return oldValue;
}

void fn_800142E4(void) {
    void fn_8000A440(s32, void *);
    extern u8 lbl_80284098[];

    fn_8000A440(1, lbl_80284098);
}

s32 fn_80014310(void *arg0) {
    void *fn_80059208(void *, void *);
    void *temp;
    void *val;

    temp = *(void **)((u8 *)arg0 + 4);
    val = *(void **)((u8 *)temp + 4);
    *(void **)((u8 *)arg0 + 4) = (void *) ((u8 *)temp + 8);
    fn_80059208(val, arg0);
    return 1;
}

s32 fn_8001434C(void *arg0) {
    u8 fn_8005BB2C();
    if (fn_8005BB2C() == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) + 4);
    return 1;
}

#if TARGET_PC
/* MWCC called it implicitly declared; the C++ host TU needs a prototype (as the other
   functions of this unit declare it) */
u32 fn_8000D354(s32);
void fn_800C08AC(s32, void *);
void fn_8008A290(s32, s32);
#endif
s32 fn_80014398(void *arg0) {
    s32 temp_r31;
    void *temp_r3;

    temp_r3 = *(void **)((u8 *)arg0 + 4);
    temp_r31 = *(s32 *)((u8 *)temp_r3 + 4);
    *(void **)((u8 *)arg0 + 4) = (void *) ((u8 *)temp_r3 + 8);
    if (fn_8000D354(temp_r31) == 0U) {
        return 1;
    }
    fn_800C08AC(temp_r31, arg0);
    return 0;
}

s32 fn_80014400(void *arg0) {
    u32 fn_8000D354(s32);
    void fn_8000C070(void *, s32);
    void *ptr;
    s16 hi;
    s32 word1;

    ptr = *(void **)((u8 *)arg0 + 4);
    hi = (s16)(*(u32 *)ptr >> 16);
    word1 = *(s32 *)((u8 *)ptr + 4);
    *(void **)((u8 *)arg0 + 4) = (u8 *)ptr + 8;
    if (fn_8000D354(word1) == 0U) {
        fn_8000C070(arg0, hi & 0xFF);
    }
    return 1;
}

s32 fn_80014468(void *arg0) {
    u32 fn_8000D354(s32);
    void fn_8000C070(void *, s32);
    void *ptr;
    s16 hi;
    s32 word1;

    ptr = *(void **)((u8 *)arg0 + 4);
    hi = (s16)(*(u32 *)ptr >> 16);
    word1 = *(s32 *)((u8 *)ptr + 4);
    *(void **)((u8 *)arg0 + 4) = (u8 *)ptr + 8;
    if (fn_8000D354(word1) != 0U) {
        fn_8000C070(arg0, hi & 0xFF);
    }
    return 1;
}

s32 fn_800144D0(void *arg0) {
    u8 fn_80089640();
    if (fn_80089640() != 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) + 4);
    return 1;
}

s32 fn_8001451C(void *arg0) {
    M2C_UNK fn_800C4B8C();
    fn_800C4B8C();
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) + 4);
    return 1;
}

s32 fn_80014558(void *arg0) {
    s32 fn_800C50FC(void *, void *);
    void *temp;
    void *a;
    void *b;

    temp = *(void **)((u8 *)arg0 + 4);
    b = *(void **)((u8 *)temp + 8);
    a = *(void **)((u8 *)temp + 4);
    *(void **)((u8 *)arg0 + 4) = (void *) ((u8 *)temp + 0xC);
    fn_800C50FC(a, b);
    return 1;
}

s32 fn_80014594(void *arg0) {
    u8 fn_8008A59C();
    if (fn_8008A59C() != 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) + 4);
    return 1;
}

s32 fn_800145E0(void *arg0) {
    fn_8008A290((u8)(*(u32 *)*(void **)((u8 *)arg0 + 4) >> 16),
                 *(s32 *)((u8 *)*(void **)((u8 *)arg0 + 4) + 4));
    *(void **)((u8 *)arg0 + 4) = (void *)((u8 *)*(void **)((u8 *)arg0 + 4) + 8);
    return 1;
}

s32 fn_8001462C(void *arg0) {
    void fn_8008A290(s32, s32);
    void *ptr;
    s32 index;

    ptr = *(void **)((u8 *)arg0 + 4);
    index = (u8)(*(u32 *)ptr >> 16);
    fn_8008A290(index, *(s32 *)((u8 *)ptr + 4));
    *(void **)((u8 *)arg0 + 4) = (void *)((u8 *)*(void **)((u8 *)arg0 + 4) + 8);
    return index != 7;
}

s32 fn_80014690(void *arg0)
{
    void ConsolePrintf(char *, ...);
    extern char lbl_80267FE8[];

    ConsolePrintf(
        lbl_80267FE8,
        arg0,
        *(u32 *)((u8 *)arg0 + 0x14),
        ((s32 **)arg0)[1][1]
    );
    ((s32 **)arg0)[1] = ((s32 **)arg0)[1] + 2;
    return 1;
}

extern s32 fn_8006785C(s16, s32, void *);
s32 fn_800146E8(void *arg0)
{
    s32 *temp_r3 = (s32 *)arg0;
    s32 *temp_r3_2 = (s32 *)temp_r3[1];
    s16 temp_r4 = (s16)((u32)temp_r3_2[0] >> 16);
    fn_8006785C(temp_r4, temp_r3_2[1], arg0);
    temp_r3[1] = (s32)((s32 *)temp_r3[1] + 2);
    return 1;
}

s32 fn_8001473C(void *arg0)
{
    s32 *temp_r3 = (s32 *)arg0;
    s32 *temp_r3_2 = (s32 *)temp_r3[1];
    s16 temp_r4 = (s16)((u32)temp_r3_2[0] >> 16);
    fn_8006785C(temp_r4, temp_r3_2[1], (void *)temp_r3_2[2]);
    temp_r3[1] = (s32)((s32 *)temp_r3[1] + 3);
    return 1;
}

void fn_80014790(void);
#pragma global_optimizer off
void main(void);

u8 fn_80014E70(void);


void fn_80014E78(void);


extern u8 lbl_803671B8;
extern s32 lbl_803671B4;
void fn_80014EA8(void);
#pragma optimization_level 3
s32 fn_80014EDC(u32 arg0);
#pragma optimization_level reset
void fn_80014F30(void *arg0, s32 arg1);


void fn_80014F94(void *arg0, s32 arg1);


void *fn_80014FF8(void *ctrl);


/* True if this unit-list command can run: phase 0, and the allegiance list is large enough. */
s32 fn_8001512C(u8 *cmd);


void fn_8001520C(void *arg0, u8 arg1);


/* Walk a unit list and grant support points to same-faction partners under the rank cap. */
void fn_80015234(void **listHead);


void fn_800152F8(s8 arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4, s8 arg5, s8 arg6, s8 arg7, void *arg_sp8);
#pragma global_optimizer off
/* Clear an 8-byte allegiance mask, then set bits by mode vs the current phase allegiance (0=self, 1=hostile/rel==1, 2=non-hostile, 3=0-3, 4=0+5, 5=all). */
void fn_80015320(u8 mode, u8 *mask);


char *fn_80015574(s32 arg0);
#pragma global_optimizer reset
s32 fn_80015610(void *arg0, void *arg1);


s32 fn_80015648(u8 arg0, u8 arg1);


s32 fn_80015680(void **arg0);


void fn_800156A0(void *arg0, void *arg1);


void fn_80015718(void *arg0, void *arg1);
#pragma optimization_level 3
void fn_800157DC(void *arg0, void *arg1);
#pragma optimization_level reset
void fn_800158A0(void *arg0);


void fn_8001594C(void *arg0, s8 arg1);


void fn_80015960(s32 arg0);


void fn_8001598C(void);


/* Tick E_DispLoadWhole: clear when all units' display resources are ready, or after timeout. */
void fn_80015A2C(void *proc);


void fn_80015B00(void *arg0);


void fn_80015C18(void);


void fn_80015CBC(void);


void fn_80015D54(void);


void fn_80015DEC(void);


/* Draw map units (shadows/models/icons) for allegiances 0-3 unless suppressed by game flags. */
void fn_80015ED4(void);


void fn_80015FA4(void);


void fn_800160D4(void);


void fn_80016180(void);


void fn_8001621C(void);


void fn_800162B8(void);


void fn_80016358(void);


void fn_800163F8(void);


void fn_80016498(void);
#pragma global_optimizer off
#pragma use_lmw_stmw on
void fn_80016538(void);
#pragma global_optimizer on
#pragma use_lmw_stmw off
void fn_80016628(s32 arg0);
#pragma use_lmw_stmw reset
void fn_800167E4(void *arg0);


void *fn_800169A8(void *arg0, s16 arg1);
#pragma opt_lifetimes off
void fn_80016A3C(s32 arg0);
#pragma opt_lifetimes on
s32 fn_80016A9C(s32 arg0);


void fn_80016ADC(void);


void *fn_80016B7C(u32 arg0);


void *fn_80016BDC(const char *name);
#pragma optimization_level 3
void fn_80016C58(void);
#pragma optimization_level reset
void fn_80016DE0(void);
#pragma dont_inline on
#pragma global_optimizer off
#include "common.h"
#include "common.h"

extern void* lbl_80367190;
extern u16 lbl_80367196;
extern s32 lbl_803671A8;
#include "common.h"
extern u32 lbl_802CA264[];
extern u32 lbl_80330708[];
#include "global.h"
#include "common.h"
extern s32 lbl_80367184;
extern s32 lbl_8036718C;
extern void *lbl_80367180;
extern s32 lbl_803671A4;
extern s32 lbl_80367198;
