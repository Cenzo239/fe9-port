#include "m2c_prelude.h"

typedef struct { u16 flags; u16 pad; } Flags;
extern Flags lbl_80367A58;
extern u32 lbl_80367110;
extern void *lbl_80367A5C;
void fn_80122C84(void *);
void fn_8007AD6C(void *);
void fn_80109020(void *);
void fn_8000C60C(void *);
void fn_80120F0C(void);
void fn_800AA208(void);
typedef struct { u8 pad[0x30]; void *x30; void *x34[4]; s32 x44; void *x48[4]; void *x58; } Obj;
static inline void Clr(void) { lbl_80367A58.flags = 0; lbl_80367110 &= ~2; }
static inline void Clr2(u16 v) { lbl_80367A58.flags = v; lbl_80367110 &= ~2; }
static inline void Free1(Obj *o, void *z) { s32 i; for (i = 0; i < 4; i++) { if (o->x34[i]) { fn_80122C84(o->x34[i]); o->x34[i] = z; } } }
static inline void Free2(Obj *o) { s32 i; for (i = 0; i < 4; i++) { if (o->x34[i]) { fn_80122C84(o->x34[i]); o->x34[i] = NULL; } } }
static inline void Free3(Obj *o, void *z) { s32 i; for (i = 0; i < 4; i++) { if (o->x48[i]) { fn_8007AD6C(o->x48[i]); o->x48[i] = z; } } }
static inline void ClrBit(u32 m) { lbl_80367110 &= ~m; }
static inline void SetF(u16 v) { lbl_80367A58.flags = v; }
static inline void ClrAll(void) { lbl_80367A58.flags = 0; }
typedef struct { u32 pad : 30; u32 b1 : 1; u32 b0 : 1; } BFT;
#define BF (*(BFT *)&lbl_80367110)
void fn_8011DDCC(Obj *o) {
    s32 i;
    Free1(o, NULL);
    Free3(o, NULL);
    o->x30 = NULL;
    if (lbl_80367A5C) {
        fn_80109020(lbl_80367A5C);
        lbl_80367A5C = NULL;
    }
    if (o->x58) {
        fn_8000C60C(o->x58);
        o->x58 = NULL;
    }
    fn_80120F0C();
    if (lbl_80367A58.flags & 0x80) {
        fn_800AA208();
        lbl_80367A58.flags &= ~0x80;
    }
    lbl_80367110 &= ~2;
    lbl_80367A58.flags = 0;
}
