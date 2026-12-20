#include "m2c_prelude.h"

s8 *fn_8005C82C(char *, u16);

typedef struct TPLTex {
    u16 h;
    u16 w;
    u32 fmt;
    void *data;
    u32 pad[5];
    u8 pad2[3];
    u8 unpacked;
} TPLTex;

typedef struct TPLClut {
    u16 count;
    u8 unpacked;
    u8 pad;
    u32 fmt;
    void *data;
} TPLClut;

typedef struct TPLDescriptor {
    TPLTex *tex;
    TPLClut *clut;
} TPLDescriptor;

typedef struct TPLHeader {
    u32 version;
    u32 count;
    TPLDescriptor *descs;
} TPLHeader;

#if TARGET_PC
/* Host: the TPL file is big-endian on disc: its header, image table, image and palette headers
   are turned into host order first (fe9_tpl_to_host, port formats.cpp). The slots hold 32-bit
   file offsets (ptr32 on the host), relocated with 32-bit adds on the words as on the console:
   `(u32)pal` of a host pointer and the (T *) casts of the sums would not round-trip. */
static inline void TPLBind(TPLHeader *pal) {
    u8 *b = (u8 *)pal;
    u32 base = fe9_c32(pal);
    u8 *descs;
    u16 i;

    fe9_tpl_to_host(pal);
    if (*(u32 *)(b + 0) != 0x20AF31) {
        *(u32 *)(b + 0) += 1;
        *(u32 *)(b + 8) += base;
        descs = (u8 *)fe9_p32(*(u32 *)(b + 8));
        for (i = 0; i < *(u32 *)(b + 4); i++) {
            u32 *e = (u32 *)(descs + i * 8);
            if (e[0] != 0) {
                u8 *tex = (u8 *)fe9_p32(e[0] += base);
                if (!tex[0x23]) {
                    *(u32 *)(tex + 8) += base;
                    tex[0x23] = 1;
                }
            }
            if (e[1] != 0) {
                u8 *clut = (u8 *)fe9_p32(e[1] += base);
                if (!clut[2]) {
                    *(u32 *)(clut + 8) += base;
                    clut[2] = 1;
                }
            }
        }
    }
}
#else
static inline void TPLBind(TPLHeader *pal) {
    u16 i;

    if (pal->version != 0x20AF31) {
        pal->version += 1;
        pal->descs = (TPLDescriptor *)((u32)pal->descs + (u32)pal);
        for (i = 0; i < pal->count; i++) {
            if (pal->descs[i].tex != NULL) {
                pal->descs[i].tex = (TPLTex *)((u32)pal->descs[i].tex + (u32)pal);
                if (!pal->descs[i].tex->unpacked) {
                    pal->descs[i].tex->data = (void *)((u32)pal->descs[i].tex->data + (u32)pal);
                    pal->descs[i].tex->unpacked = 1;
                }
            }
            if (pal->descs[i].clut != NULL) {
                pal->descs[i].clut = (TPLClut *)((u32)pal->descs[i].clut + (u32)pal);
                if (!pal->descs[i].clut->unpacked) {
                    pal->descs[i].clut->data = (void *)((u32)pal->descs[i].clut->data + (u32)pal);
                    pal->descs[i].clut->unpacked = 1;
                }
            }
        }
    }
}
#endif

void fn_8006EDE8(TPLHeader **arg0, char *arg1, u16 arg2) {
    *arg0 = (TPLHeader *)fn_8005C82C(arg1, arg2);
    TPLBind(*arg0);
}
