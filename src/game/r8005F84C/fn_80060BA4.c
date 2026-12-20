#include <dolphin/mtx.h>

#pragma use_lmw_stmw on
/* fn_80060BA4 (GActor.c): returns the X-axis scale of bone `bone` of an actor:
 * builds the actor's local matrix from its scale, rotation (in the order given
 * by rotOrder, 1..6 = XYZ, YZX, ZXY, XZY, YXZ, ZYX; 7: the stored matrix;
 * 8: quaternion) and translation, concatenates the inherited bone matrix
 * (first `mtx` found up the parent chain), drops the translation and returns
 * the length of the transformed X unit vector. Rewritten from the asm in
 * round 34.
 *
 * Original bugs kept: case 8 calls C_QUATMtx(&actor->trans, rotM), which
 * converts the (uninitialised) matrix into a quaternion written over the
 * actor's translation, instead of building rotM from the quaternion
 * (QUATMtx's arguments are quaternion-out, matrix-in); the default case
 * panics and then concatenates uninitialised rotation matrices. The second
 * parent walk (first non-null 0x40 field) has an unused result. */

typedef struct GActor GActor;
struct GActor {
    u8 pad0[4];
    GActor *parent;     /* 0x04 */
    u8 pad8[4];
    u32 rotOrder;       /* 0x0C */
    Vec trans;          /* 0x10 (quaternion / matrix for orders 8 / 7) */
    Vec rot;            /* 0x1C */
    Vec scale;          /* 0x28 */
    u8 pad34[0xc];
    void *model;        /* 0x40 */
    u8 pad44[0x1c];
    Mtx *mtx;           /* 0x60 */
};

void fn_8006DA64(const char *file, s32 line, const char *msg); /* OSPanic */
extern const f32 lbl_803691C4; /* degrees to radians */
extern const f32 lbl_803691C8; /* 0.0f */
extern const f32 lbl_803691D8; /* 1.0f */

/* string pool of this translation unit (other functions' strings as padding, see docs/MATCHING.md) */
#define S_0 "GUtil.h"
#define S_8 "GPoseGetMtx():\210\331\217\355\202\310\203^\203C\203v\202\305\202\267"
#define S_28 "GActor.c"
#define S_AB "\210\370\220\224\202\311NULL\202\360\216\363\202\257\216\346\202\350\202\334\202\265\202\275"
static void StringPool_8026B590(const char **p) {
    *p = S_0;
    *p = S_8;
    *p = "";
    *p = S_28;
    *p = "GActorCreate():\203\201\203\202\203\212\202\252\212m\225\333\202\305\202\253\202\334\202\271\202\361\202\305\202\265\202\275\000GActorBlendDelete():NULL\202\360\223n\202\263\202\352\202\334\202\265\202\275\000GActorBlendCreate():NULL\202\360\223n\202\263\202\352\202\334\202\265\202\275";
    *p = S_AB;
}

static inline Mtx *InheritedMtx(GActor *a) {
    while (a != NULL) {
        if (a->mtx != NULL) {
            return a->mtx;
        }
        a = a->parent;
    }
    return NULL;
}

static inline void *InheritedModel(GActor *a) {
    while (a != NULL) {
        if (a->model != NULL) {
            return a->model;
        }
        a = a->parent;
    }
    return NULL;
}

f32 fn_80060BA4(GActor *actor, s32 bone) {
    Mtx m;
    Mtx rot2;
    Mtx rot1;
    Mtx rot0;
    Mtx transM;
    Mtx scaleM;
    Vec v;
    Mtx *bones;

    if (actor == NULL) {
        fn_8006DA64(S_28, 0x102, S_AB);
    }
    bones = InheritedMtx(actor);
    InheritedModel(actor);
    switch (actor->rotOrder) {
    case 1:
        PSMTXRotRad(rot0, 'X', lbl_803691C4 * actor->rot.x);
        PSMTXRotRad(rot1, 'Y', lbl_803691C4 * actor->rot.y);
        PSMTXRotRad(rot2, 'Z', lbl_803691C4 * actor->rot.z);
        goto compose;
    case 2:
        PSMTXRotRad(rot0, 'Y', lbl_803691C4 * actor->rot.y);
        PSMTXRotRad(rot1, 'Z', lbl_803691C4 * actor->rot.z);
        PSMTXRotRad(rot2, 'X', lbl_803691C4 * actor->rot.x);
        goto compose;
    case 3:
        PSMTXRotRad(rot0, 'Z', lbl_803691C4 * actor->rot.z);
        PSMTXRotRad(rot1, 'X', lbl_803691C4 * actor->rot.x);
        PSMTXRotRad(rot2, 'Y', lbl_803691C4 * actor->rot.y);
        goto compose;
    case 4:
        PSMTXRotRad(rot0, 'X', lbl_803691C4 * actor->rot.x);
        PSMTXRotRad(rot1, 'Z', lbl_803691C4 * actor->rot.z);
        PSMTXRotRad(rot2, 'Y', lbl_803691C4 * actor->rot.y);
        goto compose;
    case 5:
        PSMTXRotRad(rot0, 'Y', lbl_803691C4 * actor->rot.y);
        PSMTXRotRad(rot1, 'X', lbl_803691C4 * actor->rot.x);
        PSMTXRotRad(rot2, 'Z', lbl_803691C4 * actor->rot.z);
        goto compose;
    case 6:
        PSMTXRotRad(rot0, 'Z', lbl_803691C4 * actor->rot.z);
        PSMTXRotRad(rot1, 'Y', lbl_803691C4 * actor->rot.y);
        PSMTXRotRad(rot2, 'X', lbl_803691C4 * actor->rot.x);
        goto compose;
    case 8:
        PSMTXScale(scaleM, actor->scale.x, actor->scale.y, actor->scale.z);
        PSMTXTrans(transM, actor->trans.x, actor->trans.y, actor->trans.z);
        C_QUATMtx((Quaternion *)&actor->trans, rot0);
        PSMTXConcat(rot0, scaleM, m);
        PSMTXConcat(rot0, m, m);
        PSMTXConcat(transM, m, m);
        break;
    case 7:
        PSMTXCopy(*(Mtx *)&actor->trans, m);
        break;
    default:
        fn_8006DA64(S_0, 0xB8, S_8);
    compose:
        PSMTXScale(scaleM, actor->scale.x, actor->scale.y, actor->scale.z);
        PSMTXTrans(transM, actor->trans.x, actor->trans.y, actor->trans.z);
        PSMTXConcat(rot0, scaleM, m);
        PSMTXConcat(rot1, m, m);
        PSMTXConcat(rot2, m, m);
        PSMTXConcat(transM, m, m);
        break;
    }
    PSMTXConcat(m, bones[bone], m);
    m[0][3] = lbl_803691C8;
    m[1][3] = lbl_803691C8;
    m[2][3] = lbl_803691C8;
    v.x = lbl_803691D8;
    v.y = lbl_803691C8;
    v.z = lbl_803691C8;
    PSMTXMultVec(m, &v, &v);
    return PSVECMag(&v);
}
#pragma use_lmw_stmw reset
