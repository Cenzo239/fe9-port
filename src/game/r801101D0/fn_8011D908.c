#include "m2c_prelude.h"

typedef struct { u16 flags; u16 pad; } Flags;
extern Flags lbl_80367A58;
extern u8 lbl_8028FE50[];
extern u8 lbl_8032BDE8[];
extern u32 lbl_80367110;
void fn_80120CE0(Flags *);
void fn_80120CFC(Flags *);
void *fn_8000CA64(void *, void *);
void fn_8012205C(void *);
void fn_8011DED8(void *);
void fn_8000C60C(void *);
void fn_80013864(void);
typedef struct {
    u8 pad[0x30]; void *x30; s32 x34, x38, x3c, x40, x44, x48, x4c, x50, x54, x58;
    u16 x5c; s8 x5e; u8 x5f, x60, x61, x62, x63, x64; s8 x65; u8 x66, x67; u16 x68;
} Obj;
extern char lbl_80274BB0[];
extern char lbl_8032FE04[];
void ConsolePrintf(const char *, ...);
void *fn_8000E0E4(const char *);
char *strncpy(char *, const char *, u32);
#if TARGET_PC /* mods (docs/port/MODS.md) */
#ifdef __cplusplus
extern "C" {
#endif
void fe9_talk_begin(const void* text);
#ifdef __cplusplus
}
#endif
#endif
static inline void Open(void *a, void *parent) {
    Obj *o;
    fn_80120CE0(&lbl_80367A58);
    o = fn_8000CA64(lbl_8028FE50, parent);
    o->x34 = 0;
    o->x38 = 0;
    o->x3c = 0;
    o->x40 = 0;
    o->x48 = 0;
    o->x4c = 0;
    o->x50 = 0;
    o->x54 = 0;
    o->x58 = 0;
    o->x44 = 0;
    o->x5e = -1;
    o->x65 = -1;
    o->x30 = a;
#if TARGET_PC
    fe9_talk_begin(a);   /* mods: text.skip_read / auto-advance */
#endif
    o->x5f = 1;
    o->x68 = 0x10b;
    o->x63 = 0;
    o->x5c = 0x82;
    o->x61 = 0;
    o->x60 = 0;
    o->x62 = 1;
    fn_8012205C(lbl_8032BDE8);
    o->x66 = 1;
    fn_80120CFC(&lbl_80367A58);
    if (lbl_80367110 & 1) {
        fn_8011DED8(o);
        if (!(lbl_80367A58.flags & 0x10)) fn_8000C60C(o);
    } else {
        fn_80013864();
    }
}
void fn_8011D908(const char *name, void *parent) {
    void *a;
    ConsolePrintf(lbl_80274BB0 + 0x52, name);
    a = fn_8000E0E4(name);
    strncpy(lbl_8032FE04, name, 0x1e);
    Open(a, parent);
}
