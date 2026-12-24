#include "m2c_prelude.h"

#pragma cplusplus on
#include "fe_string.h"

struct Base4 {
    s32 x0;
};

struct MsgWin : Base4 {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38();
    virtual void v39(); /* 0xA4 */
};

extern "C" {
const char *fn_8013CD90(MsgWin *);
void fn_8000A258(void);
void fn_80009C0C(f32);
void fn_8000A174(void *, u16);
void fn_8000A248(void);
void fn_80009B80(u8);
void fn_800C9874(String *, u32, s8);
const char *fn_800C93EC(String *);
const char *fn_80104970(const char *);
void fn_8001019C(s32, s32, s32, const char *, ...);
s32 fn_800102BC(s32, f32);
}

/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
#define S_B6 "#E%s"
static void StringPool_802820B8(const char **p) {
    *p = "-\000C\000B\000A\000EuRgb60HzProc\000EuRgb60HzMessageProc\000MESS_EURGB60HZ_60HZ\000MESS_EURGB60HZ_50HZ\000window/eurgb60hz.tpl\000Mess/videomode.m\000LOGO\000MESS_EURGB60HZ_YES\000MESS_EURGB60HZ_NO\000MESS_EURGB60HZ_ASK";
    *p = S_B6;
}

#if TARGET_PC
extern "C" void fn_80201778(MsgWin *self, void *fe9_r4) {
#else
extern "C" void fn_80201778(MsgWin *self) {
#endif
#if TARGET_PC /* r4 (the menu) passes through to this virtual (asm: r4 untouched before the bctrl; the callee reads it), WIN64_ABI.md */
    fe9_vcall<void>((void *)self, 0x4, 0xA4, fe9_r4);
#else
    self->v39();
#endif
    if (fn_8013CD90(self) != NULL) {
        fn_8000A258();
        fn_80009C0C(-0.5f);
        fn_8000A174(NULL, 0x13);
        fn_8000A248();

        f32 y = 16.0f;
        const char *p = fn_8013CD90(self);
        f32 x = 24.0f;

        for (;; p++) {
            String line;
            bool done = false;
            while (!done) {
                switch (*p) {
                case '\n':
                case '\0':
                    fn_800C9874(&line, 1, 0);
                    done = true;
                    break;
                default: {
                    const char *end = fn_80104970(p);
                    while (p != end) {
                        fn_800C9874(&line, 1, *p);
                        p++;
                    }
                    break;
                }
                }
            }
            fn_8001019C((s32)x, (s32)y, 1, S_B6, fn_800C93EC(&line));
            if (*p == '\n') {
                y += (f32)fn_800102BC(-1, 1.0f);
                continue;
            }
            if (*p == '\0') {
                break;
            }
        }
    }
    fn_8000A258();
    fn_80009C0C(0.5f);
    fn_80009B80(0x80);
    fn_8000A248();
}

#pragma cplusplus reset
