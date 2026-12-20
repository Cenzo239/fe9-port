#include "m2c_prelude.h"
extern const f32 lbl_80369224;
extern const f32 lbl_80369228;

typedef f32 Mtx[3][4];
typedef f32 Mtx44[4][4];
typedef struct { u8 pad[0x24]; Mtx44 proj; Mtx44 viewproj; Mtx view; } Cam;
extern Cam *lbl_803672F8;
void C_MTXLookAt(Mtx, void *, void *, void *);
void PSMTXCopy(Mtx, Mtx);
void PSMTX44Concat(Mtx44, Mtx44, Mtx44);
void fn_80067FE8(void *eye, void *up, void *at) {
    Mtx44 m;
    C_MTXLookAt(lbl_803672F8->view, eye, up, at);
    PSMTXCopy(lbl_803672F8->view, *(Mtx *)m);
    m[3][0] = lbl_80369228;
    m[3][1] = lbl_80369228;
    m[3][2] = lbl_80369228;
    m[3][3] = lbl_80369224;
    PSMTX44Concat(lbl_803672F8->proj, m, lbl_803672F8->viewproj);
}
