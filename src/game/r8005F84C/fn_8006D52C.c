#include "m2c_prelude.h"
#ifdef TARGET_PC
#include "r8005F84C/skin_pc.h"
#endif



/* Set GQR6 (vertex data format for fn_8006D54C / fn_8006D66C): the same type and scale
   for loads and stores. type = (scale << 8) | quantization type. */
#ifdef TARGET_PC
u32 skinPcGqr6;
u32 skinPcGqr7;
f32 skinPcMtx[3][4];

void fn_8006D52C(u32 type) {
    skinPcGqr6 = (type << 16) + type;
}
#else
asm void fn_8006D52C(register u32 type) {
    nofralloc
    slwi r4, r3, 16
    add r4, r4, r3
    mtspr 0x396, r4
    blr
}
#endif

/* Set GQR7 (blend weight format for fn_8006D828), like fn_8006D52C. */
#ifdef TARGET_PC
void fn_8006D53C(u32 type) {
    skinPcGqr7 = (type << 16) + type;
}
#else
asm void fn_8006D53C(register u32 type) {
    nofralloc
    slwi r4, r3, 16
    add r4, r4, r3
    mtspr 0x397, r4
    blr
}
#endif
