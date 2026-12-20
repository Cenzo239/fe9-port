// Segment 0x80099094-0x8009991c of fepor unit text_80098E9C (tools/carve.py).
// Segment 0x80098e9c-0x8009991c of fepor unit text_80098D30 (tools/carve.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
extern const f32 lbl_803697DC;
#include "global.h"
extern void* lbl_803674E8;
extern f32 lbl_803696C8;

extern s32 lbl_803682F0;
extern void *lbl_8026CC58;
extern void *lbl_80289998;
extern f32 lbl_80369690;
extern f32 lbl_803696A8;
extern f32 lbl_803696AC;

extern void* lbl_80367488;
extern s32 lbl_803693C0;
extern s32 lbl_803693C4;
extern f64 lbl_803693C8;
extern f32 lbl_803693D4;
extern f32 lbl_803693D8;
extern f32 lbl_803693E4;

extern u8 lbl_80330708[1400];

extern u16 *lbl_803674E0;

#pragma inline

extern f32 lbl_8036A118;
extern f32 lbl_8036A120;
extern f32 lbl_8036A130;
extern f32 lbl_8036A154;

extern f32 lbl_80369768;
extern u16 lbl_80289A60[];

extern u8 lbl_80289B00[16];

extern void* fn_800980D4(s32 arg0);
extern void fn_8017E394(void* arg0, void* arg1, void* arg2, s32 arg3);

extern u8 lbl_80289EB8[16];

extern f32 lbl_803697E0;
extern f32 lbl_803697E4;

#pragma scheduling reset

typedef struct {
    s32 x, y, z;
} Word3;
#if TARGET_PC
/* host: the MWCC ABI of fn_8009933C's block-scope callees: fn_800983E0 returns the Word3
   through a pointer in its first argument (definition (out, unit)), fn_80147548 takes it by
   reference; called as plain arm64 struct return / by-value argument they wrote the position
   into the unit and the battle lost its combatants */
void fn_800983E0__sret(Word3 *, void *) __asm__(HTU_SYM("fn_800983E0"));
s32 fn_80147548__ref(void *, const Word3 *, s32) __asm__(HTU_SYM("fn_80147548"));
static inline Word3 fe9_800983E0(void *u) { Word3 r; fn_800983E0__sret(&r, u); return r; }
static inline void fe9_80147548(void *a, Word3 w, s32 n) { fn_80147548__ref(a, &w, n); }
#endif

static inline void *get_280(void **handle) {
    void *t;

    t = *handle;
    if (t != NULL) {
        return *(void **)((u8 *)t + 0x280);
    }
    return NULL;
}


void fn_80098D30(void *arg0);


void fn_80098DA4(void);


void fn_80098E1C(s32 arg0);


void fn_80098E9C(void *arg0);


#pragma push
#pragma opt_propagation off
void fn_80099094(void *arg0)
{
  void fn_800975C4(s16);
  s32 fn_800970C8(s16);
  u32 fn_800971F8(s32);
  void *fn_80095934(void *, s32, s32);
  void *fn_80053C30(void *, void *);
  void fn_800536CC(void *, void *);
  void fn_800536D8(void *, void *);
  void fn_8005306C(void *);
  void fn_80184688(void *, s32, s32, void *);
  void fn_800983E0(void *, void *);
  void fn_80147548(void *, void *, s32);
  void fn_80025624(s32, s8);
  void fn_8017F70C(void *, void *);
  void fn_8017E0C0(void *, s32, void *);
  void fn_8017F040(void *, s32, void *);
  void fn_80184C7C(void *, s32, s32, s32);
  void fn_80184BE8(void *, s32, s32, s32);
  void fn_8018CFA4(s32, s32, s32, s32, void *);
  void fn_800536B0(void *, f32, f32, f32);
  extern u8 lbl_8026D230[];
  extern s32 lbl_80367240;
  s32 sp38[3];
  s32 sp2C[3];
  s32 sp20[3];
  s32 sp14[3];
  s32 sp8[3];
  void *self;
  s32 temp_r30;
  s16 temp_r29;
  void *temp_r29_2;
  void *temp_r3;
  void *var_r0;
  self = arg0;
  temp_r29 = *((s16 *) (((u8 *) self) + 0x46));
  fn_800975C4(temp_r29);
  temp_r30 = (s32) (*((f32 *) (((u8 *) (*((void **) (((u8 *) self) + 0x38)))) + 0xC)));
  if (temp_r30 == 0)
  {
    temp_r30 = fn_800970C8(temp_r29);
    temp_r3 = fn_80095934(*((void **) (((u8 *) self) + 0x38)), temp_r30, fn_800971F8(temp_r29));
    if (temp_r3 != NULL)
    {
      temp_r29_2 = fn_80053C30(temp_r3, self);
      fn_800536CC(temp_r29_2, *((void **) (*((void **) (((u8 *) self) + 0x38)))));
      fn_800536D8(temp_r29_2, *((void **) (*((void **) (((u8 *) self) + 0x3C)))));
      fn_8005306C(temp_r29_2);
    }
    fn_80184688(get_280((void **) (*((void **) (((u8 *) self) + 0x3C)))), 1, 2, self);
    fn_800983E0(sp14, *((void **) (((u8 *) self) + 0x3C)));
    sp8[0] = sp14[0];
    sp8[1] = sp14[1];
    sp8[2] = sp14[2];
    fn_80147548(lbl_8026D230 + 0xE3, sp8, 0x64);
    fn_80025624(lbl_80367240, 4);
    if ((*((u8 *) (((u8 *) self) + 0x34))) != 2)
    {
      fn_8017F70C(*((void **) (((u8 *) self) + 0x38)), self);
    }
  }
  else
  {
    fn_800983E0(sp2C, *((void **) (((u8 *) self) + 0x38)));
    *((Word3 *) sp20) = *((Word3 *) sp2C);
    *((Word3 *) sp38) = *((Word3 *) sp2C);
    fn_80147548(lbl_8026D230 + 0x104, sp38, 0x64);
    var_r0 = get_280((void **) (*((void **) (((u8 *) self) + 0x38))));
    if (var_r0 != NULL)
    {
      fn_80184C7C(get_280((void **) (*((void **) (((u8 *) self) + 0x38)))), 9, 2, 0);
      fn_80184BE8(get_280((void **) (*((void **) (((u8 *) self) + 0x38)))), 8, 8, 0);
      fn_80184688(get_280((void **) (*((void **) (((u8 *) self) + 0x38)))), 1, 2, self);
    }
    fn_8018CFA4(0xF, 6, 2, 0, self);
    temp_r3 = fn_80053C30(lbl_8026D230 + 0x119, self);
    fn_800536B0(temp_r3, *((f32 *) (&sp20[0])), *((f32 *) (&sp20[1])), *((f32 *) (&sp20[2])));
    fn_8017E0C0(*((void **) (((u8 *) self) + 0x38)), temp_r30, self);
    if ((*((u8 *) (((u8 *) self) + 0x34))) != 2)
    {
      fn_8017F040(*((void **) (((u8 *) self) + 0x38)), temp_r30, self);
    }
    fn_80025624(lbl_80367240, 8);
  }
}
#pragma opt_propagation reset
#pragma pop

static inline void fn_8009933C_Take(void *self) {
s32 fn_80098140(void); u8 fn_8005F7F0(void *); u8 fn_8005F9B8(void *,s32);
s32 fn_800970C8(s16); s32 fn_800971F8(s16); void fn_800975C4(s16);
void fn_8009A0A4(void *,s16); void *fn_800958C4(s32);
void fn_8017DF54(void *,void *,void *);
void *fn_80095934(void *,s32,s32); void *fn_80053C30(void *,void *);
void fn_800536CC(void *,void *); void fn_800536D8(void *,void *); void fn_8005306C(void *);
#if TARGET_PC
void fn_80184688(void *,s32,s32,void *); void fn_80025624(void *,s32);
#define fn_800983E0 fe9_800983E0
#define fn_80147548 fe9_80147548
#else
void fn_80184688(void *,s32,s32,void *); Word3 fn_800983E0(void *);
void fn_80147548(void *,Word3,s32); void fn_80025624(void *,s32);
#endif
void fn_8017F70C(void *,void *); void fn_8017E0C0(void *,s32,void *); void fn_8017F040(void *,s32,void *);
void fn_80184C7C(void *,s32,s32,s32); void fn_80184BE8(void *,s32,s32,s32); void fn_8017F474(void *,void *);
s32 fn_80097740(void); void *fn_80098094(void); void *fn_8009809C(void);
u8 fn_8004BF80(void *); void fn_8000C188(void *);
extern u8 lbl_8026D230[]; extern void *lbl_80367240;
s32 value;
void *p; s32 amount;
s16 index=M2C_FIELD(self,s16 *,0x46);
value=fn_800971F8(index);
fn_800975C4(index);
p=fn_800958C4(value);
if(p) fn_8017DF54(M2C_FIELD(self,void **,0x3c),p,self);
amount=(s32)M2C_FIELD(M2C_FIELD(self,void **,0x3c),f32 *,12);
if(amount==0) {
s32 kind=fn_800970C8(index);
p=fn_80095934(M2C_FIELD(self,void **,0x38),kind,fn_800971F8(index));
if(p) {
p=fn_80053C30(p,self);
fn_800536CC(p,*M2C_FIELD(self,void ***,0x38));
fn_800536D8(p,*M2C_FIELD(self,void ***,0x3c));
fn_8005306C(p);
}
fn_80184688(get_280(M2C_FIELD(self,void ***,0x3c)),1,2,self);
fn_80147548(lbl_8026D230+0xe3,fn_800983E0(M2C_FIELD(self,void **,0x3c)),100);
fn_80025624(lbl_80367240,4);
if(M2C_FIELD(self,u8 *,0x34)!=2) fn_8017F70C(M2C_FIELD(self,void **,0x3c),self);
} else {
fn_8009A0A4(self,index);
fn_8017E0C0(M2C_FIELD(self,void **,0x3c),amount,self);
if(M2C_FIELD(self,u8 *,0x34)!=2) fn_8017F040(M2C_FIELD(self,void **,0x3c),amount,self);
}
}
#pragma use_lmw_stmw on
void fn_8009933C(void *arg0) {
s32 fn_80098140(void); u8 fn_8005F7F0(void *); u8 fn_8005F9B8(void *,s32);
s32 fn_800970C8(s16); s32 fn_800971F8(s16); void fn_800975C4(s16);
void fn_8009A0A4(void *,s16); void *fn_800958C4(s32);
void fn_8017DF54(void *,void *,void *);
void *fn_80095934(void *,s32,s32); void *fn_80053C30(void *,void *);
void fn_800536CC(void *,void *); void fn_800536D8(void *,void *); void fn_8005306C(void *);
#if TARGET_PC
void fn_80184688(void *,s32,s32,void *); void fn_80025624(void *,s32);
#define fn_800983E0 fe9_800983E0
#define fn_80147548 fe9_80147548
#else
void fn_80184688(void *,s32,s32,void *); Word3 fn_800983E0(void *);
void fn_80147548(void *,Word3,s32); void fn_80025624(void *,s32);
#endif
void fn_8017F70C(void *,void *); void fn_8017E0C0(void *,s32,void *); void fn_8017F040(void *,s32,void *);
void fn_80184C7C(void *,s32,s32,s32); void fn_80184BE8(void *,s32,s32,s32); void fn_8017F474(void *,void *);
s32 fn_80097740(void); void *fn_80098094(void); void *fn_8009809C(void);
u8 fn_8004BF80(void *); void fn_8000C188(void *);
extern u8 lbl_8026D230[]; extern void *lbl_80367240;
Word3 pos;
void *self;
void *unit;
u8 *input;
unit=(void *)fn_80098140();
input=(u8 *)unit+0x1c;
self=arg0;
if(fn_8005F7F0(input)) {
s32 command=fn_800970C8(M2C_FIELD(self,s16 *,0x46));
s32 flags=fn_800971F8(M2C_FIELD(self,s16 *,0x46));
switch(command) {
case 0x50: case 0x51:
if(fn_8005F9B8(input,0)) {
if(M2C_FIELD(self,s8 *,0x41)<=0) fn_8009A0A4(self,M2C_FIELD(self,s16 *,0x46));
else { if(flags&1) {

s32 amount;
fn_8009933C_Take(self);
amount=(s32)M2C_FIELD(M2C_FIELD(self,void **,0x38),f32 *,12);
if(amount) {
fn_8017E0C0(M2C_FIELD(self,void **,0x38),amount,self);
if(M2C_FIELD(self,u8 *,0x34)!=2) fn_8017F040(M2C_FIELD(self,void **,0x38),amount,self);
fn_80184688(get_280(M2C_FIELD(self,void ***,0x38)),1,32,self);
}
} else {
fn_8009933C_Take(self);
}
M2C_FIELD(self,u8 *,0x41)--;
}
}
break;
case 0x52:
if(fn_8005F9B8(input,1)) {
fn_800975C4(M2C_FIELD(self,s16 *,0x46));
if(M2C_FIELD(self,u8 *,0x34)!=1) {
fn_80184C7C(get_280(M2C_FIELD(self,void ***,0x3c)),7,2,0);
fn_80184BE8(get_280(M2C_FIELD(self,void ***,0x3c)),8,8,0);
}
if(M2C_FIELD(self,u8 *,0x34)!=2) fn_8017F474(M2C_FIELD(self,void **,0x3c),self);
pos=fn_800983E0(M2C_FIELD(self,void **,0x3c)); fn_80147548(lbl_8026D230+0xf6,pos,100);
M2C_FIELD(self,u8 *,0x41)--;
} break;
}
{u8 advance;
if(input) {
s8 old=M2C_FIELD(self,s8 *,0x43);
if(fn_8005F9B8(input,1)) M2C_FIELD(self,u8 *,0x43)--;
if(fn_8005F9B8(input,0)) M2C_FIELD(self,u8 *,0x43)++;
if(old!=M2C_FIELD(self,s8 *,0x43) && M2C_FIELD(self,s8 *,0x43)==0 && M2C_FIELD(self,s8 *,0x41)>0) advance=1; else goto noAdvance;
} else if(M2C_FIELD(self,s8 *,0x41)>0) advance=1; else {noAdvance: advance=0;}
if(advance) {
M2C_FIELD(self,s16 *,0x46)=fn_80097740();
M2C_FIELD(self,void **,0x38)=fn_80098094();
M2C_FIELD(self,void **,0x3c)=fn_8009809C();
M2C_FIELD(self,u8 *,0x43)=0;
}
}
}
if(fn_8004BF80(unit)) {fn_80184C7C(unit,8,4,0); fn_8000C188(self);}
}
#pragma use_lmw_stmw reset
void fn_8009991C(void *arg0);
#pragma optimization_level 3
void fn_80099994(void *arg0);
#pragma optimization_level reset
void fn_80099AD0(void *arg0);
#pragma use_lmw_stmw on
void fn_80099BF8(void *arg0);
#pragma use_lmw_stmw off
void fn_80099CA4(void *arg0);


void fn_80099D2C(void *arg0);


void fn_80099DC4(s32 arg0);


void fn_80099E54(void *arg0);


void fn_80099ED0(void *arg0);


void fn_80099EF4(void *arg0);


void fn_80099F20(void *arg0);


/* Face event-slot units toward each other and play their talk MU blend anims. */
void fn_80099FAC(s32 parent);
#pragma use_lmw_stmw on
void fn_8009A0A4(void *arg0, s16 arg1);

void fn_8009A514(void);


void fn_8009A54C(void);


void fn_8009A584(void);


void fn_8009A5BC(void);
