// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

void fn_8014E350(void) {
 extern u8 lbl_802845E8[],lbl_802939A4[],lbl_80293958[],lbl_8029390C[],lbl_80293780[],lbl_80293890[];
 extern void *lbl_80367B88,*lbl_80367B8C,*lbl_80367B90;
 extern void *lbl_80367B94[2];
 lbl_80367B94[1]=lbl_802845E8;
 lbl_80367B88=lbl_802939A4;
 lbl_80367B8C=lbl_80293958;
 lbl_80367B90=lbl_8029390C;
 lbl_80367B94[0]=lbl_80293780;
 lbl_80367B94[1]=lbl_80293890;
}

void fn_8014E350(void);
__declspec(section ".ctors") static void (*const sCtor_8014E350)(void) = fn_8014E350;
