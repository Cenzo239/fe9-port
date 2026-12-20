#include "m2c_prelude.h"

#include "fe_string.h"
struct Ctl { u8 pad[0xa4]; void *xa4; };
struct Self {
    u8 pad[0xc]; void *xc; u8 pad1[4]; Ctl *x14; u8 pad2[0x3c]; Ctl *x54; u8 pad3[0x3c]; Ctl *x94; u8 pad4[0x3c]; Ctl *xd4;
    u8 pad5[0x33c]; Ctl *x414, *x418, *x41c; u8 pad6[4]; Ctl *x424, *x428, *x42c, *x430, *x434;
};
extern "C" {
extern u8 lbl_8028FDC0[];
#if !TARGET_PC
String fn_800CB90C(const String &, const char *);
#endif
void fn_800D764C(Self *, s32, s32, s32, const String &, const String &);
Ctl *fn_800D75FC(Self *, const String &);
void fn_800E3F54(Ctl *);
void fn_8011C5DC(void);
void fn_8011C5B4(void);
Self *fn_8011C69C(Self *self, s32 a, s32 b, s32 c) {
    fn_800D764C(self, a, b, c, fn_800CB90C(String("ztool/"), "bgWin.dbx"), String("bgWin"));
    self->xc = lbl_8028FDC0;
    self->x424 = fn_800D75FC(self, String("TerrainBox"));
    self->x428 = fn_800D75FC(self, String("SkyBox"));
    self->x42c = fn_800D75FC(self, String("ObjBox"));
    self->x418 = self->x430 = fn_800D75FC(self, String("OkBtn"));
    self->x41c = self->x434 = fn_800D75FC(self, String("CancelBtn"));
    self->x430->xa4 = (void *)fn_8011C5DC;
    self->x434->xa4 = (void *)fn_8011C5B4;
    self->x14 = self->x424;
    self->x54 = self->x428;
    self->x94 = self->x42c;
    self->xd4 = self->x430;
    self->x414 = self->x424;
    fn_800E3F54(self->x424);
    return self;
}
}
