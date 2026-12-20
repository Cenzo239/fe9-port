#include "m2c_prelude.h"

u8 *fn_8000E0E4(u8 *);
extern u8 lbl_80268128[0x1a0];

u8 *fn_80017570(u32 arg0) {
    u32 var_r3;

    var_r3 = arg0;
    switch (var_r3) {
    case 0:
        var_r3 = (u32) (lbl_80268128 + 0xE8);
        break;
    case 1:
        var_r3 = (u32) (lbl_80268128 + 0xEE);
        break;
    case 2:
        var_r3 = (u32) (lbl_80268128 + 0xF5);
        break;
    case 3:
        var_r3 = (u32) (lbl_80268128 + 0xFD);
        break;
    case 4:
        var_r3 = (u32) (lbl_80268128 + 0x105);
        break;
    case 5:
        var_r3 = (u32) (lbl_80268128 + 0x10E);
        break;
    case 6:
        var_r3 = (u32) (lbl_80268128 + 0x116);
        break;
    case 7:
        var_r3 = (u32) (lbl_80268128 + 0x11D);
        break;
    case 8:
        var_r3 = (u32) (lbl_80268128 + 0x125);
        break;
    case 9:
        var_r3 = (u32) (lbl_80268128 + 0x12E);
        break;
    case 10:
        var_r3 = (u32) (lbl_80268128 + 0x135);
        break;
    case 11:
        var_r3 = (u32) (lbl_80268128 + 0x13B);
        break;
    case 12:
        var_r3 = (u32) (lbl_80268128 + 0x141);
        break;
    case 13:
        var_r3 = (u32) (lbl_80268128 + 0x148);
        break;
    case 14:
        var_r3 = (u32) (lbl_80268128 + 0x14F);
        break;
    case 15:
        var_r3 = (u32) (lbl_80268128 + 0x158);
        break;
    case 16:
        var_r3 = (u32) (lbl_80268128 + 0x15F);
        break;
    case 17:
        var_r3 = (u32) (lbl_80268128 + 0x166);
        break;
    case 18:
        var_r3 = (u32) (lbl_80268128 + 0x16D);
        break;
    case 19:
        var_r3 = (u32) (lbl_80268128 + 0x175);
        break;
    case 20:
        var_r3 = (u32) (lbl_80268128 + 0x17D);
        break;
    case 21:
        var_r3 = (u32) (lbl_80268128 + 0x186);
        break;
    case 22:
        var_r3 = (u32) (lbl_80268128 + 0x18D);
        break;
    case 23:
        var_r3 = (u32) (lbl_80268128 + 0x195);
        break;
    }
    return fn_8000E0E4((u8 *) var_r3);
}
