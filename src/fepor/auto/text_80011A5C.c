// Segment 0x80011a5c-0x80013864 of fepor unit text_800119C0 (tools/carve.py).
/* Functions from 0x800119C0 to 0x80016EE8, found by decomp-toolkit. */
#include "common.h"

u16 *fn_800119C0(void);


s32 fn_800119D0(void);


s32 fn_800119D8(void);


void *fn_800119E0(void *arg0, s16 arg1);


void fn_80011A5C(void *arg0) {
#if TARGET_PC /* C++: one type for every block-scope declaration (the VM_* macros use it too) */
extern void *lbl_80367180;
#else
extern s32 lbl_80367180;
#endif
u32 result; u32 *stack;
*(u32 **)((u8 *)lbl_80367180+0x18) -= *(s8 *)((u8 *)arg0+0xD);
switch (*(s8 *)((u8 *)arg0+0xD)) {
case 0:

result= ((u32 (*)(void))*(void **)((u8 *)arg0+4))();
stack=(*(u32 **)((u8 *)lbl_80367180+0x18))++;
*stack=result;
break;
case 1:
stack=*(u32 **)((u8 *)lbl_80367180+0x18);
result= ((u32 (*)(u32))*(void **)((u8 *)arg0+4))(stack[0]);
stack=(*(u32 **)((u8 *)lbl_80367180+0x18))++;
*stack=result;
break;
case 2:
stack=*(u32 **)((u8 *)lbl_80367180+0x18);
result= ((u32 (*)(u32,u32))*(void **)((u8 *)arg0+4))(stack[0],stack[1]);
stack=(*(u32 **)((u8 *)lbl_80367180+0x18))++;
*stack=result;
break;
case 3:
stack=*(u32 **)((u8 *)lbl_80367180+0x18);
result= ((u32 (*)(u32,u32,u32))*(void **)((u8 *)arg0+4))(stack[0],stack[1],stack[2]);
stack=(*(u32 **)((u8 *)lbl_80367180+0x18))++;
*stack=result;
break;
case 4:
stack=*(u32 **)((u8 *)lbl_80367180+0x18);
result= ((u32 (*)(u32,u32,u32,u32))*(void **)((u8 *)arg0+4))(stack[0],stack[1],stack[2],stack[3]);
stack=(*(u32 **)((u8 *)lbl_80367180+0x18))++;
*stack=result;
break;
case 5:
stack=*(u32 **)((u8 *)lbl_80367180+0x18);
result= ((u32 (*)(u32,u32,u32,u32,u32))*(void **)((u8 *)arg0+4))(stack[0],stack[1],stack[2],stack[3],stack[4]);
stack=(*(u32 **)((u8 *)lbl_80367180+0x18))++;
*stack=result;
break;
case 6:
stack=*(u32 **)((u8 *)lbl_80367180+0x18);
result= ((u32 (*)(u32,u32,u32,u32,u32,u32))*(void **)((u8 *)arg0+4))(stack[0],stack[1],stack[2],stack[3],stack[4],stack[5]);
stack=(*(u32 **)((u8 *)lbl_80367180+0x18))++;
*stack=result;
break;
case 7:
stack=*(u32 **)((u8 *)lbl_80367180+0x18);
result= ((u32 (*)(u32,u32,u32,u32,u32,u32,u32))*(void **)((u8 *)arg0+4))(stack[0],stack[1],stack[2],stack[3],stack[4],stack[5],stack[6]);
stack=(*(u32 **)((u8 *)lbl_80367180+0x18))++;
*stack=result;
break;
case 8:
stack=*(u32 **)((u8 *)lbl_80367180+0x18);
result= ((u32 (*)(u32,u32,u32,u32,u32,u32,u32,u32))*(void **)((u8 *)arg0+4))(stack[0],stack[1],stack[2],stack[3],stack[4],stack[5],stack[6],stack[7]);
stack=(*(u32 **)((u8 *)lbl_80367180+0x18))++;
*stack=result;
break;
case 9:
stack=*(u32 **)((u8 *)lbl_80367180+0x18);
result= ((u32 (*)(u32,u32,u32,u32,u32,u32,u32,u32,u32))*(void **)((u8 *)arg0+4))(stack[0],stack[1],stack[2],stack[3],stack[4],stack[5],stack[6],stack[7],stack[8]);
stack=(*(u32 **)((u8 *)lbl_80367180+0x18))++;
*stack=result;
break;
}
}

#if TARGET_PC /* the script cursor (+0xC) and stack pointer (+0x18) are 32-bit slots (host_tu does not
   rewrite macro bodies) */
#define VM_FETCH() (*(*(ptr32<u8> *)((u8 *)lbl_80367180 + 0xC))++)
#define VM_PUSH(v) (*(*(ptr32<u32> *)((u8 *)lbl_80367180 + 0x18))++ = (v))
#define VM_POP() (*(u32 *)--(*(ptr32<u32> *)((u8 *)lbl_80367180 + 0x18)))
#else
#define VM_FETCH() (*(*(u8 **)((u8 *)lbl_80367180 + 0xC))++)
#define VM_PUSH(v) (*(*(u32 **)((u8 *)lbl_80367180 + 0x18))++ = (v))
#define VM_POP() (*--(*(u32 **)((u8 *)lbl_80367180 + 0x18)))
#endif
/* signed 16-bit big-endian operand */
static inline s32 vm_fetch16(void) {
    extern void *lbl_80367180;
    s32 v = (s8)VM_FETCH();
    v <<= 8;
    v += VM_FETCH();
    return v;
}

static inline u32 vm_pop(void) {
    extern void *lbl_80367180;
    return *--(*(u32 **)((u8 *)lbl_80367180 + 0x18));
}

void fn_80011D20(void) {
    extern void *lbl_80367180;
    extern void *lbl_803671A4;
    extern void *lbl_80367198;
    void *fn_8000D354(void *);
    void fn_80011A5C(void *);
    void fn_800142B0(s32);
    s32 index;
    u8 *script;
    s32 count;
    u8 *inner;
    u8 *ctx;
    s32 i;
    s32 zero;
    s16 size;
    u32 *sp;
    s32 tidx;
    u32 *table;
    u32 *p;
    u32 *base;

    index = vm_fetch16();
    script = fn_8000D354(*(u8 **)(*(u8 **)(*(u8 **)((u8 *)lbl_80367180 + 8) + 8) + 0x24) + index);
    count = (s8)VM_FETCH();
    if (script == NULL) {
        *(u32 **)((u8 *)lbl_80367180 + 0x18) -= count;
        VM_PUSH(0);
        fn_800142B0(0);
        return;
    }
    inner = *(u8 **)(script + 8);
    if (inner == NULL) {
        fn_80011A5C(script);
        return;
    }
    ctx = (u8 *)lbl_80367180;
    if (ctx == NULL) {
        ctx = (u8 *)lbl_803671A4;
    }
    i = (s8)script[0xD];
    zero = 0;
    size = *(s16 *)(script + 0x12);
    i = i << 2;
    sp = *(u32 **)(ctx + 0x18);
    table = (u32 *)lbl_80367198;
    tidx = *(u16 *)(inner + 0x20);
    table = (u32 *)((u8 *)table + (tidx << 2));
    base = (u32 *)((u8 *)sp - i);
    *(u32 **)(ctx + 0x18) = base + size;
    i = *(s8 *)(script + 0xD);
    p = base + i;
    while (i < *(s16 *)(script + 0x12)) {
        *p = zero;
        p++;
        i++;
    }
    lbl_80367180 = ctx;
    VM_PUSH(*(u32 *)(ctx + 0xC));
    VM_PUSH(*(u32 *)(ctx + 8));
    VM_PUSH(*(u32 *)(ctx + 0x10));
    VM_PUSH(*(u32 *)(ctx + 0x14));
    *(u32 *)(ctx + 0xC) = *(u32 *)(script + 4);
    *(u8 **)(ctx + 8) = script;
    *(u32 **)(ctx + 0x10) = table;
    *(u32 **)(ctx + 0x14) = base;
}


/* 1 if the strings are equal */
static inline s32 vm_streq(s8 *a, s8 *b) {
    while (*a || *b) {
        if (*a++ != *b++) {
            return 0;
        }
    }
    return *a == *b;
}
void fn_80011EDC(void *arg0)
{
    void fn_800142B0(s32);
    void fn_80011D20(void);
    void ConsolePrintf(char *, ...);
    extern void *lbl_80367180;
    extern void *lbl_80367198;
    extern void *lbl_803671A4;
    extern char lbl_80267E20[];
    u8 *ctx;
    u8 *pc;
    u8 *scene;
    u32 *sp;
    u32 *base;
    u32 *array;
    u32 value;
    u32 left;
    u32 right;
    u32 result;
    u32 op;
    s32 index;
    s32 n;
    s32 i;

    lbl_80367180 = arg0;
    *((u8 *)arg0 + 0x1C) = 0;
    fn_800142B0(0);

    while ((s8)((u8 *)lbl_80367180)[0x1C] == 0) {
        ctx = (u8 *)lbl_80367180;
        pc = *(u8 **)(ctx + 0xC);
        *(u8 **)(ctx + 0xC) = pc + 1;
        op = *pc;
        switch (op) {
        case 0x00: /* nop */
            break;
        case 0x01: { /* val.8 */
            index = (s8)VM_FETCH();
            ctx = (u8 *)lbl_80367180;
            base = *(u32 **)(ctx + 0x14);
            result = base[index];
            VM_PUSH((u32)(result));
            break;
        }
        case 0x02: { /* val.16 */
            index = vm_fetch16();
            ctx = (u8 *)lbl_80367180;
            base = *(u32 **)(ctx + 0x14);
            result = base[index];
            VM_PUSH((u32)(result));
            break;
        }
        case 0x03: { /* valx.8 */
            value = vm_pop();
            index = (s8)VM_FETCH();
            ctx = (u8 *)lbl_80367180;
            base = *(u32 **)(ctx + 0x14);
            index += (s32)value;
            result = base[index];
            VM_PUSH((u32)(result));
            break;
        }
        case 0x04: { /* valx.16 */
            index = vm_fetch16();
            value = vm_pop();
            ctx = (u8 *)lbl_80367180;
            base = *(u32 **)(ctx + 0x14);
            result = base[index + (s32)value];
            VM_PUSH((u32)(result));
            break;
        }
        case 0x05: { /* valy.8 */
            value = VM_POP();
            index = (s8)VM_FETCH();
            ctx = (u8 *)lbl_80367180;
            base = *(u32 **)(ctx + 0x14);
            array = (u32 *)base[index];
            result = array[(s32)value];
            VM_PUSH((u32)(result));
            break;
        }
        case 0x06: { /* valy.16 */
            value = VM_POP();
            index = vm_fetch16();
            ctx = (u8 *)lbl_80367180;
            base = *(u32 **)(ctx + 0x14);
            array = (u32 *)base[index];
            result = array[(s32)value];
            VM_PUSH((u32)(result));
            break;
        }
        case 0x07: { /* ref.8 */
            index = (s8)VM_FETCH();
            ctx = (u8 *)lbl_80367180;
            base = *(u32 **)(ctx + 0x14);
            result = (u32)(base + index);
            VM_PUSH((u32)(result));
            break;
        }
        case 0x08: { /* ref.16 */
            index = vm_fetch16();
            ctx = (u8 *)lbl_80367180;
            base = *(u32 **)(ctx + 0x14);
            result = (u32)(base + index);
            VM_PUSH((u32)(result));
            break;
        }
        case 0x09: { /* refx.8 */
            value = VM_POP();
            index = (s8)VM_FETCH();
            ctx = (u8 *)lbl_80367180;
            base = *(u32 **)(ctx + 0x14);
            value = (u32)(base + index + (s32)value);
            VM_PUSH(value);
            break;
        }
        case 0x0A: { /* refx.16 */
            value = VM_POP();
            index = vm_fetch16();
            ctx = (u8 *)lbl_80367180;
            base = *(u32 **)(ctx + 0x14);
            value = (u32)(base + index + (s32)value);
            VM_PUSH(value);
            break;
        }
        case 0x0B: { /* refy.8 */
            value = VM_POP();
            index = (s8)VM_FETCH();
            ctx = (u8 *)lbl_80367180;
            base = *(u32 **)(ctx + 0x14);
            array = (u32 *)base[index];
            result = (u32)(array + (s32)value);
            VM_PUSH((u32)(result));
            break;
        }
        case 0x0C: { /* refy.16 */
            value = VM_POP();
            index = vm_fetch16();
            ctx = (u8 *)lbl_80367180;
            base = *(u32 **)(ctx + 0x14);
            array = (u32 *)base[index];
            result = (u32)(array + (s32)value);
            VM_PUSH((u32)(result));
            break;
        }
        case 0x0D: { /* gval.8 */
            index = (s8)VM_FETCH();
            ctx = (u8 *)lbl_80367180;
            base = (u32 *)lbl_80367198;
            result = base[index];
            VM_PUSH((u32)(result));
            break;
        }
        case 0x0E: { /* gval.16 */
            index = vm_fetch16();
            ctx = (u8 *)lbl_80367180;
            base = (u32 *)lbl_80367198;
            result = base[index];
            VM_PUSH((u32)(result));
            break;
        }
        case 0x0F: { /* gvalx.8 */
            value = VM_POP();
            index = (s8)VM_FETCH();
            ctx = (u8 *)lbl_80367180;
            base = (u32 *)lbl_80367198;
            index += (s32)value;
            result = base[index];
            VM_PUSH((u32)(result));
            break;
        }
        case 0x10: { /* gvalx.16 */
            index = vm_fetch16();
            value = VM_POP();
            ctx = (u8 *)lbl_80367180;
            base = (u32 *)lbl_80367198;
            index += (s32)value;
            result = base[index];
            VM_PUSH((u32)(result));
            break;
        }
        case 0x11: { /* gvaly.8 */
            value = VM_POP();
            index = (s8)VM_FETCH();
            ctx = (u8 *)lbl_80367180;
            base = (u32 *)lbl_80367198;
            array = (u32 *)base[index];
            result = array[(s32)value];
            VM_PUSH((u32)(result));
            break;
        }
        case 0x12: { /* gvaly.16 */
            value = VM_POP();
            index = vm_fetch16();
            ctx = (u8 *)lbl_80367180;
            base = (u32 *)lbl_80367198;
            array = (u32 *)base[index];
            result = array[(s32)value];
            VM_PUSH((u32)(result));
            break;
        }
        case 0x13: { /* gref.8 */
            index = (s8)VM_FETCH();
            ctx = (u8 *)lbl_80367180;
            base = (u32 *)lbl_80367198;
            result = (u32)(base + index);
            VM_PUSH((u32)(result));
            break;
        }
        case 0x14: { /* gref.16 */
            index = vm_fetch16();
            ctx = (u8 *)lbl_80367180;
            base = (u32 *)lbl_80367198;
            result = (u32)(base + index);
            VM_PUSH((u32)(result));
            break;
        }
        case 0x15: { /* grefx.8 */
            value = VM_POP();
            index = (s8)VM_FETCH();
            ctx = (u8 *)lbl_80367180;
            base = (u32 *)lbl_80367198;
            result = (u32)(base + index + (s32)value);
            VM_PUSH((u32)(result));
            break;
        }
        case 0x16: { /* grefx.16 */
            value = VM_POP();
            index = vm_fetch16();
            ctx = (u8 *)lbl_80367180;
            base = (u32 *)lbl_80367198;
            result = (u32)(base + index + (s32)value);
            VM_PUSH((u32)(result));
            break;
        }
        case 0x17: { /* grefy.8 */
            value = VM_POP();
            index = (s8)VM_FETCH();
            ctx = (u8 *)lbl_80367180;
            base = (u32 *)lbl_80367198;
            array = (u32 *)base[index];
            result = (u32)(array + (s32)value);
            VM_PUSH((u32)(result));
            break;
        }
        case 0x18: { /* grefy.16 */
            value = VM_POP();
            index = vm_fetch16();
            ctx = (u8 *)lbl_80367180;
            base = (u32 *)lbl_80367198;
            array = (u32 *)base[index];
            result = (u32)(array + (s32)value);
            VM_PUSH((u32)(result));
            break;
        }
        case 0x19: { /* number.8 */
            index = (s8)VM_FETCH();
            VM_PUSH((u32)(index));
            break;
        }
        case 0x1A: { /* number.16 */
            index = vm_fetch16();
            VM_PUSH((u32)(index));
            break;
        }
        case 0x1B: { /* number.32 */
            s32 i = (s8)VM_FETCH() << 24;
            i += VM_FETCH() << 16;
            i += VM_FETCH() << 8;
            i += VM_FETCH();
            VM_PUSH(i);
            break;
        }
        case 0x1C: { /* string.8 */
            s32 i = (s8)VM_FETCH();
            VM_PUSH((u32)((*(u8 **)(*(u8 **)(*(u8 **)((u8 *)lbl_80367180 + 8) + 8) + 0x24)) + i));
            break;
        }
        case 0x1D: { /* string.16 */
            s32 i = (s8)VM_FETCH();
            i = (i << 8) + VM_FETCH();
            VM_PUSH((u32)((*(u8 **)(*(u8 **)(*(u8 **)((u8 *)lbl_80367180 + 8) + 8) + 0x24)) + i));
            break;
        }
        case 0x1E: { /* string.32 */
            s32 i = (s8)VM_FETCH() << 24;
            i += VM_FETCH() << 16;
            i += VM_FETCH() << 8;
            i += VM_FETCH();
            VM_PUSH((u32)((*(u8 **)(*(u8 **)(*(u8 **)((u8 *)lbl_80367180 + 8) + 8) + 0x24)) + i));
            break;
        }
        case 0x1F: { /* deref */
            VM_PUSH(*(u32 *)(*(u32 **)((u8 *)lbl_80367180 + 0x18))[-1]);
            break;
        }
        case 0x20: { /* disc */
            ctx = (u8 *)lbl_80367180;
            *(u32 **)(ctx + 0x18) -= 1;
            break;
        }
        case 0x21: { /* store */
            value = VM_POP();
            left = VM_POP();
            *(u32 *)left = value;
            VM_PUSH((u32)(value));
            break;
        }
        case 0x22: { /* add */
            u32 r = VM_POP();
            u32 l = VM_POP();
            VM_PUSH(l + r);
            break;
        }
        case 0x23: { /* sub */
            u32 r = VM_POP();
            u32 l = VM_POP();
            VM_PUSH((s32)l - (s32)r);
            break;
        }
        case 0x24: { /* mul */
            u32 r = VM_POP();
            u32 l = VM_POP();
            VM_PUSH(l * r);
            break;
        }
        case 0x25: { /* div */
            u32 r = VM_POP();
            u32 l = VM_POP();
            VM_PUSH((s32)l / (s32)r);
            break;
        }
        case 0x26: { /* mod */
            u32 r = VM_POP();
            u32 l = VM_POP();
            VM_PUSH((s32)l % (s32)r);
            break;
        }
        case 0x27: { /* neg */
            right = VM_POP();
            result = (u32)-(s32)right;
            VM_PUSH((u32)(result));
            break;
        }
        case 0x28: { /* mvn */
            right = VM_POP();
            result = ~right;
            VM_PUSH((u32)(result));
            break;
        }
        case 0x29: { /* not */
            right = VM_POP();
            result = (u8)(right == 0);
            VM_PUSH((u32)(result));
            break;
        }
        case 0x2A: { /* orr */
            u32 r = VM_POP();
            u32 l = VM_POP();
            VM_PUSH(l | r);
            break;
        }
        case 0x2B: { /* and */
            u32 r = VM_POP();
            u32 l = VM_POP();
            VM_PUSH(r & l);
            break;
        }
        case 0x2C: { /* xor */
            u32 r = VM_POP();
            u32 l = VM_POP();
            VM_PUSH(r ^ l);
            break;
        }
        case 0x2D: { /* lsl */
            u32 r = VM_POP();
            u32 l = VM_POP();
            VM_PUSH(l << r);
            break;
        }
        case 0x2E: { /* lsr */
            u32 r = VM_POP();
            u32 l = VM_POP();
            VM_PUSH((s32)l >> r);
            break;
        }
        case 0x2F: { /* eq */
            u32 r = VM_POP();
            u32 l = VM_POP();
            VM_PUSH((u8)(l == r));
            break;
        }
        case 0x30: { /* ne */
            u32 r = VM_POP();
            u32 l = VM_POP();
            VM_PUSH((u8)(l != r));
            break;
        }
        case 0x31: { /* lt */
            u32 r = VM_POP();
            u32 l = VM_POP();
            VM_PUSH((u8)((s32)l < (s32)r));
            break;
        }
        case 0x32: { /* le */
            u32 r = VM_POP();
            u32 l = VM_POP();
            VM_PUSH((u8)((s32)l <= (s32)r));
            break;
        }
        case 0x33: { /* gt */
            u32 r = VM_POP();
            u32 l = VM_POP();
            VM_PUSH((u8)((s32)l > (s32)r));
            break;
        }
        case 0x34: { /* ge */
            u32 r = VM_POP();
            u32 l = VM_POP();
            VM_PUSH((u8)((s32)l >= (s32)r));
            break;
        }
        case 0x35: { /* eqstr */
            u32 r = VM_POP();
            u32 l = VM_POP();
            VM_PUSH((u8)vm_streq((void *)r, (void *)l));
            break;
        }
        case 0x36: { /* nestr */
            u32 r = VM_POP();
            u32 l = VM_POP();
            VM_PUSH((u8)!(u8)vm_streq((void *)r, (void *)l));
            break;
        }
        case 0x37: { /* call.loc */
            u32 *sp2;
            u8 bb;
            s32 i;
            u8 *c;
            s32 zero;
            u8 *script;
            s8 d;
            u32 *table;
            u32 *b;
            u32 *p;
            s32 idx;
            u8 *inner;
            s16 size;
            idx = (s8)VM_FETCH();
            script = ((u8 **)*(u8 **)(*(u8 **)(*(u8 **)((u8 *)arg0 + 8) + 8) + 0x28))[idx];
            c = (u8 *)arg0;
            if (c == 0) {
                c = (u8 *)lbl_803671A4;
            }
            bb = script[0xD];
            zero = 0;
            inner = *(u8 **)(script + 8);
            d = bb;
            sp2 = *(u32 **)(c + 0x18);
            size = *(s16 *)(script + 0x12);
            table = (u32 *)((u8 *)lbl_80367198 + (*(u16 *)(inner + 0x20) << 2));
            b = (u32 *)((u8 *)sp2 - (d << 2));
            *(u32 **)(c + 0x18) = b + size;
            i = *(s8 *)(script + 0xD);
            p = b + i;
            while (i < *(s16 *)(script + 0x12)) {
                *p = zero;
                p++;
                i++;
            }
            lbl_80367180 = c;
            VM_PUSH(*(u32 *)(c + 0xC));
            VM_PUSH(*(u32 *)(c + 8));
            VM_PUSH(*(u32 *)(c + 0x10));
            VM_PUSH(*(u32 *)(c + 0x14));
            *(u32 *)(c + 0xC) = *(u32 *)(script + 4);
            *(u8 **)(c + 8) = script;
            *(u32 **)(c + 0x10) = table;
            *(u32 **)(c + 0x14) = b;
            break;
        }
        case 0x38: { /* call.ext */
            fn_80011D20();
            break;
        }
        case 0x39: { /* ret */
            value = VM_POP();
            ctx = (u8 *)lbl_80367180;
            scene = *(u8 **)(ctx + 8);
            n = *(s16 *)(scene + 0x12);
            sp = *(u32 **)(ctx + 0x14) + n + 4;
            *(u32 **)(ctx + 0x18) = sp;
            ctx = (u8 *)lbl_80367180;
            sp = *(u32 **)(ctx + 0x18) - 1;
            *(u32 **)(ctx + 0x18) = sp;
            *(u32 *)((u8 *)lbl_80367180 + 0x14) = *sp;
            ctx = (u8 *)lbl_80367180;
            sp = *(u32 **)(ctx + 0x18) - 1;
            *(u32 **)(ctx + 0x18) = sp;
            *(u32 *)((u8 *)lbl_80367180 + 0x10) = *sp;
            ctx = (u8 *)lbl_80367180;
            sp = *(u32 **)(ctx + 0x18) - 1;
            *(u32 **)(ctx + 0x18) = sp;
            *(u32 *)((u8 *)lbl_80367180 + 0x8) = *sp;
            ctx = (u8 *)lbl_80367180;
            sp = *(u32 **)(ctx + 0x18) - 1;
            *(u32 **)(ctx + 0x18) = sp;
            *(u32 *)((u8 *)lbl_80367180 + 0xC) = *sp;
            ctx = (u8 *)lbl_80367180;
            *(u32 **)(ctx + 0x18) -= n;
            VM_PUSH((u32)(value));
            if (*(u8 **)((u8 *)lbl_80367180 + 0xC) == 0) {
                return;
            }
            break;
        }
        case 0x3A: { /* b */
            index = vm_fetch16();
            ctx = (u8 *)lbl_80367180;
            *(u8 **)(ctx + 0xC) += index - 2;
            break;
        }
        case 0x3B: { /* by */
            value = VM_POP();
            if ((s32)value == 0) {
                *(u8 **)((u8 *)lbl_80367180 + 0xC) += 2;
            } else {
                index = vm_fetch16();
                *(u8 **)((u8 *)lbl_80367180 + 0xC) += index - 2;
            }
            break;
        }
        case 0x3C: { /* bky */
            value = VM_POP();
            if ((s32)value == 0) {
                *(u8 **)((u8 *)lbl_80367180 + 0xC) += 2;
            } else {
                VM_PUSH((u32)(1));
                index = vm_fetch16();
                *(u8 **)((u8 *)lbl_80367180 + 0xC) += index - 2;
            }
            break;
        }
        case 0x3D: { /* bn */
            value = VM_POP();
            if ((s32)value != 0) {
                *(u8 **)((u8 *)lbl_80367180 + 0xC) += 2;
            } else {
                index = vm_fetch16();
                *(u8 **)((u8 *)lbl_80367180 + 0xC) += index - 2;
            }
            break;
        }
        case 0x3E: { /* bkn */
            value = VM_POP();
            if ((s32)value != 0) {
                *(u8 **)((u8 *)lbl_80367180 + 0xC) += 2;
            } else {
                VM_PUSH((u32)(0));
                index = vm_fetch16();
                *(u8 **)((u8 *)lbl_80367180 + 0xC) += index - 2;
            }
            break;
        }
        case 0x3F: { /* yield */
            ctx = (u8 *)lbl_80367180;
            ctx[0x1C] = 1;
            break;
        }
        case 0x40: { /* dummy */
            VM_FETCH();
            VM_FETCH();
            VM_FETCH();
            VM_FETCH();
            break;
        }
        case 0x41: { /* printf */
            index = (s8)VM_FETCH();
            ctx = (u8 *)lbl_80367180;
            *(u32 **)(ctx + 0x18) -= index;
            sp = *(u32 **)((u8 *)lbl_80367180 + 0x18);
            {
                switch (index) {
                case 0:
                    break;
                case 1:
                    ConsolePrintf((char *)sp[0]);
                    break;
                case 2:
                    ConsolePrintf((char *)sp[0], sp[1]);
                    break;
                case 3:
                    ConsolePrintf((char *)sp[0], sp[1], sp[2]);
                    break;
                case 4:
                    ConsolePrintf((char *)sp[0], sp[1], sp[2], sp[3]);
                    break;
                case 5:
                    ConsolePrintf((char *)sp[0], sp[1], sp[2], sp[3], sp[4]);
                    break;
                case 6:
                    ConsolePrintf((char *)sp[0], sp[1], sp[2], sp[3], sp[4], sp[5]);
                    break;
                case 7:
                    ConsolePrintf((char *)sp[0], sp[1], sp[2], sp[3], sp[4], sp[5], sp[6]);
                    break;
                case 8:
                    ConsolePrintf((char *)sp[0], sp[1], sp[2], sp[3], sp[4], sp[5], sp[6], sp[7]);
                    break;
                case 9:
                    ConsolePrintf((char *)sp[0], sp[1], sp[2], sp[3], sp[4], sp[5], sp[6], sp[7], sp[8]);
                    break;
                }
            }
            ConsolePrintf(lbl_80267E20);
            break;
        }
        default:
            break;
        }
    }

    if (*(s8 *)((u8 *)lbl_80367180 + 0x1C) != 0) {
        VM_PUSH(0);
        fn_800142B0(6);
    }
}
void fn_80013778(void *arg0, u8 *arg1) {
    extern void *lbl_803671A4;
    extern void *lbl_80367198;
    extern void *lbl_80367180;
    u32 *sp;
    u32 *p;
    s32 zero;
    u32 *table;
    s32 i;
    u8 b;
    s16 size;
    u32 *base;
    u8 *ctx;
    u8 *inner;
    s8 d;

    ctx = (u8 *)arg0;
    if (ctx == NULL) {
        ctx = (u8 *)lbl_803671A4;
    }
    b = arg1[0xD];
    zero = 0;
    inner = *(u8 **)(arg1 + 8);
    d = b;
    sp = *(u32 **)(ctx + 0x18);
    size = *(s16 *)(arg1 + 0x12);
    table = (u32 *)((u8 *)lbl_80367198 + (*(u16 *)(inner + 0x20) << 2));
    base = (u32 *)((u8 *)sp - (d << 2));
    *(u32 **)(ctx + 0x18) = base + size;
    i = *(s8 *)(arg1 + 0xD);
    p = base + i;
    while (i < *(s16 *)(arg1 + 0x12)) {
        *p = zero;
        p++;
        i++;
    }
    lbl_80367180 = ctx;
    VM_PUSH(*(u32 *)(ctx + 0xC));
    VM_PUSH(*(u32 *)(ctx + 8));
    VM_PUSH(*(u32 *)(ctx + 0x10));
    VM_PUSH(*(u32 *)(ctx + 0x14));
    *(u32 *)(ctx + 0xC) = *(u32 *)(arg1 + 4);
    *(u8 **)(ctx + 8) = arg1;
    *(u32 **)(ctx + 0x10) = table;
    *(u32 **)(ctx + 0x14) = base;
}
#undef VM_FETCH
#undef VM_PUSH
#undef VM_POP
void fn_80013864(void);


void fn_80013874(void *arg0);


s32 fn_80013880(void);


s32 fn_800138BC(void *arg0);


u32 fn_800138F4(void);
#pragma dont_inline on
#pragma scheduling off
void fn_80013A6C(s32 arg0);
#pragma scheduling reset
s32 fn_80013A90(void *arg0);
#pragma global_optimizer off
s32 fn_80013AE8(void *arg0, void *arg1, u8 arg2);
#pragma global_optimizer on
u32 fn_80013B60(void *arg0);


void fn_80013BD4(void);


s32 fn_80013C78(char *name);


s32 fn_80013D4C(void);


s32 fn_80013E24(s32 arg0);


void fn_80013F48(void *arg0);


s32 fn_80013F6C(void *arg0, s32 arg1);


s32 fn_80014000(s32 arg0, s32 arg1);


void fn_800140B4(void *arg0, u8 arg1);


void fn_800142B0(s32 arg0);


s32 fn_800142B8(void);


void fn_800142C0(s32 *arg0, s16 *arg1);


s32 fn_800142D4(s32 arg0);


void fn_800142E4(void);


s32 fn_80014310(void *arg0);


s32 fn_8001434C(void *arg0);


s32 fn_80014398(void *arg0);


s32 fn_80014400(void *arg0);


s32 fn_80014468(void *arg0);


s32 fn_800144D0(void *arg0);


s32 fn_8001451C(void *arg0);


s32 fn_80014558(void *arg0);


s32 fn_80014594(void *arg0);


s32 fn_800145E0(void *arg0);


s32 fn_8001462C(void *arg0);


s32 fn_80014690(void *arg0);


extern s32 fn_8006785C(s16, s32, void *);
s32 fn_800146E8(void *arg0);


s32 fn_8001473C(void *arg0);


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
