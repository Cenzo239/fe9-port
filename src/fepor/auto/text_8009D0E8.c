// Cut from fepor-decomp unit auto__text_8009B55C.c (tools/cut_fepor.py).
/* Functions from 0x8007C5E4 to 0x8009F0BC, found by decomp-toolkit. */
#include "common.h"
#include "global.h"
typedef struct HudColor { u8 r, g, b, a; } HudColor;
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

void fn_8009B55C(s32 tex, s32 mode, f32 x, f32 y);


void fn_8009B738(s32 arg0, s32 arg1);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma use_lmw_stmw on
#pragma opt_propagation off
void fn_8009B900(s32 arg0, s32 arg1);
#pragma pop
/* Draw the debug guide rectangle and optional T/E markers from lbl_80367110. */
void fn_8009CF28(void);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_8009D0E8(s32 arg0, s32 arg1) {
    void fn_8000A258(void);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_80007898(s32);
    void fn_80007858(f32, f32);
    void fn_80007124(void *);
    void fn_80007884(void);
    s32 sprintf(char *, char *, ...);
    extern u8 lbl_8026D568[];
    extern u8 lbl_803121C8[];
    extern f64 lbl_80369908;
    extern f32 lbl_803698FC, lbl_80369900;
    extern f32 lbl_8036996C, lbl_80369930, lbl_80369970, lbl_80369968;
    extern f32 lbl_80369974, lbl_80369978, lbl_8036997C, lbl_80369980;
    extern f32 lbl_80369984, lbl_80369988, lbl_8036998C, lbl_80369990;
    extern f32 lbl_80369994, lbl_80369998, lbl_8036999C, lbl_803699A0;
    extern f32 lbl_803699A4, lbl_803699A8, lbl_803699AC, lbl_803699B0;
    extern f32 lbl_803699B4, lbl_803699B8, lbl_803699BC, lbl_803699C0;
    extern f32 lbl_803699C4, lbl_803699C8, lbl_803699CC;

    char sp368[0x20]; char sp348[0x20]; char sp328[0x20]; char sp308[0x20];
    char sp2E8[0x20]; char sp2C8[0x20]; char sp2A8[0x20]; char sp288[0x20];
    char sp268[0x20]; char sp248[0x20]; char sp228[0x20]; char sp208[0x20];
    char sp1E8[0x20]; char sp1C8[0x20]; char sp1A8[0x20]; char sp188[0x20];
    char sp168[0x20]; char sp148[0x20]; char sp128[0x20]; char sp108[0x20];
    char spE8[0x20]; char spC8[0x20]; char spA8[0x20]; char sp88[0x20];
    char sp68[0x20]; char sp48[0x20]; char sp28[0x20]; char sp8[0x20];

    fn_8000A258();
    fn_80009D74((f32)arg0, (f32)arg1, lbl_803698FC, lbl_80369900);
    fn_8000A174(0, 0x23);
    fn_8000A248();

    sprintf(sp368, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0x54, *(s32 *)(lbl_803121C8 + 0x00));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_803698FC); fn_80007124(sp368); fn_80007884();
    sprintf(sp348, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0x5D, *(s32 *)(lbl_803121C8 + 0x04));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_8036996C); fn_80007124(sp348); fn_80007884();
    sprintf(sp328, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0x67, *(s32 *)(lbl_803121C8 + 0x08));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_80369930); fn_80007124(sp328); fn_80007884();
    sprintf(sp308, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0x72, *(s32 *)(lbl_803121C8 + 0x0C));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_80369970); fn_80007124(sp308); fn_80007884();
    sprintf(sp2E8, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0x7E, *(s32 *)(lbl_803121C8 + 0x10));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_80369968); fn_80007124(sp2E8); fn_80007884();
    sprintf(sp2C8, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0x8B, *(s32 *)(lbl_803121C8 + 0x14));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_80369974); fn_80007124(sp2C8); fn_80007884();
    sprintf(sp2A8, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0x97, *(s32 *)(lbl_803121C8 + 0x18));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_80369978); fn_80007124(sp2A8); fn_80007884();
    sprintf(sp288, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0xA3, *(s32 *)(lbl_803121C8 + 0x1C));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_8036997C); fn_80007124(sp288); fn_80007884();
    sprintf(sp268, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0xB1, *(s32 *)(lbl_803121C8 + 0x20));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_80369980); fn_80007124(sp268); fn_80007884();
    sprintf(sp248, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0xBF, *(s32 *)(lbl_803121C8 + 0x24));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_80369984); fn_80007124(sp248); fn_80007884();
    sprintf(sp228, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0xC9, *(s32 *)(lbl_803121C8 + 0x28));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_80369988); fn_80007124(sp228); fn_80007884();
    sprintf(sp208, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0xDA, *(s32 *)(lbl_803121C8 + 0x2C));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_8036998C); fn_80007124(sp208); fn_80007884();
    sprintf(sp1E8, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0xEE, *(s32 *)(lbl_803121C8 + 0x40));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_80369990); fn_80007124(sp1E8); fn_80007884();
    sprintf(sp1C8, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0xF5, *(s32 *)(lbl_803121C8 + 0x44));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_80369994); fn_80007124(sp1C8); fn_80007884();
    sprintf(sp1A8, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0xFD, *(s32 *)(lbl_803121C8 + 0x48));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_80369998); fn_80007124(sp1A8); fn_80007884();
    sprintf(sp188, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0x105, *(s32 *)(lbl_803121C8 + 0x4C));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_8036999C); fn_80007124(sp188); fn_80007884();
    sprintf(sp168, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0x111, *(s32 *)(lbl_803121C8 + 0x50));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_803699A0); fn_80007124(sp168); fn_80007884();
    sprintf(sp148, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0x119, *(s32 *)(lbl_803121C8 + 0x54));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_803699A4); fn_80007124(sp148); fn_80007884();
    sprintf(sp128, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0x122, *(s32 *)(lbl_803121C8 + 0x58));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_803699A8); fn_80007124(sp128); fn_80007884();
    sprintf(sp108, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0x12B, *(s32 *)(lbl_803121C8 + 0x5C));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_803699AC); fn_80007124(sp108); fn_80007884();
    sprintf(spE8, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0x134, *(s32 *)(lbl_803121C8 + 0x60));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_803699B0); fn_80007124(spE8); fn_80007884();
    sprintf(spC8, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0x140, *(s32 *)(lbl_803121C8 + 0x64));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_803699B4); fn_80007124(spC8); fn_80007884();
    sprintf(spA8, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0x147, *(s32 *)(lbl_803121C8 + 0x84));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_803699B8); fn_80007124(spA8); fn_80007884();
    sprintf(sp88, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0x155, *(s32 *)(lbl_803121C8 + 0x88));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_803699BC); fn_80007124(sp88); fn_80007884();
    sprintf(sp68, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0x164, *(s32 *)(lbl_803121C8 + 0x8C));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_803699C0); fn_80007124(sp68); fn_80007884();
    sprintf(sp48, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0x172, *(s32 *)(lbl_803121C8 + 0x90));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_803699C4); fn_80007124(sp48); fn_80007884();
    sprintf(sp28, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0x181, *(s32 *)(lbl_803121C8 + 0x94));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_803699C8); fn_80007124(sp28); fn_80007884();
    sprintf(sp8, (char *)lbl_8026D568 + 0x4B, (char *)lbl_8026D568 + 0x18F, *(s32 *)(lbl_803121C8 + 0x98));
    fn_80007898(0xA); fn_80007858(lbl_803698FC, lbl_803699CC); fn_80007124(sp8); fn_80007884();

    *(s32 *)(lbl_803121C8 + 0xA0) = *(s32 *)(lbl_803121C8 + 0x9C);
}
#pragma pop
#pragma push
#pragma optimization_level 4
#pragma use_lmw_stmw on
#pragma opt_loop_invariants off
void fn_8009D95C(s32 arg0, s32 arg1) {
    void fn_80007124(void *);
    void fn_800072B0(u32 *, u32 *, u32 *, u32 *);
    void fn_800075D8(void);
    void fn_800076AC(u8, u8, u8, u8);
    void fn_80007790(f32, f32, f32, f32);
    void fn_800077D8(f32, f32, f32, f32);
    void fn_80007858(f32, f32);
    void fn_80007884(void);
    void fn_80007898(s32);
    void fn_80009D74(f32, f32, f32, f32);
    void fn_8000A174(s32, s32);
    void fn_8000A248(void);
    void fn_8000A258(void);
    void sprintf(void *, void *, s32, ...);
    extern u32 lbl_80312100[];
    extern u32 lbl_80369890, lbl_80369894, lbl_80369898, lbl_8036989C;
    extern u32 lbl_803698A0, lbl_803698A4, lbl_803698A8, lbl_803698AC;
    extern u32 lbl_803698B0, lbl_803698B4;
    extern const f32 lbl_803698F8, lbl_803698FC, lbl_80369900;
    extern const f32 lbl_80369904, lbl_8036996C, lbl_803699D0, lbl_803699D4, lbl_803699D8;
    extern const f32 lbl_803699DC, lbl_803699E0, lbl_803699E4;
    extern const f32 lbl_80369930, lbl_80369968, lbl_80369970;
    extern u8 lbl_8026D568[];
    s32 x;
    s32 y;
    u32 *tbl;
    u32 *tbl2, *tbl3, *tbl4, *tbl5;
    f32 f31;
    f32 f30;
    f32 f29;
    HudColor c11, c01, c12, c02, c13, c03, c14, c04, c15, c05;
    
    u32 bus, rate, ticks;
    char buf[0x40];
    s32 i;

    x = arg0;
    y = arg1;
    fn_8000A258();
    fn_80009D74((f32)x, (f32)(y + 0x28), lbl_803698FC, lbl_80369900);
    fn_8000A174(0, 0x10);
    fn_8000A248();
    fn_80007898(4);
    fn_80007790(lbl_803698FC, lbl_8036996C, lbl_803699D0, lbl_8036996C);
    fn_80007884();
    fn_80007898(4);
    fn_80007790(lbl_803698FC, lbl_803698FC, lbl_803698FC, lbl_803699D4);
    fn_80007884();

    tbl = lbl_80312100;
    ticks = tbl[2] << 3;
    bus = *(u32 *)0x800000F8 >> 2;
    rate = bus / 125000u;
    c01 = *(HudColor *)&lbl_80369894;
    c11 = *(HudColor *)&lbl_80369890;
    f31 = lbl_803699D0 * ((f32)(ticks / rate) / lbl_803699D8);
    fn_80007898(3);
    fn_800077D8(lbl_803698FC, lbl_803698FC, f31, lbl_8036996C);
    fn_800075D8();
    { HudColor d=c01, c=c01, b=c11, a=c11;
    fn_800072B0((u32 *)&a, (u32 *)&b, (u32 *)&c, (u32 *)&d); }
    fn_80007884();

    bus = *(u32 *)0x800000F8 >> 2;
    rate = bus / 125000u;
    tbl2 = lbl_80312100;
    ticks = tbl2[3] << 3;
    f30 = lbl_803698FC + f31;
    c02 = *(HudColor *)&lbl_8036989C;
    c12 = *(HudColor *)&lbl_80369898;
    f31 = lbl_803699D0 * ((f32)(ticks / rate) / lbl_803699D8);
    fn_80007898(3);
    fn_800077D8(f30, lbl_803698FC, f31, lbl_8036996C);
    fn_800075D8();
    { HudColor d=c02, c=c02, b=c12, a=c12;
    fn_800072B0((u32 *)&a, (u32 *)&b, (u32 *)&c, (u32 *)&d); }
    fn_80007884();

    f30 = f30 + f31;
    ticks = tbl[4] << 3;
    bus = *(u32 *)0x800000F8 >> 2;
    rate = bus / 125000u;
    c03 = *(HudColor *)&lbl_803698A4;
    c13 = *(HudColor *)&lbl_803698A0;
    f31 = lbl_803699D0 * ((f32)(ticks / rate) / lbl_803699D8);
    fn_80007898(3);
    fn_800077D8(f30, lbl_803698FC, f31, lbl_8036996C);
    fn_800075D8();
    { HudColor d=c03, c=c03, b=c13, a=c13;
    fn_800072B0((u32 *)&a, (u32 *)&b, (u32 *)&c, (u32 *)&d); }
    fn_80007884();

    f29 = f30 + f31;
    bus = *(u32 *)0x800000F8 >> 2;
    rate = bus / 125000u;
    tbl3 = lbl_80312100;
    ticks = tbl3[7] << 3;
    c04 = *(HudColor *)&lbl_803698AC;
    c14 = *(HudColor *)&lbl_803698A8;
    f31 = lbl_803699D0 * ((f32)(ticks / rate) / lbl_803699D8);
    fn_80007898(3);
    fn_800077D8(f29, lbl_803698FC, f31, lbl_8036996C);
    fn_800075D8();
    { HudColor d=c04, c=c04, b=c14, a=c14;
    fn_800072B0((u32 *)&a, (u32 *)&b, (u32 *)&c, (u32 *)&d); }
    fn_80007884();

    bus = *(u32 *)0x800000F8 >> 2;
    rate = bus / 125000u;
    tbl4 = lbl_80312100;
    ticks = tbl4[1] << 3;
    c05 = *(HudColor *)&lbl_803698B4;
    c15 = *(HudColor *)&lbl_803698B0;
    f30 = lbl_803699D0 * ((f32)(ticks / rate) / lbl_803699D8);
    fn_80007898(3);
    fn_800077D8(f29 + f31, lbl_803698FC, f30, lbl_8036996C);
    fn_800075D8();
    { HudColor d=c05, c=c05, b=c15, a=c15;
    fn_800072B0((u32 *)&a, (u32 *)&b, (u32 *)&c, (u32 *)&d); }
    fn_80007884();

    fn_80007898(1);
    bus = *(u32 *)0x800000F8 >> 2;
    rate = bus / 125000u;
    tbl5 = lbl_80312100;
    ticks = tbl5[6] << 3;
    fn_800077D8(lbl_803698FC, lbl_8036996C,
                lbl_803699D0 * ((f32)(ticks / rate) / lbl_803699D8),
                lbl_803699DC);
    fn_800076AC(0xFF, 0xA0, 0xFF, 0xFF);
    fn_80007884();

    fn_8000A258();
    fn_80009D74((f32)x, (f32)y, lbl_803698FC, lbl_80369900);
    fn_8000A174(0, 0x23);
    fn_8000A248();

    fn_80007898(0xA);
    fn_80007858(lbl_803698FC, lbl_803698FC);
    ticks = tbl[2] << 3;
    bus = *(u32 *)0x800000F8 >> 2;
    rate = bus / 125000u;
    {
        u32 qq = ticks / rate;
        sprintf(buf, lbl_8026D568 + 0x199,
                    (s32)(lbl_803698F8 * ((f32)qq / lbl_803699D8)),
                    (f32)qq / lbl_80369904);
    }
    fn_800076AC(0x80, 0xC8, 0xFF, 0xFF);
    fn_80007124(buf);
    fn_80007884();

    fn_80007898(0xA);
    fn_80007858(lbl_803698FC, lbl_8036996C);
    ticks = tbl[3] << 3;
    bus = *(u32 *)0x800000F8 >> 2;
    rate = bus / 125000u;
    {
        u32 qq = ticks / rate;
        sprintf(buf, lbl_8026D568 + 0x1AF,
                    (s32)(lbl_803698F8 * ((f32)qq / lbl_803699D8)),
                    (f32)qq / lbl_80369904);
    }
    fn_800076AC(0xA0, 0xFF, 0xA0, 0xFF);
    fn_80007124(buf);
    fn_80007884();

    if ((f32)tbl[7] > lbl_803699E0) {
        fn_80007898(0xA);
        fn_80007858(lbl_803698FC, lbl_803699E4);
        bus = *(u32 *)0x800000F8 >> 2;
        rate = bus / 125000u;
        tbl3 = lbl_80312100;
    ticks = tbl3[7] << 3;
        {
            u32 qq = ticks / rate;
            sprintf(buf, lbl_8026D568 + 0x1C5,
                        (s32)(lbl_803698F8 * ((f32)qq / lbl_803699D8)),
                        (f32)qq / lbl_80369904);
        }
        fn_800076AC(0xFF, 0xA0, 0xA0, 0xFF);
        fn_80007124(buf);
        fn_80007884();
    }

    fn_80007898(0xA);
    fn_80007858(lbl_803698FC, lbl_80369930);
    bus = *(u32 *)0x800000F8 >> 2;
    rate = bus / 125000u;
    tbl4 = lbl_80312100;
    ticks = tbl4[1] << 3;
    {
        u32 qq = ticks / rate;
        sprintf(buf, lbl_8026D568 + 0x1DB,
                    (s32)(lbl_803698F8 * ((f32)qq / lbl_803699D8)),
                    (f32)qq / lbl_80369904);
    }
    fn_800076AC(0xFF, 0xFF, 0x80, 0xFF);
    fn_80007124(buf);
    fn_80007884();

    fn_80007898(0xA);
    fn_80007858(lbl_803698FC, lbl_80369970);
    ticks = tbl[5] << 3;
    bus = *(u32 *)0x800000F8 >> 2;
    rate = bus / 125000u;
    {
        u32 qq = ticks / rate;
        sprintf(buf, lbl_8026D568 + 0x1F1,
                    (s32)(lbl_803698F8 * ((f32)qq / lbl_803699D8)),
                    (f32)qq / lbl_80369904);
    }
    fn_80007124(buf);
    fn_80007884();

    fn_80007898(0xA);
    fn_80007858(lbl_803698FC, lbl_80369968);
    bus = *(u32 *)0x800000F8 >> 2;
    rate = bus / 125000u;
    tbl5 = lbl_80312100;
    ticks = tbl5[6] << 3;
    {
        u32 qq = ticks / rate;
        sprintf(buf, lbl_8026D568 + 0x207,
                    (s32)(lbl_803698F8 * ((f32)qq / lbl_803699D8)),
                    (f32)qq / lbl_80369904);
    }
    fn_800076AC(0xFF, 0xB4, 0xFF, 0xFF);
    fn_80007124(buf);
    fn_80007884();

    tbl = lbl_80312100;
    for (i = 0; i < 8; i++) {
        if (*(u32 *)((u8 *)tbl + 0x24 + i * 4) != 0) {
            fn_8000A258();
            fn_80009D74((f32)x, (f32)y, lbl_803698FC, lbl_80369900);
            fn_8000A248();
            fn_80007898(0xA);
            fn_80007858(lbl_803698FC, (f32)(-0xC - i * 8));
            bus = *(u32 *)0x800000F8 >> 2;
            rate = bus / 125000u;
            ticks = *(u32 *)((u8 *)tbl + 0x24 + i * 4) << 3;
            { u32 qq = ticks / rate;
            sprintf(buf, lbl_8026D568 + 0x21D, i,
                    (s32)(lbl_803698F8 * ((f32)qq / lbl_803699D8)),
                    (f32)qq / lbl_80369904); }
            fn_80007124(buf);
            fn_80007884();
        }
    }
    for (i = 0; i < 4; i++) {
        if (*(u32 *)((u8 *)tbl + 0x64 + i * 4) != 0) {
            fn_8000A258();
            fn_80009D74((f32)x, (f32)y, lbl_803698FC, lbl_80369900);
            fn_8000A248();
            fn_80007898(0xA);
            fn_80007858(lbl_803698FC, (f32)(-0xC - i * 8));
            sprintf(buf, lbl_8026D568 + 0x234, i,
                        *(u32 *)((u8 *)tbl + 0x64 + i * 4));
            fn_80007124(buf);
            fn_80007884();
        }
    }
}
#pragma pop
#pragma use_lmw_stmw reset
void fn_8009E574(void);


void fn_8009E588(void);


void fn_8009E5B4(void);


void fn_8009E5F8(void);


void fn_8009E638(void);


void fn_8009E64C(void);


void fn_8009E688(void);


void fn_8009E6B4(void);


void fn_8009E6F0(void);


void fn_8009E71C(void);


void fn_8009E774(void);


void fn_8009E7A0(void);


void fn_8009E7DC(void);


void fn_8009E808(void);


void fn_8009E844(void);


void fn_8009E870(void);


void fn_8009E9A0(void);


void fn_8009E9D0(void);
