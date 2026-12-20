// Segment 0x8007cd08-0x8007cf98 of fepor unit text_8007C5E4 (tools/carve.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
typedef struct { u32 unk0; s8 vals[4]; } E2C4Info;
typedef struct { char labels[4][16]; E2C4Info info; } E2C4Labels;
#include "global.h"
extern void* lbl_803674E8;
extern f32 lbl_803696C8;

extern s32 lbl_803682F0;
extern void *lbl_8026CC58;
extern void *lbl_80289998;
extern f32 lbl_80369690;
extern f32 lbl_803696A8;
extern f32 lbl_803696AC;

s32 fn_8007C5E4(void);


void *fn_8007C64C(void);


s32 fn_8007C65C(void);


void *fn_8007C67C(void);


s32 fn_8007C68C(void);


void *fn_8007C6AC(void);


s32 fn_8007C6BC(void);


void *fn_8007C6DC(void);


s32 fn_8007C6EC(void);


void *fn_8007C70C(void);


s32 fn_8007C71C(void);


void *fn_8007C73C(void);


s32 fn_8007C74C(void);


void fn_8007C76C(void *unused, void *parent, void *node);
#pragma global_optimizer off
s32 fn_8007C8F4(void);
#pragma global_optimizer on
extern void* lbl_80367488;
extern s32 lbl_803693C0;
extern s32 lbl_803693C4;
extern f64 lbl_803693C8;
extern f32 lbl_803693D4;
extern f32 lbl_803693D8;
extern f32 lbl_803693E4;
/* Draw the face-debug mouth-flap start/end label at a node's screen position. */
void fn_8007C968(void *unused, void *parent, void *node);


s32 fn_8007CAC4(void);


s32 fn_8007CB08(void);


void fn_8007CB3C(void *text, u8 leftAlign);


void fn_8007CCE8(s32, f32, f32);


#pragma opt_common_subs off
void fn_8007CD08(void *text, s32 align, f32 x, f32 y, f32 width)
{
  void fn_8000A258(void);
  void fn_8000A174(s32, s32);
  void fn_8000A248(void);
  void fn_80007898(s32);
  void fn_800077D8(f32, f32, f32, f32);
  void fn_800075D8(void);
  void fn_800076AC(s32, s32, s32, s32);
  void fn_80007884(void);
  void **fn_8006EDD8(void *, s32);
  u32 *fn_8018D900(s32);
  void fn_80009F90(void *, s32, s32);
  void fn_80007870(f32);
  void fn_80007838(f32, f32, f32, f32);
  void fn_80007818(f32, f32, f32, f32);
  void fn_80009C0C(f32);
  void fn_8001003C(s16, s16, u8, u8, u8, f32, f32, const char *, ...);
  extern void *lbl_803674F4;
  extern f32 lbl_80369434;
  extern f32 lbl_80369430;
  extern f32 lbl_80369418;
  extern f32 lbl_8036942C;
  extern f32 lbl_80369438;
  extern f32 lbl_8036943C;
  u32 color;
  f32 tw;
  f32 th;
  f32 w;
  f32 h;
  u16 *size;
  void *atlas;
  f32 tx;
  fn_8000A258();
  fn_8000A174(0, 18);
  fn_8000A248();
  fn_80007898(1);
  fn_800077D8(x, y, width, lbl_80369434);
  fn_800075D8();
  fn_800076AC(0, 0, 0, 255);
  fn_80007884();
  size = *fn_8006EDD8(lbl_803674F4, 29);
  h = ((f32) size[0]) * lbl_80369430;
  w = ((f32) size[1]) * lbl_80369430;
  color = *fn_8018D900(1);
  size = *fn_8006EDD8(atlas = lbl_803674F4, 29);
  th = size[1];
  tw = size[0];
  fn_8000A258();
  fn_80009F90(atlas, 29, 17);
  fn_8000A248();
  fn_80007898(1);
  fn_80007870(lbl_80369418);
  tx = x + width;
  fn_80007838(tx, y, lbl_80369418, lbl_80369418);
  fn_80007818(tx + w, y + h, th, tw);
  fn_800076AC(((u8 *) (&color))[0], ((u8 *) (&color))[1], ((u8 *) (&color))[2], 255);
  fn_800075D8();
  fn_80007884();
  fn_8000A258();
  fn_80009C0C(lbl_8036942C);
  fn_8000A248();
  fn_8000A258();
  fn_8000A174(0, 19);
  fn_8000A248();
  fn_8001003C((s16)(lbl_80369438 + x), (s16)(y - lbl_8036943C), align, 0, 0, lbl_80369430, lbl_80369418, text);
  fn_8000A258();
  fn_80009C0C(lbl_80369430);
  fn_8000A248();
}
#pragma opt_common_subs reset

void fn_8007CF98(s32, f32, f32, f32);


void fn_8007CFB8(void *, s32, f32, f32);


void fn_8007CFD8(s32 *arg0, f32 x, f32 y, f32 w, f32 h);


void fn_8007D004(s32, s32, f32, f32, f32, f32);


void fn_8007D024(s32, s32, f32, f32, f32, f32);


void fn_8007D044(s32, s32, f32, f32, f32, f32);
#pragma scheduling on
void fn_8007D064(s32 arg0, s32 arg1, s32 arg2);
#pragma scheduling reset
void fn_8007D0C0(void *arg0);
#pragma use_lmw_stmw on
void fn_8007D270(void *arg0);
#pragma use_lmw_stmw reset

void fn_8007D638(void *arg0);


void fn_8007D7E8(void *arg0);


void fn_8007D7F8(void *arg0);


void fn_8007D924(void *arg0);


void fn_8007D988(void *arg0);


void fn_8007DAB4(void *arg0);
#pragma opt_strength_reduction off
void fn_8007DAC4(void *arg0, void *arg1);
#pragma use_lmw_stmw on
void fn_8007DD78(void *arg0);

extern u8 lbl_80330708[1400];
void fn_8007DF6C(void *arg0);


void fn_8007DFE0(void *arg0);


void fn_8007E2C4(void *arg0);
#pragma opt_common_subs off
#pragma use_lmw_stmw on
/* Draw the unit-info name plate (faction label + unit name). */
void fn_8007E764(void *panel);
#pragma use_lmw_stmw on
void fn_8007EAD8(void *arg0);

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

