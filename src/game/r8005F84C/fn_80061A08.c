#include "m2c_prelude.h"

#pragma use_lmw_stmw on
/* wip draft (round 32 rewrite: real prototypes, struct views, real locals, GUtil.h MTXRotDegOrder and SDK fast-cast inlines): fn_80061A08 (GAnim.c).
   Evaluates the actor's animation into each bone's transform; with a blend chain (actor->next) the keys of all chained
   animations are merged by bone index and the transforms blended by each actor's weight (rotation through quaternions).
   Not built; compiles with cflags_game but does not match (8/966 words, right size and frame; only register colouring left).
   Round 32 finisher: the single-animation frame in its own block-scoped local (f26 as in the original). Round 32 B18 (98 -> 17):
   the blend-source setup as an inline returning n (gives the `mr` count zero and actor r16), NextBlendBone's second loop
   indexing `s = &src[i]`, block-scoped i/bone/flags in the single path, MTXRotDegOrder/QUATRotDegOrder taking the order
   before the angles (the original loads the angles first), and a declaration order from a permuter.
   Round 32 B22 (17 -> 8): the descending blend loop has its own index `k` (srcs then gets r19, k r23) and a new
   permuted declaration order. Left: the single path key/i pair (orig key r17, i r22). B25 tried without effect:
   key block-scoped (any position, worse), key set through an inline pointer out-param, key++ in the body / in the
   call args, while/do loops, the loop on j/k/n, if/else instead of the early return, 200-step decl hill-climb. */

typedef f32 Mtx[3][4];
typedef struct Quaternion { f32 x, y, z, w; } Quaternion;

/* GQR5 is s16 with scale 0 here (OSInitFastCast); fn_80063614 changes it, so the blend loop sets it again. */
static inline void SetGQR5(register u32 v) {
#ifdef __MWERKS__
    asm { mtspr 0x395, v }
#elif TARGET_PC
    fe9_gqr[5] = v;   /* fe9/gekko.h: the host GQR file */
#endif
}

/* OSFastCast.h __OSf32tos16: psq_st through GQR5 and lha back. */
static inline s16 F32ToS16(register f32 inF) {
    register s16 out;
    u32 tmp;
    register u32 *tmpPtr = &tmp;
#ifdef __MWERKS__
    asm {
        psq_st inF, 0(tmpPtr), 0x1, 5
        lha out, 0(tmpPtr)
    }
#elif TARGET_PC
    /* was a no-op: the frame handed to fn_80063614 was stack garbage (map cursor corners stuck at their rest pose) */
    fe9_psq_st(tmpPtr, inF, 5);
    out = *(s16 *)tmpPtr;
#endif
    return out;
}

/* One animation key: bone index and channel flags (0x10 bytes). */
typedef struct GAnimKey {
    s32 bone;
    u32 flags;
    u8 pad8[8];
} GAnimKey;

typedef struct GAnim {
    u8 pad0[0xC];
    u32 flags;          /* 0x0C: 1 = euler rotation keys, 2 = quaternion keys */
    u8 pad10[0xC];
    s32 numKeys;        /* 0x1C */
    GAnimKey *keys;     /* 0x20 */
} GAnim;

/* Bone (0xF4 bytes): xf[] is the local transform as 43 floats (0 translate, 3 euler degrees, 6 scale, ..., 27 quaternion). */
typedef struct GBone {
    u8 pad0[0xC];
    u32 flags;          /* 0x0C */
    u8 pad10[0x30];
    f32 xf[43];         /* 0x40 */
    u16 padEC;
    u16 rotOrder;       /* 0xEE */
    u8 padF0[4];
} GBone;

typedef struct GSkel {
    u8 pad0[0xC];
    GBone *bones;       /* 0x0C */
} GSkel;

typedef struct GActor {
    u8 pad0[0x74];
    struct GActor *next;    /* 0x74: next actor of the blend chain */
    f32 weight;             /* 0x78 */
} GActor;

typedef struct BlendSrc {
    GActor *actor;
    GAnim *anim;
    GAnimKey *key;
    u8 count;
} BlendSrc;

void C_QUATMtx(Quaternion *q, Mtx m);
void C_QUATSlerp(Quaternion *p, Quaternion *q, Quaternion *r, f32 t);
void PSMTXConcat(Mtx a, Mtx b, Mtx ab);
void PSMTXIdentity(Mtx m);
void PSMTXQuat(Mtx m, Quaternion *q);
void PSMTXRotRad(Mtx m, s32 axis, f32 rad);
void fn_800062CC(void *dst, void *src, s32 n);
void fn_800062EC(void *dst, void *src, s32 n);
f32 fn_80060460(GActor *actor);
f32 fn_80060468(GActor *actor);
u8 *fn_8006049C(GActor *actor);
GAnim *fn_80060664(GActor *actor);
GSkel *fn_80060690(GActor *actor);
void fn_80062920(GBone *bone, u32 flags, f32 *xf, u8 *arg3, Mtx m, GAnim *anim);
void fn_80063614(GAnim *anim, GAnimKey *key, s16 frame, f32 *xf, f32 fframe);
void fn_8006DA64(char *file, s32 line, char *msg);

/* GUtil.h MTXRotDegOrder: euler angles in degrees, applied in one of six axis orders. */
static inline void MTXRotDegOrder(Mtx m, s32 order, f32 rx, f32 ry, f32 rz) {
    Mtx tmp;

    PSMTXIdentity(m);
    switch (order) {
    case 1:
        if (0.0f != rx) {
            PSMTXRotRad(m, 'X', 0.017453292f * rx);
        }
        if (0.0f != ry) {
            PSMTXRotRad(tmp, 'Y', 0.017453292f * ry);
            PSMTXConcat(tmp, m, m);
        }
        if (0.0f != rz) {
            PSMTXRotRad(tmp, 'Z', 0.017453292f * rz);
            PSMTXConcat(tmp, m, m);
        }
        break;
    case 2:
        if (0.0f != ry) {
            PSMTXRotRad(m, 'Y', 0.017453292f * ry);
        }
        if (0.0f != rz) {
            PSMTXRotRad(tmp, 'Z', 0.017453292f * rz);
            PSMTXConcat(tmp, m, m);
        }
        if (0.0f != rx) {
            PSMTXRotRad(tmp, 'X', 0.017453292f * rx);
            PSMTXConcat(tmp, m, m);
        }
        break;
    case 3:
        if (0.0f != rz) {
            PSMTXRotRad(m, 'Z', 0.017453292f * rz);
        }
        if (0.0f != rx) {
            PSMTXRotRad(tmp, 'X', 0.017453292f * rx);
            PSMTXConcat(tmp, m, m);
        }
        if (0.0f != ry) {
            PSMTXRotRad(tmp, 'Y', 0.017453292f * ry);
            PSMTXConcat(tmp, m, m);
        }
        break;
    case 4:
        if (0.0f != rx) {
            PSMTXRotRad(m, 'X', 0.017453292f * rx);
        }
        if (0.0f != rz) {
            PSMTXRotRad(tmp, 'Z', 0.017453292f * rz);
            PSMTXConcat(tmp, m, m);
        }
        if (0.0f != ry) {
            PSMTXRotRad(tmp, 'Y', 0.017453292f * ry);
            PSMTXConcat(tmp, m, m);
        }
        break;
    case 5:
        if (0.0f != ry) {
            PSMTXRotRad(m, 'Y', 0.017453292f * ry);
        }
        if (0.0f != rx) {
            PSMTXRotRad(tmp, 'X', 0.017453292f * rx);
            PSMTXConcat(tmp, m, m);
        }
        if (0.0f != rz) {
            PSMTXRotRad(tmp, 'Z', 0.017453292f * rz);
            PSMTXConcat(tmp, m, m);
        }
        break;
    case 6:
        if (0.0f != rz) {
            PSMTXRotRad(m, 'Z', 0.017453292f * rz);
        }
        if (0.0f != ry) {
            PSMTXRotRad(tmp, 'Y', 0.017453292f * ry);
            PSMTXConcat(tmp, m, m);
        }
        if (0.0f != rx) {
            PSMTXRotRad(tmp, 'X', 0.017453292f * rx);
            PSMTXConcat(tmp, m, m);
        }
        break;
    default:
        fn_8006DA64("GUtil.h", 0xED, "MTXRotDegOrder():\x88\xd9\x8f\xed\x82\xc8\x83^\x83" "C\x83v\x82\xc5\x82\xb7"); /* "invalid type" */
        break;
    }
}

static inline void QUATRotDegOrder(Quaternion *q, s32 order, f32 rx, f32 ry, f32 rz) {
    Mtx m;
    MTXRotDegOrder(m, order, rx, ry, rz);
    C_QUATMtx(q, m);
}

/* Next bone of a blend: the lowest bone index among the sources' current keys; takes those keys into cur[]
   (NULL for sources without a key for that bone) and advances them. -1 when every source is done. */
static inline s32 NextBlendBone(BlendSrc *src, s32 n, GAnimKey **cur) {
    BlendSrc *s;
    s32 i;
    s32 minBone = 10000;

    for (i = 0, s = src; i < n; i++, s++) {
        if (s->key != NULL && s->key->bone < minBone) {
            minBone = s->key->bone;
        }
    }
    if (minBone == 10000) {
        minBone = -1;
    } else {
        for (i = 0; i < n; i++) {
            s = &src[i];
            if (s->key == NULL || minBone != s->key->bone) {
                cur[i] = NULL;
            } else {
                cur[i] = s->key;
                s->key++;
                s->count++;
                if (s->count == s->anim->numKeys) {
                    s->key = NULL;
                }
            }
        }
    }
    return minBone;
}

static inline s32 InitBlendSrcs(BlendSrc *src, GActor *actor) {
    BlendSrc *s;
    GActor *a;
    s32 n = 0;
    for (a = actor, s = src; a != NULL; s++) {
        s->actor = a;
        s->anim = fn_80060664(a);
        n++;
        a = a->next;
        s->key = s->anim->keys;
        s->count = 0;
    }
    return n;
}

void fn_80061A08(GActor *actor) {
    s32 minBone;
    BlendSrc src[4];
    Mtx rotMtx;
    f32 frame;
    f32 xf[43];
    f32 weight;
    GAnimKey *cur[4];
    Quaternion q;
    f32 blend[43];
    s32 i;
    GAnimKey *key;
    Quaternion blendQ;
    BlendSrc *srcs;
    u32 rotFlag;
    s16 iframe;
    s32 k;
    GSkel *skel;
    s32 j;
    GAnim *anim;
    GBone *bone;
    u8 *arg3;
    s32 n;
    u32 flags;

    anim = fn_80060664(actor);
    skel = fn_80060690(actor);
    arg3 = fn_8006049C(actor);
    if (anim == NULL) {
        return;
    }
    M2C_InitFastCast();
#if TARGET_PC
    /* M2C_InitFastCast is a no-op on the host: GQR5 still held the scale fn_80063614 left (the
       last channel's shift), so the single-path frame saturated to 32767 and the animation sat on
       its last key (battle "Level Up!" text at its final 2x scale from the first frame) */
    fe9_fastcast_init();
#endif

    if (actor->next == NULL || 1.0f == actor->weight) {
        /* single animation: copy the animated channels of each key's bone and evaluate */
        GBone *bone;
        u32 flags;
        f32 frame1;
        GAnimKey *key;
        frame1 = fn_80060468(actor);
        iframe = F32ToS16(frame1);
        key = anim->keys;
        for (i = 0; i < anim->numKeys; i++, key++) {
            bone = &skel->bones[key->bone];
            flags = key->flags | bone->flags;
            if (flags & 8) {
                fn_800062CC(&xf[0], &bone->xf[0], 0xC);
                if (flags & 0x100) {
                    fn_800062CC(&xf[15], &bone->xf[15], 0xC);
                    if (flags & 0x400) {
                        fn_800062CC(&xf[21], &bone->xf[21], 0xC);
                    }
                }
            }
            if (flags & 0x20) {
                fn_800062CC(&xf[6], &bone->xf[6], 0xC);
            }
            if (flags & 0x10) {
                fn_800062CC(&xf[3], &bone->xf[3], 0xC);
                if (flags & 0x40) {
                    fn_800062CC(&xf[9], &bone->xf[9], 0xC);
                }
                if (flags & 0x800) {
                    fn_800062CC(&xf[24], &bone->xf[24], 0xC);
                }
                if (flags & 0x80) {
                    fn_800062CC(&xf[12], &bone->xf[12], 0xC);
                    if (flags & 0x200) {
                        fn_800062CC(&xf[18], &bone->xf[18], 0xC);
                    }
                }
                if (anim->flags & 2) {
                    fn_800062EC(&xf[27], &bone->xf[27], 0x10);
                }
            }
            fn_80063614(anim, key, iframe, xf, frame1);
            fn_80062920(bone, flags, xf, arg3, NULL, anim);
        }
        return;
    }

    /* blend chain: one source per chained actor */
    srcs = src;
    n = InitBlendSrcs(srcs, actor);
    if (n > 4) {
        fn_8006DA64("GAnim.c", 0x524, "\x83u\x83\x8c\x83\x93\x83h\x90\x94\x83I\x81[\x83o\x81["); /* "blend count over" (checked after filling src[]) */
    }

    for (;;) {
        minBone = NextBlendBone(srcs, n, cur);
        if (minBone == -1) {
            return;
        }

        bone = &skel->bones[minBone];
        flags = 0;
        for (i = 0; i < n; i++) {
            if (cur[i] != NULL) {
                flags |= cur[i]->flags;
            }
        }
        flags |= bone->flags;
        for (j = 0; j < 43; j++) {
            xf[j] = bone->xf[j];
        }

        rotFlag = flags & 0x10;
        if (rotFlag) {
            if (anim->flags & 1) {
                MTXRotDegOrder(rotMtx, bone->rotOrder, bone->xf[3], bone->xf[4], bone->xf[5]);
                C_QUATMtx(&q, rotMtx);
            } else if (anim->flags & 2) {
                q.x = bone->xf[27];
                q.y = bone->xf[28];
                q.z = bone->xf[29];
                q.w = bone->xf[30];
            }
        }

        for (k = n - 1; k >= 0; k--) {
            GAnim *anim2;
            GAnimKey *key2;

            SetGQR5(0x70007);
            anim2 = src[k].anim;
            key2 = cur[k];
            frame = fn_80060468(src[k].actor);
            weight = fn_80060460(src[k].actor);
            iframe = F32ToS16(frame);
            if (0.0f != weight) {
                if (bone->flags & 0x40000000) {
                    weight = 1.0f;
                }
                for (j = 0; j < 43; j++) {
                    blend[j] = bone->xf[j];
                }
                if (key2 != NULL) {
                    fn_80063614(anim2, key2, iframe, blend, frame);
                }
                /* linear blend of everything but the euler angles (3..5) and the quaternion (27..30) */
                for (j = 0; j < 43; j++) {
                    switch (j) {
                    case 3: case 4: case 5:
                    case 27: case 28: case 29: case 30:
                        break;
                    default:
                        xf[j] = (1.0f - weight) * xf[j] + weight * blend[j];
                        break;
                    }
                }
                if (rotFlag) {
                    if (anim2->flags & 1) {
                        QUATRotDegOrder(&blendQ, bone->rotOrder, blend[3], blend[4], blend[5]);
                    } else if (anim2->flags & 2) {
                        blendQ.x = blend[27];
                        blendQ.y = blend[28];
                        blendQ.z = blend[29];
                        blendQ.w = blend[30];
                    }
                    C_QUATSlerp(&q, &blendQ, &q, weight);
                }
            }
        }

        if (rotFlag) {
            PSMTXQuat(rotMtx, &q);
            fn_80062920(bone, flags, xf, arg3, rotMtx, anim);
        } else {
            fn_80062920(bone, flags, xf, arg3, NULL, anim);
        }
    }
}
#pragma use_lmw_stmw reset
