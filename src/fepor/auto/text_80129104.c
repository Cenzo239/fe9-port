// Segment 0x80129104-0x80129464 of fepor unit text_80127E94 (tools/carve.py).
/* Functions from 0x80127E94 to 0x8012C368, found by decomp-toolkit. */
#include "common.h"
typedef struct AiItemEntry { char *name; u32 key; u8 (*fn)(void *, s32); } AiItemEntry;
static inline AiItemEntry *Ai_FindItemEntry(void *unit, u32 key) {
extern AiItemEntry lbl_802909F8[];
u8 fn_80093218(void *, u32);
AiItemEntry *walk;
if(fn_80093218(unit,key)) {
for(walk=lbl_802909F8;walk->key;walk++) {
if(key==walk->key && walk->fn) return walk;
}
}
return 0;
}

extern u8 lbl_80290AA0[0x40];
extern u8 lbl_8032BB58[0x200];
extern u8 lbl_80330708[0x578];

extern s32 lbl_80367A88;

extern const f32 lbl_8036A3C0;
extern const f32 lbl_8036A3C4;
extern f64 lbl_8036A3C8;
extern f64 lbl_8036A418;

#pragma cplusplus on
extern "C" void fn_80127E94(void *arg0);
#pragma cplusplus reset
s32 fn_80127EC0(void);


void fn_80127EF4(void);
#pragma cplusplus on
extern "C" s32 fn_80127F20(void *arg0, void *arg1, void *arg2);
#pragma cplusplus reset

void fn_80127F8C(void **arg0, void *arg1, void *arg2);
#pragma cplusplus on
#pragma cplusplus reset


void fn_80128108(void);


void fn_80128134(void);


void fn_80128160(s32 arg0, s32 arg1, s32 arg2);


void fn_801281E4(s32 arg0, s32 arg1, s32 arg2);


void fn_80128268(s32 arg0,s32 arg1,s32 arg2);


void fn_801282E8(s32 arg0, s32 arg1, s32 arg2);


void fn_8012835C(s32 arg0, s32 arg1, s32 arg2);


void fn_801283D4(void *arg0);


void fn_801285C4(void *arg0);


void fn_80128618(void *arg0);


void fn_80128630(void *arg0);


void fn_801286F8(void *arg0, s32 arg1);


void fn_80128708(void *arg0, s8 arg1);


s32 fn_80128710(void);


u8 fn_80128718(void *arg0, s32 arg1);


s32 fn_801287B8(void);


u8 fn_801287C0(void *arg0);


u8 fn_80128C3C(void *arg0, s32 arg1);
#pragma use_lmw_stmw on
u8 fn_80128D98(void *arg0, s32 arg1);
#pragma cplusplus off
u8 fn_80129104(void *arg0) {
extern u8 lbl_8032B3C0[];
typedef AiItemEntry Tbl;
extern Tbl lbl_802909F8[];
u8 fn_801001F0(u32);
s32 fn_80092198(void *,u8);
u8 fn_80093218(void *,u32);
u8 fn_801287C0(void *);
Tbl *entry;
u32 key;
u8 kind;
u8 *p;
s32 i;
if ((lbl_8032B3C0[1]&2) || (M2C_FIELD(arg0,u32 *,0x254)&0x03000000)) return 0;
if(fn_801287C0(arg0)==0) {
for(i=0,p=arg0;i<4;i++,p+=8) {
if(M2C_FIELD(p,u32 *,0x1EC)==0) break;
kind=fn_801001F0(M2C_FIELD(p,u32 *,0x1EC));
if(kind!=0 && i==fn_80092198(arg0,kind)) {
key=M2C_FIELD(p,u32 *,0x1EC);
entry=Ai_FindItemEntry(arg0,key);
if(entry && entry->fn(arg0,i)) break;
}
}
}
return lbl_8032B3C0[0x21C];
}
u8 fn_8012923C(void *arg0) {
extern u8 lbl_8032B3C0[];
typedef AiItemEntry Tbl;
extern Tbl lbl_802909F8[];
u8 fn_801001F0(u32);
s32 fn_80092198(void *,u8);
u8 fn_80093218(void *,u32);
u8 fn_801287C0(void *);
Tbl *entry;
u32 key;
u8 kind;
u8 *p;
s32 i;
if ((lbl_8032B3C0[1]&2) || (M2C_FIELD(arg0,u32 *,0x254)&0x03000000)) return 0;
if(fn_801287C0(arg0)==0) {
for(i=0,p=arg0;i<4;i++,p+=8) {
if(M2C_FIELD(p,u32 *,0x1EC)==0) break;
kind=fn_801001F0(M2C_FIELD(p,u32 *,0x1EC));
if(kind==0 || i==fn_80092198(arg0,kind)) {
key=M2C_FIELD(p,u32 *,0x1EC);
entry=Ai_FindItemEntry(arg0,key);
if(entry && entry->fn(arg0,i)) break;
}
}
}
return lbl_8032B3C0[0x21C];
}

void fn_80129374(void) {
    u32 fn_80019E04(u32);
    extern u32 lbl_802909F8[48];
    u32 *p;

    for (p = lbl_802909F8; p[0] != 0; p += 3) {
        p[1] = fn_80019E04(p[0]);
    }
}

void fn_801293C0(void) {
    void fn_8000BF00(void *);
    extern u8 lbl_80290A40[];
    s32 base;

    base = (s32)lbl_80290A40;
    fn_8000BF00((void *)(base + 0x1BC));
    fn_8000BF00((void *)(base + 0x190));
    fn_8000BF00((void *)(base + 0x164));
    fn_8000BF00((void *)(base + 0x130));
    fn_8000BF00((void *)(base + 0xFC));
    fn_8000BF00((void *)(base + 0xA0));
    fn_8000BF00((void *)(base + 0x18));
    fn_8000BF00((void *)(base + 0x60));
}

void fn_8012942C(s32 arg0, s32 arg1) {
    extern u8 lbl_80290BFC[];
    void *fn_8000CAA0(u8 *, s32);
    s32 *obj;
    obj = (s32 *)fn_8000CAA0(lbl_80290BFC, arg1);
    obj[0x30 / 4] = arg0;
}

void fn_80129464(void *arg0);


void fn_8012955C(void);


void fn_80129588(s32 arg0, u32 arg1);


void fn_801295DC(void *arg0);


void fn_8012961C(void *arg0);


void fn_80129708(s32 arg0, u32 arg1);


void fn_8012975C(void *arg0);


void fn_8012979C(void *arg0);


void fn_80129888(void *arg0, void *arg1);


void fn_801298FC(void *arg0);
#pragma use_lmw_stmw on
/* Fade each listed model from transparent to opaque over 60 frames, then clear the process. */
void fn_80129984(void *proc);
#pragma use_lmw_stmw off
void fn_80129A48(void *arg0);


void fn_80129A84(void *arg0, void *arg1);


void fn_80129AF8(void *arg0);
#pragma use_lmw_stmw on
/* Fade each listed model from opaque to transparent over 60 frames, then clear the process. */
void fn_80129B80(void *proc);
#pragma use_lmw_stmw off
void fn_80129C44(void *arg0);
#pragma use_lmw_stmw on
void fn_80129CA8(s32 arg0, s32 arg1, u8 arg2, s32 arg3, s32 arg4, u32 arg5);

void fn_80129F68(void *arg0);
#pragma use_lmw_stmw on
void fn_80129FA4(void *arg0);
#pragma use_lmw_stmw reset
void fn_8012A240(void *);


void fn_8012A260(void *arg0);


void fn_8012A45C(void *arg0);


void fn_8012A4CC(void *arg0);
#pragma use_lmw_stmw on
#pragma global_optimizer off
void fn_8012A530(void *arg0);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

s32 fn_8012AA68(void *arg0);


void fn_8012AA90(s32 arg0,s32 arg1,void *arg2);


/* Fade the map object at +0x30 out if visible, else in; collect linked objs into the fade process. */
void fn_8012ABAC(void *proc);


/* Spawn map effect and SE at the tile stored in the process userdata. */
void fn_8012AC88(void *proc);


void fn_8012AD80(void);
#pragma use_lmw_stmw on
void fn_8012ADAC(s32 arg0, s32 arg1, u32 arg2);
#pragma use_lmw_stmw reset
void fn_8012AEC4(void *arg0);


void fn_8012AF4C(void *arg0);


void fn_8012B230(void *arg0);


void fn_8012B394(void);


void fn_8012B3C0(s32 arg0, s32 arg1, s32 arg2);


extern u8 lbl_80290A40[16];
void fn_8012B42C(s32 arg0);


void fn_8012B458(void *arg0);


void fn_8012B488(s32 arg0);
#pragma use_lmw_stmw on
void fn_8012B554(void *arg0);
#pragma use_lmw_stmw on
void fn_8012B7DC(void *arg0);


void fn_8012C21C(void *arg0);


void fn_8012C2CC(void *arg0);


void fn_8012C330(void *arg0);
#include "common.h"
#include "structs.h"

extern s32 lbl_80367A88;

