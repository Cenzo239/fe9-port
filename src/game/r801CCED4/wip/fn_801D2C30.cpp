#include "m2c_prelude.h"

extern "C" {
u32 fn_80016BDC(s32 id);
s32 fn_80019CC0(char *idName);
char *fn_800506E0(void *arg0, s32 arg1);
void fn_8006140C(s8 *h);
void fn_800616A0(s8 *h);
s8 *fn_80061870(void);
void *fn_800639B4(void *a);
s32 fn_800BE728(s32 i);
u8 fn_800BE800(s32 i);
s32 fn_800BE914(void);
void fn_801C1824(void *out, void *list, void *a, void *b);
}

struct Entry_801D2C30 {
    s32 id;
    s8 *handle;
    u32 data;
};

extern "C" void fn_801D2FE4(void *out, void *list, void *pos, Entry_801D2C30 *e);

struct Obj_801D2C30 {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual s16 v38();
    u8 pad4[0x4A];
    s16 cur;       // 0x4E
    u8 pad50[4];
    s16 scroll;    // 0x54
    u8 pad56[0x16];
    u32 count;     // 0x6C
    u32 listEnd;   // 0x70
    u32 listBegin; // 0x74
    s32 getCur() { return cur; }
};

#pragma use_lmw_stmw on
extern "C" void fn_801D2C30(Obj_801D2C30 *arg0) {
    s16 oldCur = arg0->getCur();
    u32 itEnd = (u32)&arg0->listEnd;
    u32 itBegin = arg0->listBegin;
    u32 out1;
    fn_801C1824(&out1, &arg0->count, &itBegin, &itEnd);
    s32 total = fn_800BE914();
    for (s32 i = 0; i < total; i++) {
        if (fn_800BE800(i) != 0) {
            Entry_801D2C30 e;
            e.id = i;
            e.handle = NULL;
            e.data = 0;
            u32 data;
            s32 name = fn_800BE728(i);
            data = 0;
            switch ((u8)fn_80019CC0((char *)name)) {
            case 5:
                break;
            case 1:
                data = fn_80016BDC(name);
                break;
            }
            if (data != 0) {
                if (e.handle != NULL) {
                    fn_800616A0(e.handle);
                }
                e.handle = fn_80061870();
                *(s32 *)(e.handle + 4) = data + 0x1C;
                *(s32 *)(e.handle + 0) |= 0x50028400;
                *(void **)(e.handle + 0x44) = fn_800639B4(fn_800506E0((void *)data, 0));
                e.data = data;
                *(u32 *)(e.handle + 0x90) = data;
                fn_8006140C(e.handle);
            }
            u32 pos = (u32)&arg0->listEnd;
            u32 out2;
            fn_801D2FE4(&out2, &arg0->count, &pos, &e);
            if (e.handle != NULL) {
                fn_800616A0(e.handle);
            }
        }
    }
    u32 cnt = arg0->count;
    u32 last = cnt - 1;
    if ((u32)oldCur > last) {
        oldCur = last;
    }
    if (oldCur < 0) {
        oldCur = 0;
    }
    s16 vis = arg0->v38();
    if (cnt <= (u32)vis) {
        arg0->cur = oldCur;
        arg0->scroll = 0;
        return;
    }
    s16 scr = arg0->scroll;
    if (cnt - scr < (u32)vis) {
        arg0->cur = oldCur;
        arg0->scroll = cnt - vis;
        return;
    }
    if (scr < oldCur && oldCur - scr < vis - 1) {
        arg0->cur = oldCur;
        return;
    }
    if (oldCur == 0) {
        arg0->scroll = oldCur;
        arg0->cur = oldCur;
        return;
    }
    arg0->cur = oldCur;
    arg0->scroll = oldCur - 1;
}
