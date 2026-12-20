// Segment 0x80033418-0x80033e70 of fepor unit text_800330F8 (tools/carve.py).
/* Functions from 0x800330F8 to 0x80055C70, found by decomp-toolkit. */
#include "common.h"
static inline void Map_WriteColorVertex(f32 x, f32 y, f32 z, const u8 *color) {
u8 r=color[0],g=color[1],b=color[2],a=color[3];
*(volatile f32 *)0xCC008000=x;
*(volatile f32 *)0xCC008000=y;
*(volatile f32 *)0xCC008000=z;
*(volatile u8 *)0xCC008000=r;
*(volatile u8 *)0xCC008000=g;
*(volatile u8 *)0xCC008000=b;
*(volatile u8 *)0xCC008000=a;
}
typedef struct { void *ptr; u8 pad[4]; } Elem8_8003A1E0;
static inline s32 get_4F128_id(void *arg0) {
 void *fn_80037D54(void *);
 s32 fn_8004ABD4(void *,s32);
 s32 value=M2C_FIELD(arg0,s8 *,0x16C);
 if(value>=0)return value;
 return fn_8004ABD4(fn_80037D54(arg0),0);
}
static inline void *get_4F128_resource(void *arg0,s32 value) {
  void ConsoleSetVisible(s32);
 void ConsolePrintf(void *, ...);
 void *fn_8000D354(void *);
 void *fn_80037D54(void *);
 s32 fn_8004ABD4(void *,s32);
 u8 fn_8004AF74(void *,u8);
 void *fn_8004B078(void *,s32);
 void *fn_8004B158(void *);
 s32 fn_8004B1A0(s32);
 u16 fn_8005C144(void *);
 void fn_8005C870(void *,u16);
 u8 fn_80105BC0(void *,s32);
 void sprintf(void *,void *,...);
 extern u8 lbl_8026AB18[];
 extern void *lbl_80366DC8;

 char buf[0x20];
 void *base;
 s32 idx;
 void *name;
 void *resolved;
 
 base=M2C_FIELD(arg0,void * *,0x18C);
 if(M2C_FIELD(arg0,u8 *,3)&4) base=M2C_FIELD(base,void * *,0xC)?fn_8000D354(M2C_FIELD(base,void * *,0xC)):0;
 idx=0;
 if(fn_80105BC0((u8 *)arg0+0x1BC,8)) {
 if(fn_80105BC0((u8 *)base+0x1C,9)) idx=1;
 } else if(fn_80105BC0((u8 *)base+0x1C,2)) idx=1;
 name=M2C_FIELD(arg0,void * *,0x188);
 name=(u8 *)name+idx*4;
 name=M2C_FIELD(name,void * *,0x5C);
 if(!name) name=M2C_FIELD(base,void * *,0x18);
 if(!name) {ConsoleSetVisible(0);name=lbl_8026AB18+0x52;}
 
 if(!name||!*(s8 *)name) return fn_8000D354(lbl_8026AB18+0x53);
 sprintf(buf,lbl_8026AB18+0x5F,name,fn_8004B1A0(value));
 resolved=fn_8000D354(buf);
 if(!resolved) {ConsoleSetVisible(0);return fn_8000D354(lbl_8026AB18+0x53);}
 sprintf(buf,lbl_8026AB18+0x64,fn_8004B158(resolved));
 if(fn_8005C144(buf)==0x8000U) {
 ConsolePrintf(lbl_8026AB18+0x67,buf);
 return fn_8000D354(lbl_8026AB18+0x53);
 }
 return resolved;

}


void fn_8004FE98(s32 arg0, s8 arg1);

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad0[0x168];
    s8 unk16C;
    u8 pad1[0xF];
    void *unk17C;
    u8 pad2[8];
    void *unk188;
    void *unk18C;
} Unit;

typedef struct {
    u8 pad0[0xC];
    u32 unkC;
    u8 pad1[8];
    void *unk18;
} Unk18CObj;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F;
    s32 unk30;
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
    f32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk41;
    s32 unk42;
    s32 unk43;
} UnitStruct;


extern s8 *lbl_80366DC0;

typedef struct {
    u8 pad[0x18];
    s8 c0;
    s8 c1;
    s8 c2;
    s8 c3;
    s8 c4;
    s8 c5;
    s8 c6;
} NameCmpObj;

typedef struct {
    s8 c0;
    s8 c1;
    s8 c2;
    s8 c3;
    s8 c4;
    s8 c5;
    s8 c6;
} NameCmpRef;

extern void* lbl_803672A8;
extern f64 lbl_80368EF8;
extern f64 lbl_80368F08;
extern f32 lbl_80368FC0;
extern f32 lbl_80368FC4;
extern f32 lbl_8036901C;
extern f64 lbl_80368FE0;
extern f64 lbl_80368E80;
extern f32 lbl_80368E24;
extern f32 lbl_80368E28;

void *fn_800330F8(void);
#pragma cplusplus on
extern "C" void fn_80009B8C(u8);
extern "C" void fn_80009D74(f32, f32, f32, f32);
extern "C" void fn_8000A248(void);
extern "C" void fn_8000A258(void);
extern "C" s32 fn_8002F740(void *);
extern "C" void fn_80090C50(s32);
extern "C" void fn_80033108(void *win, void *slot);
#pragma cplusplus reset

/* Set brave-weapon flag (bit 3) on count*2 hit-table entries from the current cursor. */
void fn_800331D4(u8 *hitTbl, s32 count);
#pragma global_optimizer off
#pragma opt_strength_reduction off
void fn_8003333C(u8 *arg0, s32 arg1);
#pragma opt_strength_reduction reset
#pragma global_optimizer reset
void fn_800333DC(u8 *arg0, s32 arg1);


#pragma push
#pragma readonly_strings on
#pragma pool_strings on
/* strings of other functions in this translation unit (pool padding, see docs/MATCHING.md) */
static const char *StringPoolPad_80269750(void) { return "-\000C\000B\000A\000\202\310\202\265\000\203v\203\214\203C\203\204\201[\000\202b\202o"; }

#pragma push
#pragma use_lmw_stmw on
void fn_80033418(s16 *script)
{
  /* Debug dump of an event script: prints one line per command, then the count. */
  void ConsolePrintf(void *, ...);
  void *fn_800A8A88(u32);
  extern u8 lbl_802B14E4[];
  typedef struct { u8 hdr[4]; u8 op; u8 pad; s16 arg; } Cmd; /* commands are 4 bytes from script + 4 */
#define CUR(s) ((Cmd *)((u8 *)(s) + (s)[0] * 4))
#define GetUnit(id) ((id) ? (u8 *)lbl_802B14E4 + ((id) - 1) * 0x280 : (u8 *)0)
  Cmd *cmd;
  s32 count;

  *script = 0;
  ConsolePrintf("\203\214\203R\201[\203h\212J\216n\012");
  count = 0;
  for (;;)
  {
    if (CUR(script)->op == 0) {
      break;
    }
    cmd = CUR(script);
    switch (cmd->op)
    {
        case 0x3:
            ConsolePrintf("\215U\214\202\221\244\202\314\215\305\221\345\202g\202o\202\315%d\202\311\220\335\222\350\202\263\202\352\202\334\202\265\202\275\012", (s8)cmd->arg);
            break;
        case 0x4:
            ConsolePrintf("\215U\214\202\221\244\202\314\202g\202o\202\315%d\202\311\220\335\222\350\202\263\202\352\202\334\202\265\202\275\012", (s8)cmd->arg);
            break;
        case 0x5:
            ConsolePrintf("\215U\214\202\221\244\202\314\215U\214\202\227\315\202\315%d\202\311\220\335\222\350\202\263\202\352\202\334\202\265\202\275\012", (s8)cmd->arg);
            break;
        case 0x6:
            ConsolePrintf("\215U\214\202\221\244\202\314\226h\214\344\227\315\202\315%d\202\311\220\335\222\350\202\263\202\352\202\334\202\265\202\275\012", (s8)cmd->arg);
            break;
        case 0x7:
            ConsolePrintf("\215U\214\202\221\244\202\314\226\275\222\206\227\246\202\315%d\202\311\220\335\222\350\202\263\202\352\202\334\202\265\202\275\012", (s8)cmd->arg);
            break;
        case 0x8:
            ConsolePrintf("\215U\214\202\221\244\202\314\225K\216E\227\246\202\315%d\202\311\220\335\222\350\202\263\202\352\202\334\202\265\202\275\012", (s8)cmd->arg);
            break;
        case 0x9:
            if ((s8)cmd->arg == 0) {
                ConsolePrintf("@3\215U\214\202\221\244\202\314\202g\202o\202\315\225\317\211\273\202\265\202\334\202\271\202\361\202\305\202\265\202\275@1\012");
            }
            if ((s8)CUR(script)->arg > 0) {
                ConsolePrintf("@4\215U\214\202\221\244\202\314\202g\202o\202\315%d\211\361\225\234\202\265\202\275@1\012", (s8)CUR(script)->arg);
            }
            if ((s8)CUR(script)->arg < 0) {
                ConsolePrintf("@2\215U\214\202\221\244\202\315%d\202\314\203_\203\201\201[\203W\202\360\216\363\202\257\202\275@1\012", -(s8)CUR(script)->arg);
            }
            break;
        case 0xA:
            ConsolePrintf("@2\215U\214\202\221\244\202\314\203X\203L\203\213\202\315\214\251\220\330\202\347\202\352\202\334\202\265\202\275@1\012");
            break;
        case 0xB:
            ConsolePrintf("@2\215U\214\202\221\244\202\315\216\200\226S\202\265\202\334\202\265\202\275@1\012");
            break;
        case 0x36:
            ConsolePrintf("@2\226h\214\344\221\244\202\314\221\322\202\277\225\232\202\271\202\252\224\255\223\256@1\012");
            break;
        case 0x34:
            ConsolePrintf("@2\215U\214\202\221\244\202\311\203g\203\211\203C\203A\203\223\203O\203\213\224\255\223\256@1\012");
            break;
        case 0xF:
            ConsolePrintf("\226h\214\344\221\244\202\314\215\305\221\345\202g\202o\202\315%d\202\311\220\335\222\350\202\263\202\352\202\334\202\265\202\275\012", (s8)cmd->arg);
            break;
        case 0x10:
            ConsolePrintf("\226h\214\344\221\244\202\314\202g\202o\202\315%d\202\311\220\335\222\350\202\263\202\352\202\334\202\265\202\275\012", (s8)cmd->arg);
            break;
        case 0x11:
            ConsolePrintf("\226h\214\344\221\244\202\314\215U\214\202\227\315\202\315%d\202\311\220\335\222\350\202\263\202\352\202\334\202\265\202\275\012", (s8)cmd->arg);
            break;
        case 0x12:
            ConsolePrintf("\226h\214\344\221\244\202\314\226h\214\344\227\315\202\315%d\202\311\220\335\222\350\202\263\202\352\202\334\202\265\202\275\012", (s8)cmd->arg);
            break;
        case 0x13:
            ConsolePrintf("\226h\214\344\221\244\202\314\226\275\222\206\227\246\202\315%d\202\311\220\335\222\350\202\263\202\352\202\334\202\265\202\275\012", (s8)cmd->arg);
            break;
        case 0x14:
            ConsolePrintf("\226h\214\344\221\244\202\314\225K\216E\227\246\202\315%d\202\311\220\335\222\350\202\263\202\352\202\334\202\265\202\275\012", (s8)cmd->arg);
            break;
        case 0x15:
            if ((s8)cmd->arg == 0) {
                ConsolePrintf("@3\226h\214\344\221\244\202\314\202g\202o\202\315\225\317\211\273\202\265\202\334\202\271\202\361\202\305\202\265\202\275@1\012");
            }
            if ((s8)CUR(script)->arg > 0) {
                ConsolePrintf("@4\226h\214\344\221\244\202\314\202g\202o\202\315%d\211\361\225\234\202\265\202\275@1\012", (s8)CUR(script)->arg);
            }
            if ((s8)CUR(script)->arg < 0) {
                ConsolePrintf("@2\226h\214\344\221\244\202\315%d\202\314\203_\203\201\201[\203W\202\360\216\363\202\257\202\275@1\012", -(s8)CUR(script)->arg);
            }
            break;
        case 0x16:
            ConsolePrintf("@2\226h\214\344\221\244\202\314\203X\203L\203\213\202\315\214\251\220\330\202\347\202\352\202\334\202\265\202\275@1\012");
            break;
        case 0x17:
            ConsolePrintf("@2\226h\214\344\221\244\202\315\216\200\226S\202\265\202\334\202\265\202\275@1\012");
            break;
        case 0x20:
            ConsolePrintf("@6\215U\214\202\221\244\202\314\215U\214\202----------------------@1\012");
            break;
        case 0x21:
            ConsolePrintf("@6\226h\214\344\221\244\202\314\224\275\214\202----------------------@1\012");
            break;
        case 0x22:
            ConsolePrintf("@6\216x\211\207\215U\214\202\203\206\203j\203b\203g\202\314\215U\214\202----------------------@1\012");
            break;
        case 0x23:
            ConsolePrintf("\202\277\202\310\202\335\202\311\202\261\202\352\202\315\222\307\214\202\202\305\202\267\012");
            break;
        case 0x24:
            ConsolePrintf("@6\203J\203E\203\223\203^\201[\202\314\215U\214\202------------------@1\012");
            break;
        case 0x35:
            ConsolePrintf("@2\224\\\227\315\217\237\225\211!!@1\012");
            break;
        case 0xC:
            ConsolePrintf("@3\215U\214\202\221\244\202\311\224\\\227\315\217\237\225\211\224\255\223\256@1\012");
            break;
        case 0x18:
            ConsolePrintf("@3\226h\214\344\221\244\202\311\224\\\227\315\217\237\225\211\224\255\223\256@1\012");
            break;
        case 0x3B:
            ConsolePrintf("@3\215U\214\202\221\244\202\311\210\352\224\255\211\256\224\255\223\256@1\012");
            break;
        case 0x38:
            ConsolePrintf("@3\215U\214\202\221\244\202\311\221\276\227z\214\225\224\255\223\256@1\012");
            break;
        case 0x3F:
            ConsolePrintf("@3\215U\214\202\221\244\202\311\214\216\214\365\214\225\224\255\223\256@1\012");
            break;
        case 0x41:
            ConsolePrintf("@3\215U\214\202\221\244\202\311\217u\216E\224\255\223\256@1\012");
            break;
        case 0x42:
            ConsolePrintf("@3\215U\214\202\221\244\202\311\226\302\223\256\224\255\223\256@1\012");
            break;
        case 0x43:
            ConsolePrintf("@3\215U\214\202\221\244\202\311\225\220\212\355\224j\211\363\224\255\223\256@1\012");
            break;
        case 0x45:
            ConsolePrintf("@3\226h\214\344\221\244\202\311\227\203\202\314\214\354\202\350\224\255\223\256@1\012");
            break;
        case 0x46:
            ConsolePrintf("@3\226h\214\344\221\244\202\311\213F\202\350\224\255\223\256@1\012");
            break;
        case 0x48:
            ConsolePrintf("@3\215U\214\202\221\244\202\311\217\325\214\202\224\255\223\256@1\012");
            break;
        case 0x49:
            ConsolePrintf("@3\226h\214\344\221\244\202\314\203J\203E\203\223\203^\201[\202\252\215U\214\202\221\244\202\311\224\255\223\256@1\012");
            break;
        case 0x4B:
            ConsolePrintf("@3\215U\214\202\221\244\202\311\203w\203\213\224\255\223\256@1\012");
            break;
        case 0x4C:
            ConsolePrintf("@3\215U\214\202\221\244\202\311\203\212\203U\203C\203A\224\255\223\256@1\012");
            break;
        case 0x4E:
            ConsolePrintf("@3\226h\214\344\221\244\202\315\223\305\202\360\216\363\202\257\202\275@1\012");
            break;
        case 0x3D:
            ConsolePrintf("@3\215U\214\202\221\244\202\311\221_\214\202\224\255\223\256@1\012");
            break;
        case 0x4F:
            ConsolePrintf("@3\215U\214\202\221\244\202\311\221\345\226\202\226@\224\255\223\256@1\012");
            break;
        case 0x44:
            ConsolePrintf("@3\215U\214\202\221\244\202\311\203L\203\203\203\223\203Z\203\213\224\255\223\256@1\012");
            break;
        case 0x40:
            ConsolePrintf("@3\215U\214\202\221\244\202\311\227z\214\365\224\255\223\256@1\012");
            break;
        case 0x3C:
            ConsolePrintf("@3\215U\214\202\221\244\202\311\227E\217\253\224\255\223\256@1\012");
            break;
        case 0x3E:
            ConsolePrintf("@3\215U\214\202\221\244\202\311\223{\202\350\224\255\223\256@1\012");
            break;
        case 0x37:
            ConsolePrintf("@3\215U\214\202\221\244\202\311\227\254\220\257\214\225\224\255\223\256@1\012");
            break;
        case 0x39:
            ConsolePrintf("@3\215U\214\202\221\244\202\311\221\276\227z\214\216\224\255\223\256@1\012");
            break;
        case 0x3A:
            ConsolePrintf("@3\215U\214\202\221\244\202\311\230A\221\261\224\255\223\256@1\012");
            break;
        case 0x50:
            ConsolePrintf("@7\222\312\217\355\215U\214\202\203q\203b\203g\202\305\203t\203F\203C\203Y\217I\227\271@1\012");
            break;
        case 0x51:
            ConsolePrintf("@7\203N\203\212\203e\203B\203J\203\213\203q\203b\203g\202\305\203t\203F\203C\203Y\217I\227\271@1\012");
            break;
        case 0x52:
            ConsolePrintf("@7\213\363\220U\202\350\202\305\203t\203F\203C\203Y\217I\227\271@1\012");
            break;
        case 0x53:
            ConsolePrintf("@7\211\275\202\340\202\265\202\310\202\251\202\301\202\275@1\012");
            break;
        case 0x54:
            ConsolePrintf("@1\217\211\212\372\222l\202\252\220\335\222\350\202\263\202\352\202\334\202\265\202\275\012");
            break;
        case 0x55:
            ConsolePrintf("<<< \203p\203\211\203\201\201[\203^\220\335\222\350\203u\203\215\203b\203N(%d)\012", (s8)cmd->arg);
            break;
        case 0x56:
            ConsolePrintf("<<< \203X\203L\203\213\224\255\223\256\203u\203\215\203b\203N(%d)\012", (s8)cmd->arg);
            break;
        case 0x57:
            ConsolePrintf("<<< \203q\203b\203g\203u\203\215\203b\203N(%d)\012", (s8)cmd->arg);
            break;
        case 0x25:
            ConsolePrintf("@5\220\355\223\254\217I\227\271\201E\215U\214\202\221\244\217\237\227\230@1\012");
            break;
        case 0x26:
            ConsolePrintf("@5\220\355\223\254\217I\227\271\201E\226h\214\344\221\244\217\237\227\230@1\012");
            break;
        case 0x27:
            ConsolePrintf("\220\355\223\254\221O\214o\214\261\222l:%d\012", (s8)cmd->arg);
            break;
        case 0x28:
            ConsolePrintf("\212l\223\276\214o\214\261\222l:%d\012", (s8)cmd->arg);
            break;
        case 0x29:
            ConsolePrintf("@4\203\214\203x\203\213\203A\203b\203v@1\012");
            break;
        case 0x2A:
            ConsolePrintf("\215\305\221\345\202g\202o\202\252%d\217\343\202\252\202\301\202\275\012", (s8)cmd->arg);
            break;
        case 0x2B:
            ConsolePrintf("\227\315\202\252%d\217\343\202\252\202\301\202\275\012", (s8)cmd->arg);
            break;
        case 0x2C:
            ConsolePrintf("\226\202\227\315\202\252%d\217\343\202\252\202\301\202\275\012", (s8)cmd->arg);
            break;
        case 0x2D:
            ConsolePrintf("\213Z\202\252%d\217\343\202\252\202\301\202\275\012", (s8)cmd->arg);
            break;
        case 0x2E:
            ConsolePrintf("\221\254\202\263\202\252%d\217\343\202\252\202\301\202\275\012", (s8)cmd->arg);
            break;
        case 0x2F:
            ConsolePrintf("\215K\211^\202\252%d\217\343\202\252\202\301\202\275\012", (s8)cmd->arg);
            break;
        case 0x30:
            ConsolePrintf("\216\347\224\365\202\252%d\217\343\202\252\202\301\202\275\012", (s8)cmd->arg);
            break;
        case 0x31:
            ConsolePrintf("\226\202\226h\202\252%d\217\343\202\252\202\301\202\275\012", (s8)cmd->arg);
            break;
        case 0x32:
            ConsolePrintf("\210\332\223\256\202\252%d\217\343\202\252\202\301\202\275\012", (s8)cmd->arg);
            break;
        case 0x33:
            ConsolePrintf("\221\314\212i\202\252%d\217\343\202\252\202\301\202\275\012", (s8)cmd->arg);
            break;
        case 0x19:
            ConsolePrintf("\216x\211\207\215U\214\202\203\206\203j\203b\203g\202\252%s\202\311\220\335\222\350\202\263\202\352\202\334\202\265\202\275\012", fn_800A8A88(*(u32 *)(GetUnit((u8)cmd->arg) + 0x188)));
            break;
        case 0x1A:
            ConsolePrintf("\216x\211\207\215U\214\202\203\206\203j\203b\203g\202\314\215\305\221\345\202g\202o\202\315%d\202\311\220\335\222\350\202\263\202\352\202\334\202\265\202\275\012", (s8)cmd->arg);
            break;
        case 0x1B:
            ConsolePrintf("\216x\211\207\215U\214\202\203\206\203j\203b\203g\202\314\202g\202o\202\315%d\202\311\220\335\222\350\202\263\202\352\202\334\202\265\202\275\012", (s8)cmd->arg);
            break;
        case 0x1C:
            ConsolePrintf("\216x\211\207\215U\214\202\203\206\203j\203b\203g\202\314\215U\214\202\227\315\202\315%d\202\311\220\335\222\350\202\263\202\352\202\334\202\265\202\275\012", (s8)cmd->arg);
            break;
        case 0x1D:
            ConsolePrintf("\216x\211\207\215U\214\202\203\206\203j\203b\203g\202\314\226h\214\344\227\315\202\315%d\202\311\220\335\222\350\202\263\202\352\202\334\202\265\202\275\012", (s8)cmd->arg);
            break;
        case 0x1E:
            ConsolePrintf("\216x\211\207\215U\214\202\203\206\203j\203b\203g\202\314\226\275\222\206\227\246\202\315%d\202\311\220\335\222\350\202\263\202\352\202\334\202\265\202\275\012", (s8)cmd->arg);
            break;
        case 0x1F:
            ConsolePrintf("\216x\211\207\215U\214\202\203\206\203j\203b\203g\202\314\225K\216E\227\246\202\315%d\202\311\220\335\222\350\202\263\202\352\202\334\202\265\202\275\012", (s8)cmd->arg);
            break;
    }
    count++;
    *script = *script + 1;
  }
  ConsolePrintf("\203\214\203R\201[\203h\217I\227\271(%d\203X\203e\203b\203v)\012", count);
#undef CUR
#undef GetUnit
}
#pragma pop
#pragma pop


#pragma opt_strength_reduction reset
void fn_80033E70(void *arg0);


void fn_80033E90(void *arg0, s32 arg1);


s32 fn_80033F18(void *self, s32 code);
#pragma global_optimizer off
void fn_80034068(s16 *arg0, s32 arg1, s8 arg2);
#pragma global_optimizer on
void fn_800340E4(s16 *arg0);


void fn_800340F0(void *arg0);


void fn_80034120(void *arg0);
#pragma use_lmw_stmw on
void fn_80034130(void *arg0, void *arg1);
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on
/* Promote the foe copy, then queue battle anims for each stat gain vs the base unit. */
void fn_80034864(s32 battle, void *unit);
#pragma use_lmw_stmw reset

void fn_80034A8C(void *arg0, void *arg1, u8 value, void *arg3, u8 arg4);


/* Roll level-up growths from rates, clamp to class caps, and queue non-zero gains. */
void fn_80034BA8(void *unit, void *gains);
#pragma cplusplus off
#pragma global_optimizer on
#pragma optimization_level 4
#pragma scheduling on
#pragma peephole on
#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_loop_invariants on
#pragma opt_propagation on
#pragma opt_lifetimes on
#pragma dont_inline off
#pragma use_lmw_stmw off
M2C_UNK fn_8003708C();
M2C_UNK fn_8003868C();
u8 fn_800386B0();

void fn_80034F40(s8 *arg0);
#pragma use_lmw_stmw reset
#pragma dont_inline reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
#pragma peephole reset
#pragma scheduling reset
#pragma optimization_level reset
#pragma global_optimizer reset
#pragma cplusplus reset

/* Add rounded growth deltas into the unit's eight growth-progress bytes (clamp 0..255). */
void fn_80034FF0(void *unit, void *deltas);


void fn_800351FC(void *arg0,u8 arg1,void *arg2,void *arg3);
#pragma global_optimizer off
void fn_80036150(s32 arg0);
#pragma optimization_level 3
#pragma use_lmw_stmw on
void fn_80036248(s32 self);
#pragma optimization_level reset
#pragma use_lmw_stmw reset
