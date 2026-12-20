#include "m2c_prelude.h"

extern char lbl_80274BB0[];
extern char lbl_8032FE04[];
extern u8 lbl_8028FE50[];
extern u16 lbl_80367A58;
void ConsolePrintf(const char *, ...);
void *fn_8000E0E4(const char *);
char *strncpy(char *, const char *, u32);
u8 *fn_8000C0C0(void *);
void fn_8000C070(void *, s32);
#if TARGET_PC /* mods (docs/port/MODS.md) */
#ifdef __cplusplus
extern "C" {
#endif
void fe9_talk_begin(const void* text);
#ifdef __cplusplus
}
#endif
#endif
void fn_8011D87C(const char *name) {
    void *r;
    u8 *p;
    ConsolePrintf(lbl_80274BB0 + 0x35, name);
    r = fn_8000E0E4(name);
    strncpy(lbl_8032FE04, name, 0x1e);
    p = fn_8000C0C0(lbl_8028FE50);
    *(void **)(p + 0x30) = r;
#if TARGET_PC
    fe9_talk_begin(r);   /* mods: text.skip_read / auto-advance */
#endif
    lbl_80367A58 &= ~0x10;
    fn_8000C070(p, 1);
}
