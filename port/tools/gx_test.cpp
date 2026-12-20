/* fe9_gx_test: standalone check of the P4 graphics layer (docs/port/P4_GFX.md) without the game.
 *
 *   cmake -S port -B build/port-aurora -G Ninja -DFE9_AURORA_DIR=<aurora checkout>
 *   ninja -C build/port-aurora fe9_gx_test
 *   build/port-aurora/fe9_gx_test [files dir, default ../extracted/files] [out.png]
 *
 * Renders offscreen (Aurora headless surface, 640x480 EFB) through the GameCube-ABI entry
 * points the game uses (gx_aurora.cpp: fe9_GXInitTexObj & co. with 0x20-byte GXTexObj handles,
 * 3-argument GXSetArray, write-gather-pipe stores through fe9_wgpipe_write):
 *   1. clear to dark blue,
 *   2. a vertex-coloured quad (direct GXPosition/GXColor stores into the pipe),
 *   3. etc/background1.tpl (CMPR) from the disc, textured quad (indexed position array, BE),
 *   4. etc/cursor.tpl (RGBA8, two images), alpha-blended quads,
 *   5. a display list built with GXBeginDisplayList/GXEndDisplayList (an I8 checker texture),
 * then reads the EFB back and writes a PNG (default build/port-aurora/gx_test.png).
 * FE9_GX_TEST_WINDOW=1 shows it in a window for a few seconds instead of headless. */
#include <dolphin/gx.h>
#include <dolphin/vi.h>
#include <dolphin/mtx.h>
#include <aurora/aurora.h>
#include <aurora/event.h>
#include <dolphin/gx/GXAurora.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include "../aurora/png_min.h"

extern "C" {
/* gx_aurora.cpp: GameCube-ABI entry points (what the game's GX symbols forward to) */
int fe9_gfx_init_cfg(int argc, char** argv, int window, unsigned w, unsigned h);
void fe9_gfx_frame(void);
int fe9_gfx_pump(void);
bool fe9_gfx_capture(const char* png_path);
void fe9_wgpipe_write(unsigned size, unsigned long long v);
void fe9_GXInitTexObj(void* o, const void* data, u16 w, u16 h, GXTexFmt fmt, GXTexWrapMode ws, GXTexWrapMode wt, GXBool mip);
void fe9_GXInitTexObjLOD(void* o, GXTexFilter minf, GXTexFilter magf, f32 minLod, f32 maxLod, f32 bias, GXBool clamp,
                         GXBool edge, GXAnisotropy aniso);
void fe9_GXLoadTexObj(void* o, GXTexMapID id);
void fe9_GXSetArray(GXAttr attr, const void* data, u8 stride);
void fe9_GXBegin(GXPrimitive p, GXVtxFmt f, u16 n);
void fe9_GXCallDisplayList(const void* list, u32 nbytes);
u16 fe9_GXGetTexObjWidth(const void* o);
}

namespace {
/* GameCube-layout texture object: what the game holds (0x20 bytes) */
struct GCTexObj { u32 w[8]; };

/* the game writes vertices as big-endian words into the pipe */
void wf(float f) { u32 u; memcpy(&u, &f, 4); fe9_wgpipe_write(4, u); }
void w8(u8 v) { fe9_wgpipe_write(1, v); }
void w16(u16 v) { fe9_wgpipe_write(2, v); }
void w32(u32 v) { fe9_wgpipe_write(4, v); }

std::vector<u8> readFile(const std::string& p) {
    std::vector<u8> d;
    if (FILE* f = fopen(p.c_str(), "rb")) {
        fseek(f, 0, SEEK_END);
        d.resize(ftell(f));
        fseek(f, 0, SEEK_SET);
        if (fread(d.data(), 1, d.size(), f) != d.size()) d.clear();
        fclose(f);
    }
    return d;
}
u32 be32(const u8* p) { return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3]; }
u16 be16(const u8* p) { return (u16)(p[0] << 8 | p[1]); }

struct TplImage { const u8* data; u16 w, h; GXTexFmt fmt; };
std::vector<TplImage> parseTpl(const std::vector<u8>& f) {
    std::vector<TplImage> out;
    if (f.size() < 12 || be32(f.data()) != 0x0020AF30) return out;
    u32 n = be32(&f[4]), tab = be32(&f[8]);
    for (u32 i = 0; i < n; i++) {
        u32 img = be32(&f[tab + 8 * i]);
        const u8* h = &f[img];
        out.push_back({&f[be32(h + 8)], be16(h + 2), be16(h), (GXTexFmt)be32(h + 4)});
    }
    return out;
}

void setup2D() {
    Mtx44 proj;
    C_MTXOrtho(proj, 0, 480, 0, 640, 0, 1);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    Mtx id;
    PSMTXIdentity(id);
    GXLoadPosMtxImm(id, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetViewport(0, 0, 640, 480, 0, 1);
    GXSetScissor(0, 0, 640, 480);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetCullMode(GX_CULL_NONE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
}
void texturedState() {
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
}

void drawScene(const std::string& files) {
    GXSetCopyClear(GXColor{0x10, 0x18, 0x40, 0xFF}, GX_MAX_Z24);
    setup2D();

    /* 2. vertex-coloured quad, direct pipe stores (GXPosition3f32 + GXColor4u8 as the game does) */
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    fe9_GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    wf(20); wf(20); wf(0); w32(0xFF0000FF);
    wf(300); wf(20); wf(0); w32(0x00FF00FF);
    wf(300); wf(200); wf(0); w32(0x0000FFFF);
    wf(20); wf(200); wf(0); w32(0xFFFFFFFF);

    /* 3. CMPR background from the disc, positions from a big-endian indexed array */
    static std::vector<u8> bg = readFile(files + "/etc/background1.tpl");
    static GCTexObj bgObj;
    auto bgImgs = parseTpl(bg);
    if (!bgImgs.empty()) {
        const TplImage& t = bgImgs[0];
        fe9_GXInitTexObj(&bgObj, t.data, t.w, t.h, t.fmt, GX_CLAMP, GX_CLAMP, GX_FALSE);
        fe9_GXInitTexObjLOD(&bgObj, GX_LINEAR, GX_LINEAR, 0, 0, 0, GX_FALSE, GX_FALSE, GX_ANISO_1);
        fe9_GXLoadTexObj(&bgObj, GX_TEXMAP0);
        static s16 pos[4 * 3];
        const s16 q[12] = {320, 20, 0, 620, 20, 0, 620, 200, 0, 320, 200, 0};
        for (int i = 0; i < 12; i++) pos[i] = (s16)__builtin_bswap16((u16)q[i]);   /* big-endian like file data */
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_INDEX8);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
        GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        fe9_GXSetArray(GX_VA_POS, pos, 6);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetChanMatColor(GX_COLOR0A0, GXColor{255, 255, 255, 255});
        texturedState();
        fe9_GXBegin(GX_QUADS, GX_VTXFMT1, 4);
        w8(0); wf(0); wf(0);
        w8(1); wf(1); wf(0);
        w8(2); wf(1); wf(1);
        w8(3); wf(0); wf(1);
    } else {
        fprintf(stderr, "gx_test: %s/etc/background1.tpl not found\n", files.c_str());
    }

    /* 4. RGBA8 cursor images, blended over the gradient */
    static std::vector<u8> cur = readFile(files + "/etc/cursor.tpl");
    static GCTexObj curObj[2];
    auto curImgs = parseTpl(cur);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT2, GX_VA_POS, GX_POS_XY, GX_S16, 0);
    GXSetVtxAttrFmt(GX_VTXFMT2, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);
    for (size_t i = 0; i < curImgs.size() && i < 2; i++) {
        const TplImage& t = curImgs[i];
        fe9_GXInitTexObj(&curObj[i], t.data, t.w, t.h, t.fmt, GX_CLAMP, GX_CLAMP, GX_FALSE);
        fe9_GXLoadTexObj(&curObj[i], GX_TEXMAP0);
        const s16 x = (s16)(40 + 140 * i), y = 240;
        fe9_GXBegin(GX_QUADS, GX_VTXFMT2, 4);
        w16(x); w16(y); w8(0); w8(0);
        w16(x + 128); w16(y); w8(1); w8(0);
        w16(x + 128); w16(y + 128); w8(1); w8(1);
        w16(x); w16(y + 128); w8(0); w8(1);
    }

    /* 5. display list (quad with an I8 checker texture) */
    static u8 checker[32 * 32] __attribute__((aligned(32)));
    for (int by = 0; by < 32 / 4; by++)          /* I8: 8x4 tiles */
        for (int bx = 0; bx < 32 / 8; bx++)
            for (int y = 0; y < 4; y++)
                for (int x = 0; x < 8; x++) {
                    int X = bx * 8 + x, Y = by * 4 + y;
                    checker[((by * 4 + bx) * 32) + y * 8 + x] = ((X / 8) ^ (Y / 8)) & 1 ? 0xFF : 0x40;
                }
    static GCTexObj chObj;
    fe9_GXInitTexObj(&chObj, checker, 32, 32, GX_TF_I8, GX_REPEAT, GX_REPEAT, GX_FALSE);
    fe9_GXInitTexObjLOD(&chObj, GX_NEAR, GX_NEAR, 0, 0, 0, GX_FALSE, GX_FALSE, GX_ANISO_1);
    fe9_GXLoadTexObj(&chObj, GX_TEXMAP0);
    static u8 dl[256] __attribute__((aligned(32)));
    GXBeginDisplayList(dl, sizeof dl);
    fe9_GXBegin(GX_QUADS, GX_VTXFMT2, 4);
    w16(360); w16(240); w8(0); w8(0);
    w16(600); w16(240); w8(4); w8(0);
    w16(600); w16(460); w8(4); w8(4);
    w16(360); w16(460); w8(0); w8(4);
    u32 n = GXEndDisplayList();
    fe9_GXCallDisplayList(dl, n);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
}
}

int main(int argc, char** argv) {
    std::string files = argc > 1 ? argv[1] : "../extracted/files";
    std::string out = argc > 2 ? argv[2] : "build/port-aurora/gx_test.png";
    const bool window = getenv("FE9_GX_TEST_WINDOW") != nullptr;
    if (!fe9_gfx_init_cfg(argc, argv, window, 640, 480)) {
        fprintf(stderr, "gx_test: Aurora init failed\n");
        return 1;
    }
    static u8 fifo[256 * 1024] __attribute__((aligned(32)));
    GXInit(fifo, sizeof fifo);
    AuroraSetDrawsBlocking(true);   /* first frames: wait for pipeline compiles instead of dropping draws */
    const int frames = window ? 300 : 4;
    for (int f = 0; f < frames; f++) {
        if (!fe9_gfx_pump()) break;
        drawScene(files);
        GXCopyDisp(nullptr, GX_TRUE);
        GXDrawDone();
        if (f == 1) fe9_gfx_capture(out.c_str());
        fe9_gfx_frame();
    }
    printf("gx_test: %s\n", out.c_str());
    return 0;
}
