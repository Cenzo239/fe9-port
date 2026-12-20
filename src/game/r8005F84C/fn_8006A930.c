#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* wip draft (round 32 rewrite on the fn_8006B39C model: real prototypes, struct views, real locals, GUtil.h GPoseGetMtx
   and the billboard helpers as inlines): fn_8006A930 (GShape.c).
   Loads one position/normal matrix per shape of a list (at most 10): pose matrix times the shape's bone matrix with the
   shape's billboard mode applied; shapes sharing a bone index reuse the already loaded slot.
   Not built; EXACT with cflags_game (slot/loaded accessed by index n, which the compiler strength-reduces). */

typedef f32 Mtx[3][4];
typedef struct Vec { f32 x, y, z; } Vec;

/* Pose of an actor: type selects the euler order (1-6), a ready matrix (7) or a quaternion (8). */
typedef struct GPose {
    u32 type;
    union {
        struct {
            Vec trans;
            Vec rot;    /* degrees */
            Vec scale;
        } srt;          /* types 1-6 (and 8: scale, translation) */
        Mtx mtx;        /* type 7 */
        f32 quat[4];    /* type 8 */
    } u;
} GPose;

typedef struct GPoseActor {
    u8 pad0[0xC];
    GPose pose;     /* 0x0C */
} GPoseActor;

typedef struct GSkel {
    u8 pad0[0x8];
    s32 numBones;   /* 0x08 */
    void *bones;    /* 0x0C */
} GSkel;

typedef struct GShape {
    u8 pad0[0x4];
    struct GShape *next;    /* 0x04 */
    u16 drawFlags;          /* 0x08: bit 0 = no billboard */
    u8 padA[0x2];
    s16 mtxIdx;             /* 0x0C: bone matrix index */
    s16 mtxSlot;            /* 0x0E: GX matrix slot loaded for it */
    u32 flags;              /* 0x10: bit 0 = skip; billboard mode in the top 3 bits */
} GShape;

typedef struct GCamera {
    u8 pad0[0xD4];
    Vec eye;        /* 0xD4 */
    Vec target;     /* 0xE0 */
} GCamera;

void C_QUATMtx(f32 *q, Mtx m);
void GXLoadNrmMtxImm(Mtx m, u32 id);
void GXLoadPosMtxImm(Mtx m, u32 id);
void PSMTXConcat(Mtx a, Mtx b, Mtx ab);
void PSMTXCopy(Mtx src, Mtx dst);
void PSMTXIdentity(Mtx m);
u32 PSMTXInvXpose(Mtx src, Mtx dst);
void PSMTXMultVec(Mtx m, Vec *src, Vec *dst);
void PSMTXRotAxisRad(Mtx m, Vec *axis, f32 rad);
void PSMTXRotRad(Mtx m, s32 axis, f32 rad);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXTranspose(Mtx src, Mtx dst);
void PSVECCrossProduct(Vec *a, Vec *b, Vec *axb);
f32 PSVECDotProduct(Vec *a, Vec *b);
void PSVECNormalize(Vec *src, Vec *dst);
void PSVECSubtract(Vec *a, Vec *b, Vec *a_b);
f64 atan(f64 x);
GSkel *fn_80060690(GPoseActor *actor);
Mtx *fn_80067FDC(void);
GCamera *fn_80068548(void);
void fn_8006DA64(char *file, s32 line, char *msg);
f64 fn_80238788(f64 x); /* acos */
extern s16 lbl_80285F40[];

/* GUtil.h GPoseGetMtx: scale, euler rotation (degrees, six axis orders) and translation, or a matrix / quaternion. */
static inline void GPoseGetMtx(GPose *pose, Mtx m) {
    Mtx scale;
    Mtx trans;
    Mtx rot0;
    Mtx rot1;
    Mtx rot2;

    switch (pose->type) {
    case 1:
        PSMTXRotRad(rot0, 'X', 0.017453292f * pose->u.srt.rot.x);
        PSMTXRotRad(rot1, 'Y', 0.017453292f * pose->u.srt.rot.y);
        PSMTXRotRad(rot2, 'Z', 0.017453292f * pose->u.srt.rot.z);
        break;
    case 2:
        PSMTXRotRad(rot0, 'Y', 0.017453292f * pose->u.srt.rot.y);
        PSMTXRotRad(rot1, 'Z', 0.017453292f * pose->u.srt.rot.z);
        PSMTXRotRad(rot2, 'X', 0.017453292f * pose->u.srt.rot.x);
        break;
    case 3:
        PSMTXRotRad(rot0, 'Z', 0.017453292f * pose->u.srt.rot.z);
        PSMTXRotRad(rot1, 'X', 0.017453292f * pose->u.srt.rot.x);
        PSMTXRotRad(rot2, 'Y', 0.017453292f * pose->u.srt.rot.y);
        break;
    case 4:
        PSMTXRotRad(rot0, 'X', 0.017453292f * pose->u.srt.rot.x);
        PSMTXRotRad(rot1, 'Z', 0.017453292f * pose->u.srt.rot.z);
        PSMTXRotRad(rot2, 'Y', 0.017453292f * pose->u.srt.rot.y);
        break;
    case 5:
        PSMTXRotRad(rot0, 'Y', 0.017453292f * pose->u.srt.rot.y);
        PSMTXRotRad(rot1, 'X', 0.017453292f * pose->u.srt.rot.x);
        PSMTXRotRad(rot2, 'Z', 0.017453292f * pose->u.srt.rot.z);
        break;
    case 6:
        PSMTXRotRad(rot0, 'Z', 0.017453292f * pose->u.srt.rot.z);
        PSMTXRotRad(rot1, 'Y', 0.017453292f * pose->u.srt.rot.y);
        PSMTXRotRad(rot2, 'X', 0.017453292f * pose->u.srt.rot.x);
        break;
    case 8:
        PSMTXScale(scale, pose->u.srt.scale.x, pose->u.srt.scale.y, pose->u.srt.scale.z);
        PSMTXTrans(trans, pose->u.srt.trans.x, pose->u.srt.trans.y, pose->u.srt.trans.z);
        /* odd but real: C_QUATMtx(q, m) converts the (uninitialised) rot0 into a quaternion written over the
           pose at 0x10, and rot0 is then concatenated twice */
        C_QUATMtx(pose->u.quat, rot0);
        PSMTXConcat(rot0, scale, m);
        PSMTXConcat(rot0, m, m);
        PSMTXConcat(trans, m, m);
        return;
    case 7:
        PSMTXCopy(pose->u.mtx, m);
        return;
    default:
        fn_8006DA64("GUtil.h", 0xB8, "GPoseGetMtx():\x88\xd9\x8f\xed\x82\xc8\x83^\x83" "C\x83v\x82\xc5\x82\xb7"); /* "invalid type" */
        break;
    }
    PSMTXScale(scale, pose->u.srt.scale.x, pose->u.srt.scale.y, pose->u.srt.scale.z);
    PSMTXTrans(trans, pose->u.srt.trans.x, pose->u.srt.trans.y, pose->u.srt.trans.z);
    PSMTXConcat(rot0, scale, m);
    PSMTXConcat(rot1, m, m);
    PSMTXConcat(rot2, m, m);
    PSMTXConcat(trans, m, m);
}

typedef struct BillboardVecs {
    Vec dir;
    Vec ref;
    Vec scale;
} BillboardVecs;

/* Scale part of a pose matrix for the scaled billboards: the matrix's scale measured along the diagonal,
   rotated back so that (1,1,1)/sqrt(3) stays fixed. */
static inline void GetBillboardScale(Mtx pose, Mtx out) {
    Mtx m;
    Mtx rot;
    Vec axis;
    Vec dir = { 1.0f, 1.0f, 1.0f };
    Vec ref = { 0.57735026f, 0.57735026f, 0.57735026f };
    Vec scl = { 1.0f, 1.0f, 1.0f };
    f32 d;
    f32 angle;

    PSMTXCopy(pose, m);
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    PSMTXMultVec(m, &dir, &dir);
    if (0.0f == dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y)) {
        PSMTXScale(out, 0.0f, 0.0f, 0.0f);
    } else {
        PSVECNormalize(&dir, &dir);
        d = PSVECDotProduct(&dir, &ref);
        if (1.0f == d) {
            PSMTXIdentity(rot);
        } else if (-1.0f == d) {
            PSMTXScale(rot, -1.0f, -1.0f, -1.0f);
        } else {
            angle = fn_80238788(d);
            PSVECCrossProduct(&dir, &ref, &axis);
            PSMTXRotAxisRad(rot, &axis, angle);
        }
        PSMTXMultVec(m, &scl, &scl);
        PSMTXMultVec(rot, &scl, &scl);
        PSMTXScale(out, scl.x, scl.y, scl.z);
    }
}

/* billboard mode 1: scaled billboard facing the view */
static inline void BillboardScaled(Mtx pose, Mtx bone, Mtx out) {
    Mtx view;
    Mtx scale;
    Mtx trans;
    Mtx rot;

    GetBillboardScale(pose, scale);
    PSMTXConcat(pose, bone, out);
    PSMTXTrans(trans, out[0][3], out[1][3], out[2][3]);
    PSMTXCopy(bone, rot);
    rot[0][3] = 0.0f;
    rot[1][3] = 0.0f;
    rot[2][3] = 0.0f;
    PSMTXTranspose(*fn_80067FDC(), view);
    PSMTXConcat(scale, rot, out);
    PSMTXConcat(view, out, out);
    PSMTXConcat(trans, out, out);
}

/* billboard mode 2: rotation about the pose's Y axis towards the camera */
static inline void BillboardYLocal(Mtx pose, Mtx bone, Mtx out) {
    Mtx tmp;
    Mtx trans;
    Mtx rotY;
    Mtx rot;
    Mtx poseRot;
    Vec dir;
    GCamera *cam;
    f32 a;

    PSMTXConcat(pose, bone, tmp);
    PSMTXTrans(trans, tmp[0][3], tmp[1][3], tmp[2][3]);
    PSMTXCopy(bone, rot);
    PSMTXCopy(pose, poseRot);
    rot[0][3] = 0.0f;
    rot[1][3] = 0.0f;
    rot[2][3] = 0.0f;
    poseRot[0][3] = 0.0f;
    poseRot[1][3] = 0.0f;
    poseRot[2][3] = 0.0f;
    cam = fn_80068548();
    PSVECSubtract(&cam->target, &cam->eye, &dir);
    PSMTXTranspose(pose, tmp);
    PSMTXMultVec(tmp, &dir, &dir);
    if (0.0f == dir.x) {
        PSMTXIdentity(rotY);
    } else {
        a = atan(dir.z / dir.x);
        PSMTXRotRad(rotY, 'Y', dir.x < 0.0f ? 1.570795f - a : -a - 1.570795f);
    }
    PSMTXConcat(rotY, rot, tmp);
    PSMTXConcat(poseRot, tmp, tmp);
    PSMTXConcat(trans, tmp, out);
}

/* billboard mode 3: scaled billboard facing the view, bone matrix kept */
static inline void BillboardScaledUnrotated(Mtx pose, Mtx bone, Mtx out) {
    Mtx view;
    Mtx scale;
    Mtx trans;

    GetBillboardScale(pose, scale);
    PSMTXTrans(trans, pose[0][3], pose[1][3], pose[2][3]);
    PSMTXTranspose(*fn_80067FDC(), view);
    PSMTXConcat(scale, bone, out);
    PSMTXConcat(view, out, out);
    PSMTXConcat(trans, out, out);
}

/* billboard mode 4: rotation about Y towards the camera, applied before the pose rotation */
static inline void BillboardY(Mtx pose, Mtx bone, Mtx out) {
    Mtx tmp;
    Mtx trans;
    Mtx rotY;
    Mtx poseRot;
    Vec dir;
    GCamera *cam;
    f32 angle;
    f32 a;

    PSMTXTrans(trans, pose[0][3], pose[1][3], pose[2][3]);
    PSMTXCopy(pose, poseRot);
    poseRot[0][3] = 0.0f;
    poseRot[1][3] = 0.0f;
    poseRot[2][3] = 0.0f;
    cam = fn_80068548();
    PSVECSubtract(&cam->target, &cam->eye, &dir);
    PSMTXTranspose(pose, tmp);
    PSMTXMultVec(tmp, &dir, &dir);
    angle = 0.0f;
    if (angle != dir.x) {
        a = atan(dir.z / dir.x);
        angle = dir.x < 0.0f ? 1.570795f - a : -a - 1.570795f;
    }
    PSMTXRotRad(rotY, 'Y', angle);
    PSMTXConcat(rotY, bone, out);
    PSMTXConcat(poseRot, out, out);
    PSMTXConcat(trans, out, out);
}

void fn_8006A930(GShape *shape, GPoseActor *actor, Mtx *mtxs) {
    Mtx out;
    s16 loaded[10];
    s16 idx;
    s32 n;
    s32 i;

#if TARGET_PC
    /* the callers (text_800690D4 & co.: `void fn_8006A930(void *, void *, s32 work)`) pass the
       matrix palette as an s32 game address: the upper half of the register is undefined, so take
       the low 32 bits and widen them once (also saves a fault rebase per matrix element) */
    mtxs = (Mtx *)fe9_i2p((u32)(uintptr_t)mtxs);
#endif
    fn_80060690(actor); /* result unused */
    for (i = 0; i < 10; i++) {
        loaded[i] = -1;
    }
    n = 0;
    for (; shape != NULL && n < 10; shape = shape->next) {
        if (shape->flags & 1) {
            continue;
        }
        idx = shape->mtxIdx;
        for (i = 0; i < n; i++) {
            if (idx == loaded[i]) {
                shape->mtxSlot = lbl_80285F40[i];
                goto next;
            }
        }
        GPoseGetMtx(&actor->pose, out);
        if (!(shape->drawFlags & 1)) {
            switch ((s32)(shape->flags & 0xE0000000)) {
            case 0x20000000:
                BillboardScaled(out, mtxs[shape->mtxIdx], out);
                break;
            case 0x40000000:
                BillboardYLocal(out, mtxs[shape->mtxIdx], out);
                break;
            case 0x60000000:
                BillboardScaledUnrotated(out, mtxs[shape->mtxIdx], out);
                break;
            case (s32)0x80000000:
                BillboardY(out, mtxs[shape->mtxIdx], out);
                break;
            default:
                PSMTXConcat(out, mtxs[shape->mtxIdx], out);
                break;
            }
        }
        PSMTXConcat(*fn_80067FDC(), out, out);
        GXLoadPosMtxImm(out, lbl_80285F40[n]);
        PSMTXInvXpose(out, out);
        GXLoadNrmMtxImm(out, lbl_80285F40[n]);
        shape->mtxSlot = lbl_80285F40[n];
        loaded[n] = idx;
        n++;
    next:;
    }
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw reset
