#include <dolphin/mtx.h>

/* fn_8006720C: recomputes the direction of the 8 lights from their angles
   (x28 around Z, -x24 around Y, scaled by lbl_80369248, degrees to radians)
   applied to the base direction lbl_8026B75C, optionally transformed by m. */

/* light table entry, stride 0x2C (see fn_80066F64 / fn_80067058) */
typedef struct LightEntry {
    u8 color0[4];   /* 0x00 */
    u8 color[4];    /* 0x04 */
    Vec pos;        /* 0x08 */
    Vec dir;        /* 0x14 */
    f32 refDist;    /* 0x20 */
    f32 unk24;      /* 0x24 */
    f32 unk28;      /* 0x28 */
} LightEntry;

extern Vec lbl_8026B75C;
extern LightEntry *lbl_80366DDC;
extern const f32 lbl_80369248;

void fn_8006720C(MtxPtr m) {
    Mtx ry;
    Mtx rz;
    Mtx rot;
    Vec base;
    LightEntry *light;
    s32 i;

    if ((light = lbl_80366DDC) != NULL) {
        for (i = 0; i < 8; i++, light++) {
            base = lbl_8026B75C;
            PSMTXRotRad(rz, 'Z', lbl_80369248 * light->unk28);
            PSMTXRotRad(ry, 'Y', lbl_80369248 * -light->unk24);
            PSMTXConcat(ry, rz, rot);
            if (m != NULL) {
                PSMTXConcat(m, rot, rot);
            }
            PSMTXMultVec(rot, &base, &light->dir);
        }
    }
}
