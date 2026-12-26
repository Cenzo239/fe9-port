#include <chrono>
#include <execinfo.h>
#include <deque>
#include <thread>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <sys/resource.h>
#endif
/* gx_aurora.cpp: P4 graphics through Aurora (GX -> WebGPU/Dawn -> Metal, SDL3 window).
 * docs/port/P4_GFX.md. Adapted from the RD port (fe10-decomp port/rvl-extra/gx_aurora.cpp).
 *
 * Built only with -DFE9_AURORA_DIR=... (tools/port/host_build.sh --aurora DIR, build dir
 * build/port-gfx; standalone check: port/tools/gx_test.cpp). The game calls GX/VI/MTX by their
 * SDK names. Functions whose GameCube ABI is the same as Aurora's resolve to Aurora directly.
 * Where it differs, or where port/dol-extra defines the name too, Aurora's definition is renamed
 * to aurora_<name> (port/aurora/aurora_rename.h, forced into Aurora and this file), the game's
 * reference becomes a stub, and gen_data.py forwards it to fe9_<name> here:
 *
 *   * GXTexObj / GXTlutObj: 0x20 / 0xC bytes on the GameCube, inside GameCube-layout game
 *     objects; Aurora's are 0x40 / 0x28. The game's object holds a handle {magic, index, owner,
 *     generation} into a host table of Aurora objects (RD scheme: copy-on-write for copies,
 *     snapshots for copies taken before a re-init).
 *   * GXSetArray(attr, data, stride): Aurora also wants the size and endianness (the game's
 *     arrays are big-endian file data). Deferred to the next draw, size bounded by the other
 *     array bases (RD flushArrays).
 *   * GXBegin / GXCallDisplayList: flush the deferred arrays first.
 *   * GXInitFogAdjTable: not in Aurora (SDK algorithm).
 *   * Write-gather pipe: game stores to 0xCC008000 (fault emulation in os_min.cpp, or
 *     fe9/wgpipe.h) end in fe9_wgpipe_write -> GXParam1u8/u16/u32.
 *   * VIFlush (os_dol.cpp) -> fe9_gfx_frame: frame boundary (end + begin of an Aurora frame).
 *
 * Threads: SDL needs the process main thread for the window and its events; the game runs on
 * host threads under the OS layer's CPU lock (os_dol.cpp). The main thread calls fe9_gfx_init()
 * before the game starts and then fe9_gfx_pump() in a loop; the game thread ends/begins frames
 * in fe9_gfx_frame. gGfx serialises the two.
 *
 * Environment: FE9_GFX=metal (window) | offscreen[=WxH] (no window) | off (Aurora not
 * initialised, the game's GX output is dropped); FE9_SHOT=N[,M..] writes the EFB of frame N to
 * FE9_SHOT_DIR (default .)/shot_N.png; FE9_TRACE_FRAMES=1; FE9_AURORA_DEBUG=1. */
#include <aurora/aurora.h>
#include <aurora/event.h>
#include <dolphin/gx.h>
#include <dolphin/gx/GXAurora.h>
#include <dolphin/vi.h>
#include <dolphin/mtx.h>

#include "fe9/gamemenu.h"
#include "fe9/host.h"
#include "../aurora/png_min.h"

#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <dlfcn.h>
#include <filesystem>
#if defined(__APPLE__)
#include <mach-o/dyld.h>
#endif
#include <unistd.h>
#include <map>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

extern "C" {
void fe9_input_main_tick(void);            /* input.cpp */
void fe9_input_event(const void* sdlEvent); /* input.cpp: the mouse */
int fe9_app_mode(void);                    /* app_mac.cpp */
int fe9_app_automated(void);
const char* fe9_user_dir(void);
const char* fe9_setting(const char* key);  /* app_mac.cpp */
void fe9_mods_init(void);                  /* mods.cpp */
void fe9_mods_gfx_config(void* cfg);       /* mods.cpp */
void fe9_mods_main_tick(void);             /* mods.cpp */
void fe9_mods_frame(int frame);            /* mods.cpp */
void fe9_crash_frame(int frame);            /* crashreport.cpp */
}
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_properties.h>
#include <SDL3/SDL_video.h>
#include "fe9/mods.h"
#include "fe9/setup.h"

/* environment switches read on hot paths (every GXBegin / texture load / frame): read once */
#define FE9_ENV_ONCE(name) ([]() -> const char* { static const char* v = getenv(name); return v; }())

namespace {
std::mutex gGfx;
bool gActive;     /* Aurora initialised */
bool gInFrame;    /* between aurora_begin_frame and aurora_end_frame */
int gFrameNo;
unsigned long gPipeWrites, gPipeBytes, gBegins, gArrSets, gArrNew;

/* the last draws (GXBegin: caller, primitive, format, vertex count, bytes written through the
   pipe since): printed with an Aurora fatal, to find a draw whose vertex data does not match
   its format (the FIFO then reads vertex bytes as commands) */
struct BeginRec { void* ra; u8 prim, fmt; u16 n; u32 bytes; int frame; };
BeginRec gBeginRing[4096];
unsigned gBeginPos;
unsigned long gBytesSinceBegin;
const char* who(void* ra);
void dumpBegins() {
    fprintf(stderr, "fe9: last draws (caller, prim, fmt, vertices, pipe bytes until the next draw):\n");
    for (unsigned i = 0; i < 4096; i++) {
        const BeginRec& r = gBeginRing[(gBeginPos + i) % 4096];
        if (!r.ra) continue;
        fprintf(stderr, "  f%d %-14s prim %#04x fmt %u n %u bytes %u (%.2f/vertex)\n", r.frame, who(r.ra), r.prim, r.fmt,
                r.n, r.bytes, r.n ? (double)r.bytes / r.n : 0.0);
    }
}
void logCb(AuroraLogLevel level, const char* module, const char* message, unsigned int) {
    static const char* names[] = {"DEBUG", "INFO", "WARN", "ERROR", "FATAL"};
    if (level < LOG_INFO && !getenv("FE9_AURORA_DEBUG")) return;
    fprintf(stderr, "aurora %s %s: %s\n", names[level < 5 ? level : 4], module, message);
    if (level == LOG_FATAL) {
        dumpBegins();
        abort();
    }
}

/* user + system CPU time of the process (the frame statistics' CPU share) */
static double processCpuSeconds() {
#ifdef _WIN32
    FILETIME c, e, k, u;
    if (!GetProcessTimes(GetCurrentProcess(), &c, &e, &k, &u)) return 0;
    auto s = [](const FILETIME& f) { return (((uint64_t)f.dwHighDateTime << 32) | f.dwLowDateTime) * 1e-7; };
    return s(k) + s(u);
#else
    struct rusage ru;
    getrusage(RUSAGE_SELF, &ru);
    return ru.ru_utime.tv_sec + ru.ru_stime.tv_sec + (ru.ru_utime.tv_usec + ru.ru_stime.tv_usec) * 1e-6;
#endif
}
const char* who(void* ra) {
    Dl_info di{};
    /* code reached through the image alias in the game window (os_min.cpp aliasImage) */
#if defined(__APPLE__)
    if ((uintptr_t)ra - FE9_WIN_BASE < 0x100000000ull)
        ra = (void*)(((uintptr_t)ra - FE9_WIN_BASE) | ((uintptr_t)_dyld_get_image_header(0) & ~0xFFFFFFFFull));
#endif
    if (dladdr(ra, &di) && di.dli_sname) return di.dli_sname;
    static char buf[64];   /* no exported symbol: image offset (atos -o fe9_host -l 0x100000000 ...) */
    snprintf(buf, sizeof buf, "%p", ra);
    return buf;
}

/* a 32-bit GameCube address passed where a pointer belongs (draft code): into the window */
const void* hostPtr(const void* p) {
    uintptr_t a = (uintptr_t)p;
    if (a >= 0x80000000u && a < 0x100000000ull) return (const void*)(FE9_WIN_BASE + a);
    /* a game address sign-extended through an s32 (m2c drafts pass pointers as s32) */
    if ((a >> 32) == 0xFFFFFFFFu && (uint32_t)a >= 0x80000000u) return (const void*)(FE9_WIN_BASE + (uint32_t)a);
    return p;
}

/* CI textures and their TLUT name; the texture last loaded on each texmap (fe9_GXLoadTlut) */
/* the texture objects bound per map, by value (fe9_GXLoadTlut reloads the CI ones): a pointer
   could outlive the object it named */
GXTexObj gBound[8];
bool gBoundSet[8];

/* a texture / TLUT object handed over as a 32-bit value (callers that declare the object
   parameter s32, e.g. fn_80009728's GXLoadTlut: face blink / mouth layers stayed black, the
   palette went to a fresh record): its window address, so the handle lookup finds the object */
const void* objPtr(const void* w) {
    uintptr_t a = (uintptr_t)w, hi = a >> 32;
    if (a && (hi == 0 || hi == 0xFFFFFFFFu) && (uint32_t)a >= 0x10000u) return (const void*)(fe9_win + (uint32_t)a);
    return w;
}

/* ---- texture / TLUT object handles (RD scheme) ---- */
constexpr uint32_t kTexMagic = 0x46395458;  /* 'F9TX' */
constexpr uint32_t kTlutMagic = 0x46395454; /* 'F9TT' */
struct GCHandle {
    uint32_t magic;
    uint32_t index;
    uint32_t key;    /* low 32 bits of the parameter key (texture handles also store the high half
                        in the next word) */
};
static_assert(sizeof(GCHandle) <= 0xC, "fits the GameCube GXTlutObj");

/* Deterministic handles (P4): texture / TLUT objects are values on the GameCube, and the game
   compares them byte by byte (the Prim2D state cache in fn_80007898, fn_8006ECCC's memo). An
   object's bytes are therefore a function of its parameters only: every init computes a key from
   the arguments (plus the key it modifies, for LOD / filter / CI setters), the key is interned in
   a table of host objects, and the object stores {magic, index, key}. Identical inits give
   identical bytes; copies share the entry; a re-init writes a new handle into that object only,
   so earlier copies keep their state (no copy-on-write, no snapshots). Entries never change their
   parameters; a repeated init of the same key re-runs Aurora's init into the entry (a new
   texObjId, so texture data rewritten in place since is hashed again), which is harmless for the
   draws already queued (GXLoadTexObj copies the object into Aurora's command stream).
   Deques: entries never move when the table grows. */
template <class T> struct KeyTab {
    std::deque<T> v;
    std::deque<uint64_t> keyOf;
    std::unordered_map<uint64_t, uint32_t> byKey;
    size_t size() const { return v.size(); }
    T& operator[](size_t i) { return v[i]; }
    uint32_t intern(uint64_t key, bool* fresh) {
        auto it = byKey.find(key);
        if (it != byKey.end()) { *fresh = false; return it->second; }
        v.emplace_back();
        memset(&v.back(), 0, sizeof(T));
        keyOf.push_back(key);
        byKey[key] = (uint32_t)v.size() - 1;
        *fresh = true;
        return (uint32_t)v.size() - 1;
    }
};
KeyTab<GXTexObj> gTex;
struct TlutRec { GXTlutObj obj; const void* data; u16 n; };  /* Aurora has no GXGetTlutObj* */
KeyTab<TlutRec> gTlut;

uint64_t keyMix(uint64_t h, uint64_t v) {
    h ^= v + 0x9E3779B97F4A7C15ull + (h << 6) + (h >> 2);
    return h * 0xFF51AFD7ED558CCDull;
}
template <class... A> uint64_t keyOf(uint64_t tag, A... a) {
    uint64_t h = keyMix(0xCBF29CE484222325ull, tag);
    ((h = keyMix(h, (uint64_t)a)), ...);
    return h ? h : 1;
}
uint64_t fbits(f32 f) { uint32_t u; memcpy(&u, &f, 4); return u; }

/* the entry an object names, or a zero entry for an object used before any init */
template <class T> uint32_t entryOf(KeyTab<T>& tab, const void* w, uint32_t magic) {
    const GCHandle* h = (const GCHandle*)w;
    if (h->magic == magic && h->index < tab.size()) return h->index;
    /* a zeroed object is a GameCube "no texture" value (fn_8000A03C clears it; fn_80009728 still
       asks its format, which reads 0 on the console too): the empty entry, silently */
    static const uint8_t kZero[sizeof(GCHandle)] = {};
    static std::unordered_set<const void*> sSeen;
    if (memcmp(w, kZero, sizeof kZero) != 0 && sSeen.insert(w).second) {
        fprintf(stderr, "fe9: GX object %p used before init (reported once)\n", w);
        if (getenv("FE9_TRACE_UNINIT")) {   /* who used it: the caller chain */
            void* bt[6];
            int n = backtrace(bt, 6);
            backtrace_symbols_fd(bt + 2, n - 2, 2);
        }
    }
    bool fresh;
    return tab.intern(0, &fresh);   /* key 0: the empty object */
}
uint64_t texKey(const void* w) {
    const GCHandle* h = (const GCHandle*)w;
    if (h->magic == kTexMagic && h->index < gTex.size()) return gTex.keyOf[h->index];
    return 0;
}
void setTexHandle(void* w, uint32_t idx, uint64_t key) {
    GCHandle* h = (GCHandle*)w;
    h->magic = kTexMagic;
    h->index = idx;
    h->key = (uint32_t)key;
    ((uint32_t*)w)[3] = (uint32_t)(key >> 32);
    /* the rest of the 0x20-byte GameCube object: defined bytes. The Prim2D state cache of
       fn_80007898 compares the whole draw state, texture object included; a stack object with
       leftover bytes there never matched (x86-64 stack contents differ from call to call), so
       every particle quad took a new 0x80-byte entry and overran the 64 KiB Prim2D arena into
       the MusyX voice blocks (C19 base: "dvd read error" with garbage names, crashes) */
    memset((uint8_t*)w + 16, 0, 16);
}
/* object w becomes `key`; `init` fills a fresh (or repeated) entry from the entry w named before */
/* full inits (GXInitTexObj / CI) start from an empty object: the target is often uninitialised */
template <class F> GXTexObj* texInit(void* w, uint64_t key, F init, bool full = false) {
    w = (void*)objPtr(w);
    GXTexObj base;
    if (full) memset(&base, 0, sizeof base);
    else base = gTex[entryOf(gTex, w, kTexMagic)];
    bool fresh;
    const uint32_t idx = gTex.intern(key, &fresh);
    GXTexObj t = base;
    init(&t);
    gTex[idx] = t;
    setTexHandle(w, idx, key);
    return &gTex[idx];
}
GXTexObj* tex(const void* w) { return &gTex[entryOf(gTex, objPtr(w), kTexMagic)]; }
const GXTexObj* texc(const void* w) { return tex(w); }
const TlutRec* tlutc(const void* w) { return &gTlut[entryOf(gTlut, objPtr(w), kTlutMagic)]; }

/* ---- screenshots: FE9_SHOT=N[,M..] (EFB of frame N, read back a few frames later) ---- */
AuroraReadbackStream gShotStream;
AuroraReadbackStream gPictureStream;   /* its own: a stream only keeps its newest frame */
struct PendingShot { int frame; std::string path; u32 w, h; std::shared_ptr<void> overlay; fe9_picture_fn picture = nullptr; };
std::vector<PendingShot> gShots;
std::string gShotRequest;
struct PictureRequest { std::string key; fe9_picture_fn fn; };
std::vector<PictureRequest> gPictures;   /* fe9_gfx_request_picture */
std::mutex gPictureLock;                 /* its own: the menu windows run with gGfx held */
bool shotFrame(int frame) {
    static const char* spec = getenv("FE9_SHOT");
    for (const char* p = spec; p && *p;) {
        if (atoi(p) == frame) return true;
        p = strchr(p, ',');
        if (p) p++;
    }
    return false;
}
void captureNow(int key, const std::string& path) {
    if (!gShotStream) gShotStream = AuroraReadbackCreateStream();
    /* the game-styled mod menu of this frame (ImGui is not in the EFB; gamemenu.cpp paints it) */
    PendingShot s{key, path, 0, 0, fe9_overlay_capture()};
    if (AuroraReadbackCaptureColor(gShotStream, (u64)key, &s.w, &s.h)) gShots.push_back(s);
}
/* the frame without any menu window, for the program itself (checkpointmenu.cpp) */
void capturePicture(int key, const PictureRequest& r) {
    if (!gPictureStream) gPictureStream = AuroraReadbackCreateStream();
    PendingShot s{key, r.key, 0, 0, nullptr, r.fn};
    if (AuroraReadbackCaptureColor(gPictureStream, (u64)key, &s.w, &s.h)) gShots.push_back(s);
}
std::atomic<int> gShotWriting{0};
void pollShots(bool wait) {
    for (size_t i = 0; i < gShots.size();) {
        PendingShot& s = gShots[i];
        std::vector<u32> px((size_t)s.w * s.h);
        AuroraReadbackDest d{(u64)s.frame, px.data(), (u32)(px.size() * 4), GX_FALSE};
        bool got = false;
        for (int tries = 0; tries < (wait ? 200 : 1); tries++) {
            if (AuroraReadbackGet(s.picture ? gPictureStream : gShotStream, &d, 1) && d.found) { got = true; break; }
            if (wait) { aurora_end_frame(); aurora_begin_frame(); }
        }
        if (!got) { i++; continue; }
        /* PNG encoding on its own thread: on the game thread it took ~65 ms, a long frame and
           an audio underrun per screenshot */
        gShotWriting++;
        std::thread([px = std::move(px), path = s.path, w = s.w, h = s.h, ov = s.overlay, fn = s.picture]() mutable {
            for (u32& v : px) ((u8*)&v)[3] = 0xFF;   /* EFB alpha is not display alpha */
            if (fn) {
                fn(path, (const u8*)px.data(), w, h);
                gShotWriting--;
                return;
            }
            if (ov) fe9_overlay_composite(ov, (u8*)px.data(), w, h);
            if (fe9png::write(path.c_str(), (const u8*)px.data(), w, h, 4))
                fprintf(stderr, "fe9: wrote %s (%ux%u)\n", path.c_str(), w, h);
            gShotWriting--;
        }).detach();
        gShots.erase(gShots.begin() + i);
    }
    if (wait)
        while (gShotWriting.load() > 0) std::this_thread::sleep_for(std::chrono::milliseconds(5));
}
} // namespace

extern "C" {

/* ---- lifecycle ---- */
/* window: 1 = SDL window, 0 = headless (offscreen EFB of w x h) */
/* VI render mode: the game's VIConfigure (os_dol.cpp) passes the EFB size of its render mode.
   PoR uses 608x448 (fbWidth 608, efbHeight 448, viXOrigin 27 / viWidth 666, viYOrigin 16: the
   VI widens the picture and centres it). With Aurora's framebuffer left at 640x480 the frame
   filled only its top-left 608x448 (black bands right and bottom, the movies top-left). Aurora's
   framebuffer gets the game's EFB size; the 4:3 lock scales it to the window, as Dolphin shows
   the XFB. */
static unsigned gViFbW, gViEfbH;
static int gMsaa = 1;   /* samples per pixel, at start */
static void applyViMode() {
    extern GXRenderModeObj aurora_GXNtsc480IntDf;
    static GXRenderModeObj m;
    m = aurora_GXNtsc480IntDf;
    if (gViFbW && gViEfbH) {
        m.fbWidth = (u16)gViFbW;
        m.efbHeight = (u16)gViEfbH;
        m.xfbHeight = (u16)gViEfbH;
    }
    VIConfigure(&m);
}
extern "C" void fe9_gfx_vi_mode(unsigned fbWidth, unsigned efbHeight) {
    if (fbWidth == gViFbW && efbHeight == gViEfbH) return;
    gViFbW = fbWidth;
    gViEfbH = efbHeight;
    if (FE9_ENV_ONCE("FE9_TRACE_FRAMES")) fprintf(stderr, "fe9-gfx: VI mode %ux%u\n", fbWidth, efbHeight);
    if (!gActive) return;
    std::lock_guard lk{gGfx};
    applyViMode();
}

static bool gSetupWindow;   /* the pages before the game (setup.cpp): a small window */
extern "C" void fe9_gfx_setup_window(void) { gSetupWindow = true; }

/* fullscreen unless settings.ini says fullscreen = 0 (Enzo, 2026-12-20; F11 switches, input.cpp).
   Automated runs stay in a window; a checkout's fe9_host too, except on Linux (2026-12-19) */
static bool wantFullscreen() {
    if (getenv("FE9_FULLSCREEN")) return atoi(getenv("FE9_FULLSCREEN")) != 0;   /* tests */
    if (fe9_app_automated()) return false;
#if defined(__linux__)
    return fe9_setting_bool("fullscreen", 1);
#else
    return fe9_setting_bool("fullscreen", fe9_app_mode());
#endif
}
/* P7: the game's window: the largest half-step multiple of 640x480 that fits 90 % of the main
   display's usable area (points; Aurora renders at the Retina pixel size and keeps 4:3).
   The setup pages: 960x640 at the display's scale */
static void windowSize(bool setup, int& w, int& h) {
    w = 640 * 2, h = 480 * 2;
    SDL_Rect r{};
    SDL_DisplayID d = SDL_GetPrimaryDisplay();
    const bool ok = SDL_GetDisplayUsableBounds(d, &r) && r.w > 0 && r.h > 0;
    if (setup) {
#if defined(__APPLE__)
        const float s = 1.f;   /* points */
#else
        const float t = fe9ui::testScale(), s = t > 0.f ? t : std::max(1.f, SDL_GetDisplayContentScale(d));
#endif
        w = (int)(960 * s), h = (int)(640 * s);
        if (ok) w = std::min(w, (int)(r.w * 0.95f)), h = std::min(h, (int)(r.h * 0.92f));
    } else if (ok) {
        /* graphics.aspect = 16:9: a window of that shape */
        const float bw = strcmp(fe9_aspect(), "16:9") ? 640.f : 480.f * 16.f / 9.f;
        float s = std::floor(std::min(r.w * 0.9f / bw, r.h * 0.9f / 480.f) * 2.f) / 2.f;
        s = std::max(1.f, s);
        w = (int)(bw * s), h = (int)(480 * s);
    }
}

int fe9_gfx_init_cfg(int argc, char** argv, int window, unsigned w, unsigned h) {
    AuroraConfig cfg{};
    cfg.appName = "Fire Emblem Path of Radiance";
    cfg.logCallback = &logCb;
    cfg.mem1Size = 0;   /* the game window is MEM1 (os_min.cpp) */
    cfg.mem2Size = 0;
    cfg.vsync = true;
    /* FE9_GX_INLINE=1: GX commands processed on the game thread after each draw, so a FIFO error
       stops in the game code that wrote the draw (debugging) */
    if (getenv("FE9_GX_INLINE")) cfg.gxProcessingMode = GX_PROCESSING_INLINE;
    cfg.windowWidth = 640 * 2;
    cfg.windowHeight = 480 * 2;
    if (window) {
        SDL_InitSubSystem(SDL_INIT_VIDEO);
        int ww, wh;
        windowSize(gSetupWindow, ww, wh);
        cfg.windowWidth = (uint32_t)ww;
        cfg.windowHeight = (uint32_t)wh;
        cfg.startFullscreen = !gSetupWindow && wantFullscreen();
        cfg.imGuiInitCallback = [](const AuroraWindowSize*) { fe9ui::initFonts(); };
    }
#if !defined(__APPLE__)
    /* the app keeps everything in its user folder: imgui.ini and the shader caches too (Aurora's
       default is a second folder under %APPDATA% / ~/.local/share) */
    static std::string userPath, cachePath;
    if (fe9_app_mode()) {
        userPath = fe9_user_dir();
        cachePath = userPath + "/cache";
        std::error_code ec;
        std::filesystem::create_directories(cachePath, ec);
        cfg.userPath = userPath.c_str();
        cfg.cachePath = ec ? userPath.c_str() : cachePath.c_str();
    }
#endif
    /* FE9_CACHE_DIR=DIR: shader / pipeline caches there (tests: an empty folder is a first start) */
    if (const char* d = getenv("FE9_CACHE_DIR"); d && *d) cfg.cachePath = d;
    /* FE9_TEX_DUMP=DIR: Aurora writes every bound texture without a replacement to
       DIR/texture_dumps/tex1_*.dds (replacement keys; docs/port/MODS.md) */
    if (const char* d = getenv("FE9_TEX_DUMP"); d && *d) {
        cfg.cachePath = d;
        cfg.allowTextureDumps = true;
    }
    if (!window) {
        cfg.surface.type = AURORA_SURFACE_HEADLESS;
        cfg.surface.width = w;
        cfg.surface.height = h;
        cfg.surface.scale = 1.f;
        cfg.vsync = false;
    }
    fe9_mods_gfx_config(&cfg);   /* settings.ini graphics.msaa / anisotropy / vsync (mods.cpp) */
    gMsaa = std::max(1, (int)cfg.msaa);
    aurora_initialize(argc, argv, &cfg);
    fe9_crash_handlers();   /* SDL / Dawn may have replaced ours */
    /* the EFB size of the game's render mode (fe9_gfx_vi_mode; 640x480 until it configures VI) */
    applyViMode();
    if (window) {
        VISetWindowTitle(fe9_app_mode() ? "Fire Emblem: Path of Radiance" : "Fire Emblem: Path of Radiance (fe9_host)");
    }
    /* P7: a 4:3 picture in any window / surface shape (fullscreen on 16:10 / 16:9 displays):
       content framebuffer kept at 4:3, Aurora letterboxes it */
    VILockAspectRatio(4, 3);
    AuroraSetViewportPolicy(AURORA_VIEWPORT_FIT);
    gActive = true;
    std::lock_guard lk{gGfx};
    aurora_update();
    gInFrame = aurora_begin_frame();
    if (gSetupWindow) {
        if (SDL_Window* sw = aurora_get_window()) SDL_SetWindowPosition(sw, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    } else {
        fe9_mods_init();   /* texture packs in <user dir>/mods (mods.cpp) */
    }
    return 1;
}
/* setup.cpp: one frame of a setup page (main thread, before the game). 0 = the window was closed */
extern "C" int fe9_gfx_setup_frame(void (*draw)(void)) {
    if (!gActive) return 0;
    std::lock_guard lk{gGfx};
    for (const AuroraEvent* ev = aurora_update(); ev && ev->type != AURORA_NONE; ++ev)
        if (ev->type == AURORA_EXIT) return 0;
    if (!gInFrame) gInFrame = aurora_begin_frame();   /* none while minimised */
    if (!gInFrame) return 1;
    draw();
    aurora_end_frame();
    gInFrame = aurora_begin_frame();
    return 1;
}
/* the setup is done: the window becomes the game's, and the mods (maybe just built) are loaded */
extern "C" void fe9_gfx_game_window(void) {
    if (!gActive) return;
    std::lock_guard lk{gGfx};
    gSetupWindow = false;
    if (SDL_Window* sw = aurora_get_window()) {
        int w, h;
        windowSize(false, w, h);
        SDL_SetWindowSize(sw, w, h);
        SDL_SetWindowPosition(sw, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
        if (wantFullscreen()) SDL_SetWindowFullscreen(sw, true);
    }
    fe9_mods_init();
}
/* the owner of the file dialogs (app_mac.cpp): they open in front of a fullscreen game */
extern "C" void* fe9_gfx_hwnd(void) {
#ifdef _WIN32
    if (SDL_Window* sw = gActive ? aurora_get_window() : nullptr)
        return SDL_GetPointerProperty(SDL_GetWindowProperties(sw), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);
#endif
    return nullptr;
}
#if defined(__APPLE__)
#define FE9_GPU_API "Metal"
#elif defined(_WIN32)
#define FE9_GPU_API "Direct3D 12 / Vulkan"
#else
#define FE9_GPU_API "Vulkan"
#endif
/* FE9_GFX=metal (a window; also "window" / "vulkan") | offscreen[=WxH] | off (default: off) */
int fe9_gfx_init(int argc, char** argv) {
    const char* m = getenv("FE9_GFX");
    if (!m || !*m || !strcmp(m, "off") || !strcmp(m, "0")) {
        fprintf(stderr, "fe9: graphics off (FE9_GFX=metal for a window, offscreen for headless rendering)\n");
        return 0;
    }
    if (!strncmp(m, "offscreen", 9)) {
        unsigned w = 640, h = 480;
        if (m[9] == '=') sscanf(m + 10, "%ux%u", &w, &h);
        fprintf(stderr, "fe9: graphics offscreen %ux%u (Aurora, " FE9_GPU_API ")\n", w, h);
        return fe9_gfx_init_cfg(argc, argv, 0, w, h);
    }
    fprintf(stderr, "fe9: graphics in a window (Aurora, " FE9_GPU_API ")\n");
    return fe9_gfx_init_cfg(argc, argv, 1, 0, 0);
}
} /* extern "C" */

/* ---- graphics.aspect = 16:9, the default (docs/port/WIDESCREEN.md) ----
   The logical frame buffer stays the game's 608x448, but it covers a 16:9 picture: one logical
   pixel is 4/3 as wide as in the 4:3 picture. "4:3 space" is the game's own 2D space, which lies
   in the middle: X = 76 + 0.75 x (x = -101..709 is visible). The game's calls are recorded as they
   are (the getters give them back) and placed when they change:
   - full-screen perspective: the camera's aspect is widened by 4/3 (fe9_wide_aspect in
     fn_80067DA4 / fn_80067984), the viewport by the same factor about its own centre, so the
     middle of the picture is the 4:3 picture and the sides are new;
   - everything else (2D, model windows, small render targets): into the middle 4:3 area;
   - a quad that covers the 4:3 picture from left to right and is a plain colour (fades, tints) or
     a copy of the whole EFB is stretched over the whole width (GXBegin below);
   - 2D outside the middle is cut off unless this frame has a 3D scene (map icons over units at
     the sides, windows sliding in); painted backgrounds (a full-screen textured quad) and movies
     keep black sides, the pictures of story scenes and talks get an ornament there (sidePattern). */
extern "C" uint8_t lbl_80330708[];   /* BMST: +0x10 chapter (31: the last one) */
extern "C" uint32_t lbl_8036730C;    /* the map model part being drawn (fn_8006C2A4), a game address */
void fe9_side_pattern(std::vector<uint8_t>& rgb, int& w, int& h);   /* side_pattern.cpp */
namespace {
struct Wide {
    bool on = false;
    float vp[6] = {0, 0, 640, 480, 0, 1};
    s32 sc[4] = {0, 0, 640, 480};
    bool persp = false, squeeze = false, stretch = false, nextFull = false;
    bool copyFull = false;
    bool scene = false;         /* a full-screen perspective in this frame */
    int texGens = 0;
    int map = -10;              /* the last frame that drew the map */
    int anchor = 1;             /* of the elements made now: enum WideSide */
    bool clip = false;          /* of the element drawn now: cut at the 4:3 edges */
    bool drawn3d = false;   /* this frame drew something with the 3D camera (scene: only set it) */
    bool veilWide = true;   /* the last full-screen fade covered the sides too */
    bool painted = false;       /* a painted full-screen background in this frame: black sides */
    int bases = -10;            /* the last frame of the base's screens (Bases... processes) */
    int topMenu = -10;          /* the last frame of any menu window, and the side of the last one drawn */
    u8 topSide = 1;
    int baseMenu = -10;         /* the last frame of the base's main menu */
    int event = -10;            /* the last frame of a story scene or a talk (E_Event) */
    bool roll = false;          /* the credits have begun in this scene */
    bool back = false;          /* the element drawn now is a menu's cloth or its handwriting */
    bool pattern = false;       /* the ornament beside a talk's picture in this frame */
    bool menu = false;          /* a menu background in this frame: drawn over the whole width */
    bool hasProj = false, wideProj = false;   /* wideProj: the loaded projection is proj moved into place */
    float proj[4][4] = {};
    float shift = 0;            /* of the element drawn now, 4:3 pixels */
    float mtx[10][12] = {};
    unsigned cur = 0;
    std::unordered_set<const void*> copies;   /* textures holding a copy of the whole EFB */
    /* a four-vertex 2D draw held back until its vertices are known */
    bool pend = false;
    GXPrimitive prim; GXVtxFmt fmt;
    unsigned stride = 0, have = 0, nw = 0;
    GXCompType posType; u8 posFrac = 0;
    struct W { u8 size; u64 v; } w[64];
} gW;
constexpr float kWideW = 608.f, kWideX = 76.f, kWideS = 0.75f;
constexpr uint8_t kFogMapChapter = 26;   /* fogBackdrop: chapter 25, map bmap26 */
constexpr float kWideM = kWideW / 6.f;   /* a side area, 4:3 pixels */

void wideViewport() {
    float x = gW.vp[0], w = gW.vp[2];
    if (gW.persp && w >= kWideW) {
        x -= w / 6.f, w *= 4.f / 3.f;
    } else if (gW.squeeze) {
        x += w / 8.f, w *= 0.75f;
    }
    if (!gW.stretch) x = kWideX + kWideS * (x + gW.shift), w *= kWideS;
    /* full-screen 2D: its viewport would clip it to the game's projection (0..640), so the whole
       picture is the viewport and the projection puts the 2D space in its place */
    const bool mv = gW.hasProj && !gW.persp && !gW.squeeze && !gW.stretch && gW.vp[2] >= kWideW;
    if (mv) {
        const float a = w / kWideW, b = (2.f * x + w) / kWideW - 1.f;
        float m[4][4];
        memcpy(m, gW.proj, sizeof m);
        for (int i = 0; i < 4; i++) m[0][i] *= a;
        m[0][3] += b;
        GXSetProjection(m, GX_ORTHOGRAPHIC);
        x = 0, w = kWideW;
    } else if (gW.wideProj) {
        GXSetProjection(gW.proj, gW.persp ? GX_PERSPECTIVE : GX_ORTHOGRAPHIC);
    }
    gW.wideProj = mv;
    GXSetViewport(x, gW.vp[1], w, gW.vp[3], gW.vp[4], gW.vp[5]);
}
void wideScissor() {
    s32 l = gW.sc[0], r = gW.sc[0] + gW.sc[2];
    /* a side at the 4:3 edge means "to the picture edge" (each side alone: portraits are cut at
       one side only), unless the picture has no 3D scene to show there */
    const bool cut = gW.clip || (gW.painted && gW.shift == 0.f);
    const bool open = gW.stretch || ((gW.persp || gW.scene || gW.menu) && !cut);
    l = open && l <= 0 ? 0 : (s32)std::floor(kWideX + kWideS * ((float)l + gW.shift));
    r = open && r >= (s32)kWideW ? std::max<s32>(r, (s32)kWideW) : (s32)std::ceil(kWideX + kWideS * ((float)std::min<s32>(r, (s32)kWideW) + gW.shift));
    l = std::max(l, 0), r = std::max(r, l);
    GXSetScissor((u32)l, (u32)std::max(gW.sc[1], 0), (u32)(r - l), (u32)std::max(gW.sc[3], 0));
}
unsigned compSize(GXCompType t) { return t == GX_F32 ? 4 : t == GX_U16 || t == GX_S16 ? 2 : 1; }

/* FE9_TRACE_WIDE2D=FRAMES (a step: every that many frames): the callers of every 2D draw */
void traceStack2d(GXPrimitive p, u16 n) {
#ifndef _WIN32
    static const char* t = getenv("FE9_TRACE_WIDE2D");
    if (!t || gW.persp || atoi(t) < 1 || gFrameNo % atoi(t)) return;
    void* bt[24];
    const int k = backtrace(bt, 24);
    std::string o;
    for (int i = 2; i < k && i < 18; i++) (o += ' ') += who(bt[i]);
    fprintf(stderr, "fe9-2d: f%d prim %#x n %u vp %g,%g %gx%g <-%s\n", gFrameNo, p, n, gW.vp[0], gW.vp[1], gW.vp[2], gW.vp[3], o.c_str());
#endif
}
/* true: the draw is held back (its vertex layout is a plain quad's) */
bool wideHold(GXPrimitive p, GXVtxFmt f, u16 n) {
    traceStack2d(p, n);
    if (gW.persp && gW.vp[2] >= kWideW) gW.drawn3d = true;
    if (!gW.on || gW.persp || n != 4 || (p != GX_QUADS && p != GX_TRIANGLESTRIP && p != GX_TRIANGLEFAN)) return false;
    GXVtxDescList d[32];
    GXGetVtxDescv(d);
    unsigned stride = 0;
    bool pos = false;
    for (const GXVtxDescList* i = d; i->attr != GX_VA_NULL; ++i) {
        if (i->type == GX_NONE) continue;
        if (i->type != GX_DIRECT) return false;
        GXCompCnt c;
        GXCompType t;
        u8 frac;
        GXGetVtxAttrFmt(f, i->attr, &c, &t, &frac);
        if (i->attr == GX_VA_POS) {
            if (t != GX_F32 && t != GX_S16) return false;
            stride += compSize(t) * (c == GX_POS_XYZ ? 3 : 2);
            gW.posType = t, gW.posFrac = frac;
            pos = true;
        } else if (i->attr == GX_VA_CLR0) {
            if (t != GX_RGBA8) return false;
            stride += 4;
        } else if (i->attr >= GX_VA_TEX0 && i->attr <= GX_VA_TEX7) {
            stride += compSize(t) * (c == GX_TEX_ST ? 2 : 1);
        } else {
            return false;
        }
    }
    if (!pos || !stride) return false;
    gW.pend = true, gW.prim = p, gW.fmt = f, gW.stride = stride, gW.have = gW.nw = 0;
    return true;
}
void pipeOut(unsigned size, u64 v) {
    switch (size) {
    case 1: GXParam1u8((u8)v); break;
    case 2: GXParam1u16((u16)v); break;
    case 4: GXParam1u32((u32)v); break;
    default: GXCmd1u64((u64)v); break;
    }
}
/* the held quad again beside the 4:3 picture, mirrored at its left (or right) edge and cut to the
   visible part. sx: the screen x of the four vertices */
void mirrorQuad(const float* sx, float x0, float x1, bool left) {
    const unsigned n = gW.nw / 4;
    const float* m = gW.mtx[gW.cur];
    if (gW.nw % 4 || n < 5 || gW.w[0].size != 4 || m[0] == 0.f) return;
    const float edge = left ? x0 : x1, t = kWideM / (x1 - x0);
    float u[2] = {0, 0};   /* at the edge, at the other side */
    auto word = [](const Wide::W& w) { float f; const u32 b = (u32)w.v; memcpy(&f, &b, 4); return f; };
    for (unsigned i = 0; i < 4; i++) u[std::fabs(sx[i] - edge) < 1.f ? 0 : 1] = word(gW.w[i * n + n - 2]);
    /* mirrored corners in an order that keeps the winding (back faces may be culled) */
    static const u8 kStrip[4] = {1, 0, 3, 2}, kLoop[4] = {3, 2, 1, 0};
    GXBegin(gW.prim, gW.fmt, 4);
    for (unsigned j = 0; j < 4; j++) {
        const unsigned i = gW.prim == GX_TRIANGLESTRIP ? kStrip[j] : kLoop[j];
        const bool outer = std::fabs(sx[i] - edge) >= 1.f;
        for (unsigned k = 0; k < n; k++) {
            Wide::W w = gW.w[i * n + k];
            float f = 0;
            bool set = false;
            if (k == 0 && outer) f = (edge + (left ? -kWideM : kWideM) - m[3]) / m[0], set = true;
            else if (k == n - 2 && outer) f = u[0] + (u[1] - u[0]) * t, set = true;
            if (set) { u32 b; memcpy(&b, &f, 4); w.v = b; }
            pipeOut(w.size, w.v);
        }
    }
}
/* a menu background, s times as large, so that it fills the width; cx, cy: the point that stays in place */
void scaleQuad(float s, float cx, float cy) {
    const unsigned n = gW.nw / 4;
    const float* m = gW.mtx[gW.cur];
    if (m[0] == 0.f || m[5] == 0.f) return;
    for (unsigned i = 0; i < 4; i++)
        for (unsigned k = 0; k < 2; k++) {
            const float a = k ? m[5] : m[0], b = k ? m[7] : m[3], c = k ? cy : cx;
            float f;
            u32 v = (u32)gW.w[i * n + k].v;
            memcpy(&f, &v, 4);
            f = (c + (a * f + b - c) * s - b) / a;
            memcpy(&v, &f, 4);
            gW.w[i * n + k].v = v;
        }
}
/* the held quad in three bands, with a fade to black at the top through its vertex colours: the
   tent's painted one is cut off, and the base's menu column ends in black there */
void fadeTopQuad() {
    const unsigned n = gW.nw / 4;
    const float* m = gW.mtx[gW.cur];
    auto word = [&](unsigned i, unsigned k) { float f; const u32 b = (u32)gW.w[i * n + k].v; memcpy(&f, &b, 4); return f; };
    unsigned t = 0, b = 0;   /* an upper and a lower corner */
    for (unsigned i = 1; i < 4; i++) {
        if (m[5] * word(i, 1) < m[5] * word(t, 1)) t = i;
        if (m[5] * word(i, 1) > m[5] * word(b, 1)) b = i;
    }
    const float ya = m[5] * word(t, 1) + m[7], yb = m[5] * word(b, 1) + m[7], mid = (word(t, 1) + word(b, 1)) / 2;
    const float ys[4] = {ya, 34.f, 72.f, yb};
    for (unsigned q = 0; q < 3; q++) {
        GXBegin(gW.prim, gW.fmt, 4);
        for (unsigned i = 0; i < 4; i++) {
            const bool low = m[5] * word(i, 1) > m[5] * mid;
            const float f = (ys[q + low] - ya) / (yb - ya);
            for (unsigned k = 0; k < n; k++) {
                Wide::W w = gW.w[i * n + k];
                if (k == 1 || k == n - 1) {
                    const float g = word(t, k) + (word(b, k) - word(t, k)) * f;
                    u32 v; memcpy(&v, &g, 4); w.v = v;
                } else if (k >= 3 && k < 6 && q + low < 2) w.v = 0;
                pipeOut(w.size, w.v);
            }
        }
    }
}
/* the ornament (side_pattern.cpp) as a texture: RGBA8, tiles of 4x4 */
GXTexObj* patternTex() {
    static GXTexObj obj;
    static std::vector<u8> data;
    if (data.empty()) {
        std::vector<uint8_t> rgb;
        int w = 0, h = 0;
        fe9_side_pattern(rgb, w, h);
        data.resize((size_t)w * h * 4);
        u8* o = data.data();
        for (int ty = 0; ty < h; ty += 4)
            for (int tx = 0; tx < w; tx += 4, o += 64)
                for (int i = 0; i < 16; i++) {
                    const uint8_t* p = &rgb[((size_t)(ty + i / 4) * w + tx + i % 4) * 3];
                    o[2 * i] = 0xFF, o[2 * i + 1] = p[0], o[32 + 2 * i] = p[1], o[33 + 2 * i] = p[2];
                }
        GXInitTexObj(&obj, data.data(), (u16)w, (u16)h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0, 0, 0, GX_FALSE, GX_FALSE, GX_ANISO_1);
    }
    return &obj;
}
/* the ornament left and right of a talk's picture, drawn like the held quad, the picture itself
   (same colours and blending, so it fades with it), but at rest when the picture shakes */
void sidePattern() {
    const unsigned n = gW.nw / 4;
    const float* m = gW.mtx[gW.cur];
    if (m[0] == 0.f || m[5] == 0.f) return;
    const bool painted = gW.painted;
    gW.pattern = gW.menu = true, gW.painted = false;   /* opens the scissor */
    wideScissor();
    GXLoadTexObj(patternTex(), GX_TEXMAP0);
    auto word = [&](unsigned i, unsigned k) { float f; const u32 b = (u32)gW.w[i * n + k].v; memcpy(&f, &b, 4); return f; };
    float mx = 0, my = 0, uv[2][2] = {{1e9f, -1e9f}, {1e9f, -1e9f}};   /* the picture's own range: 0..1 or texels */
    for (unsigned i = 0; i < 4; i++) {
        mx += word(i, 0) / 4, my += word(i, 1) / 4;
        for (unsigned c = 0; c < 2; c++) uv[c][0] = std::min(uv[c][0], word(i, n - 2 + c)), uv[c][1] = std::max(uv[c][1], word(i, n - 2 + c));
    }
    for (int right = 0; right < 2; right++) {
        GXBegin(gW.prim, gW.fmt, 4);
        for (unsigned i = 0; i < 4; i++) {
            const bool r = (word(i, 0) - mx) * m[0] > 0.f, b = (word(i, 1) - my) * m[5] > 0.f;
            const float x = right ? (r ? kWideW + kWideM : kWideW) : (r ? 0.f : -kWideM), y = b ? 448.f : 0.f;
            for (unsigned k = 0; k < n; k++) {
                Wide::W q = gW.w[i * n + k];
                float f = 0;
                const bool set = k < 2 || k >= n - 2;
                if (k == 0) f = (x - m[3]) / m[0];
                else if (k == 1) f = (y - m[7]) / m[5];
                else if (k == n - 2) f = uv[0][r != (right != 0)];   /* mirrored at the right */
                else f = uv[1][b];
                if (set) { u32 v; memcpy(&v, &f, 4); q.v = v; }
                pipeOut(q.size, q.v);
            }
        }
    }
    GXLoadTexObj(&gBound[0], GX_TEXMAP0);
    gW.menu = false, gW.painted = painted;
    wideScissor();
}
/* the window of a talk (window/talk2.tpl): a bar over the whole width of the 4:3 picture, two mirrored
   halves with carved wood at the outer end (24 pixels wide), which would end hard at the 4:3 edge.
   The held quad is one half: the carving goes on beside it in strips that are mirrored in turn, and
   fades out. sx: the screen x of the four vertices */
void talkBorder(const float* sx, float x0, float x1, bool left) {
    constexpr int kStrips = 3;
    constexpr float kStrip = 20.f;
    const unsigned n = gW.nw / 4;
    const float* m = gW.mtx[gW.cur];
    if (m[0] == 0.f || n != 9) return;   /* x y z, r g b a, u v */
    float u[2] = {0, 0};   /* at x0, at x1 */
    for (unsigned i = 0; i < 4; i++) {
        const u32 b = (u32)gW.w[i * n + n - 2].v;
        memcpy(&u[std::fabs(sx[i] - x1) < 1.f], &b, 4);
    }
    const float ue = left ? u[0] : u[1], ui = ue + ((left ? u[1] : u[0]) - ue) * kStrip / (x1 - x0);
    for (int s = 0; s < kStrips; s++) {
        /* a: the side towards the window, b: the outer one */
        const float dir = left ? -kStrip : kStrip, a = (left ? x0 : x1) + dir * (float)s, b = a + dir;
        GXBegin(gW.prim, gW.fmt, 4);
        for (unsigned i = 0; i < 4; i++) {
            const bool outer = (std::fabs(sx[i] - x1) < 1.f) != left;
            for (unsigned k = 0; k < n; k++) {
                u32 v = (u32)gW.w[i * n + k].v;
                const float x = ((outer ? b : a) - m[3]) / m[0], t = outer != (s % 2 != 0) ? ui : ue;
                if (k == 0) memcpy(&v, &x, 4);
                else if (k == n - 2) memcpy(&v, &t, 4);
                else if (k == 6) v = (u32)((float)v * (1.f - (float)(s + outer) / kStrips));
                pipeOut(gW.w[i * n + k].size, v);
            }
        }
    }
}
void wideRelease() {
    if (!gW.pend) return;
    gW.pend = false;
    float x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f;
    bool ok = gW.have == gW.stride * 4;
    unsigned at = 0;
    float px = 0, sx[4] = {};
    const float* m = gW.mtx[gW.cur];
    for (unsigned i = 0; i < gW.nw && ok; i++) {
        const unsigned in = at % gW.stride, cs = compSize(gW.posType);
        if (in == 0 || in == cs) {
            float f;
            if (gW.w[i].size != cs) { ok = false; break; }
            if (cs == 4) { const u32 b = (u32)gW.w[i].v; memcpy(&f, &b, 4); }
            else f = (float)(s16)gW.w[i].v / (float)(1 << gW.posFrac);
            if (in == 0) px = f;
            else {
                const float x = m[0] * px + m[1] * f + m[3], y = m[4] * px + m[5] * f + m[7];
                sx[at / gW.stride] = x;
                x0 = std::min(x0, x), x1 = std::max(x1, x), y0 = std::min(y0, y), y1 = std::max(y1, y);
            }
        }
        at += gW.w[i].size;
    }
    if (static const char* t2 = getenv("FE9_TRACE_WIDE2D"); t2 && atoi(t2) > 0 && gFrameNo % atoi(t2) == 0)
        fprintf(stderr, "fe9-2d:   box x %g..%g y %g..%g tex %ux%u\n", x0, x1, y0, y1, gW.texGens ? GXGetTexObjWidth(&gBound[0]) : 0,
                gW.texGens ? GXGetTexObjHeight(&gBound[0]) : 0);
    const bool plain = gW.texGens == 0;
    const bool copy = !plain && gBoundSet[0] && gW.copies.count(GXGetTexObjData(&gBound[0]));
    const bool full = ok && gW.vp[2] >= kWideW && x0 <= 1.f && x1 >= kWideW - 1.f;
    if (const char* t = FE9_ENV_ONCE("FE9_TRACE_WIDE"); t && gFrameNo == atoi(t) && x1 - x0 > 300.f)
        fprintf(stderr, "fe9-wide: f%d quad x %g..%g y %g..%g %s tex %ux%u%s <- %s\n", gFrameNo, x0, x1, y0, y1,
                plain ? "plain" : copy ? "copy" : "textured", plain ? 0 : GXGetTexObjWidth(&gBound[0]),
                plain ? 0 : GXGetTexObjHeight(&gBound[0]), full ? " full" : "", who(gBeginRing[(gBeginPos + 4095) % 4096].ra));
    /* wholly beside the picture */
    const bool out = ok && gW.vp[2] >= kWideW && !gW.nextFull && !gW.back && (x1 + gW.shift <= -kWideM || x0 + gW.shift >= kWideW + kWideM);
    if (const char* t = FE9_ENV_ONCE("FE9_TRACE_WIDE"); out && t && gFrameNo == atoi(t))
        fprintf(stderr, "fe9-wide: f%d outside x %g..%g y %g..%g tex %ux%u\n", gFrameNo, x0, x1, y0, y1,
                plain ? 0 : GXGetTexObjWidth(&gBound[0]), plain ? 0 : GXGetTexObjHeight(&gBound[0]));
    if (out) return;
    /* menu backgrounds: the cloth of the full-screen menus (E_BackDraw), the room or tent of the base
       (up to three pictures over each other, in the grey of the time of day; not in a story scene) */
    const bool tex2d = ok && !plain && !copy && gW.vp[2] >= kWideW && gW.nw % 4 == 0 && gW.nw / 4 >= 5 && gW.w[gW.nw - 1].size == 4;
    const bool tent = tex2d && full && gFrameNo - gW.bases <= 2 && y0 <= 1.f && y1 >= 447.f && x1 < kWideW + 1.f && gW.nw / 4 == 9 &&
                      gW.w[3].size == 1 && gW.w[3].v == gW.w[4].v && gW.w[4].v == gW.w[5].v &&
                      (gW.w[3].v != 0xFF || gFrameNo - gW.event > 2);
    const bool cloth = tex2d && full && gW.back;
    if ((tent || cloth) && !gW.menu) gW.menu = true, wideScissor();
    /* a half of the talk window, which may shake, over a 3D scene; under a painted picture with the side
       pattern or black sides it stays as in the original */
    if (tex2d && gW.drawn3d && !gW.painted && GXGetTexObjWidth(&gBound[0]) == 496 && GXGetTexObjHeight(&gBound[0]) == 152 && std::fabs(x1 - x0 - 304.f) < 1.f &&
        y1 - y0 > 150.f) {
        if (std::fabs(x0) < 48.f) talkBorder(sx, x0, x1, true);
        else if (std::fabs(x1 - kWideW) < 48.f) talkBorder(sx, x0, x1, false);
    }
    /* a menu's title bar: two mirrored halves */
    const bool bar = tex2d && !gW.painted && x1 - x0 > 303.f && x1 - x0 < 305.f && y1 - y0 > 50.f && y1 - y0 < 70.f && y0 < 60.f;
    /* the picture of a talk: the 296 lines above the window, a few pixels off when it shakes */
    const bool talk = tex2d && !gW.back && GXGetTexObjWidth(&gBound[0]) == 608 && GXGetTexObjHeight(&gBound[0]) == 296 &&
                      x1 - x0 > 600.f && std::fabs(x0) < 48.f && std::fabs(y0) < 48.f;
    /* the haze of a sandstorm or snowstorm over the 3D map: a small texture, repeated */
    const bool storm = tex2d && full && gW.drawn3d && !gW.painted && GXGetTexObjWidth(&gBound[0]) <= 128;
    /* the other pictures of a story scene: maps of the narration, places; not the epilogue's (800x448
       and 608x912, after the last chapter) and the page after the credits */
    const bool story = tex2d && full && !tent && !cloth && !storm && !gW.roll && gFrameNo - gW.event <= 2 && y0 <= 1.f &&
                       y1 >= 440.f && GXGetTexObjWidth(&gBound[0]) >= 608 && GXGetTexObjHeight(&gBound[0]) >= 448 &&
                       !(lbl_80330708[0x10] == 31 && (GXGetTexObjWidth(&gBound[0]) > 664 || GXGetTexObjHeight(&gBound[0]) > 448));
    /* the shade of the narration's map: stays a while without the map, under a white screen */
    const bool shade = tex2d && full && gFrameNo - gW.event <= 2 && GXGetTexObjWidth(&gBound[0]) == 256;
    /* menus, title, maps: the whole height */
    if ((talk || (full && !plain && !copy && !gW.nextFull && !tent && !cloth && !storm && !shade && y0 <= 1.f && y1 >= 290.f)) && !gW.painted) {
        gW.painted = true;
        wideScissor();
    }
    if ((talk || story) && fe9_side_pattern_on()) sidePattern();
    /* a fade over a painted 4:3 picture with black sides stays 4:3: white over them would be grey.
       With nothing else in the frame it keeps its width */
    const bool fade = full && plain && !gW.nextFull;
    if (fade && (gW.painted || gW.drawn3d || gW.menu)) gW.veilWide = !gW.painted || gW.pattern;
    const bool st = full && (plain || copy || storm || gW.nextFull) && !gW.stretch && !(fade && !gW.veilWide);
    gW.nextFull = false;
    if (st) { gW.stretch = true; wideViewport(); wideScissor(); }
    /* the cloth and its handwriting around the middle */
    if (gW.back && tex2d) scaleQuad(4.f / 3.f, kWideW / 2, 224.f);
    /* the tent keeps its bottom (the chest) and ends at the right picture edge; a little larger than
       needed, which hides the candle wholly behind the base's menu column */
    if (tent) {
        const float s = 1.37f;
        scaleQuad(s, (kWideW * s - kWideW - kWideM) / (s - 1.f), 448.f);
        fadeTopQuad();
        return;
    }
    if (bar && std::fabs(x0) < 1.f) mirrorQuad(sx, x0, x1, true);
    if (bar && std::fabs(x1 - kWideW) < 1.f) mirrorQuad(sx, x0, x1, false);
    GXBegin(gW.prim, gW.fmt, 4);
    for (unsigned i = 0; i < gW.nw; i++) pipeOut(gW.w[i].size, gW.w[i].v);
    if (st) { gW.stretch = false; wideViewport(); wideScissor(); }
}
void wideFrame() {
    const bool on = !strcmp(fe9_aspect(), "16:9");
    wideRelease();
    gW.scene = gW.painted = gW.drawn3d = gW.menu = gW.back = gW.pattern = false;
    if (on == gW.on) return;
    gW.on = on;
    gW.copies.clear();
    if (on) { wideViewport(); wideScissor(); }
    else {
        if (gW.wideProj) GXSetProjection(gW.proj, GX_ORTHOGRAPHIC), gW.wideProj = false;
        GXSetViewport(gW.vp[0], gW.vp[1], gW.vp[2], gW.vp[3], gW.vp[4], gW.vp[5]);
        GXSetScissor((u32)gW.sc[0], (u32)gW.sc[1], (u32)gW.sc[2], (u32)gW.sc[3]);
    }
}
} // namespace

extern "C" {
int fe9_wide(void) { return gW.on; }
/* the next draw is a layer over the whole picture (textured) */
void fe9_wide_next_full(void) { gW.nextFull = true; }
/* the picture edge of the 2D elements made from now on (WideSide); returns the old one */
int fe9_wide_anchor(int side) {
    const int o = gW.anchor;
    gW.anchor = side;
    return o;
}
/* Which picture edge a 2D element belongs to. The owner decides, when it makes its elements:
   a process (fn_8000C1CC calls fe9_wide_proc before its functions) or a window drawn by a common
   process (fe9_wide_hook). Only over the map and in battle: full-screen menus stay a block. */
enum WideSide : u8 { kLeft = 0, kMiddle, kRight, kClip /* middle, cut at the 4:3 edges */, kBySide /* battle panels */, kBack /* menu background */ };
static char gWideProc[80];
static std::unordered_map<const void*, std::string> gWideOwner;   /* FE9_TRACE_NODES */
static u32 rd32(const void* p, int o) { u32 v; memcpy(&v, (const u8*)p + o, 4); return v; }
static bool wideTrace() { return FE9_ENV_ONCE("FE9_TRACE_NODES") != nullptr; }
static bool wideMap() { return gFrameNo - gW.map <= 2; }
void fn_8009A970(void*);   /* the AutoProc draw functions with a side */
void fn_8018DE24(void*);
void fe9_wide_proc(const u8* proc) {
    if (!gW.on) return;
    gW.anchor = kMiddle;
    gWideProc[0] = 0;
    if (!proc) return;
    u32 fn = rd32(proc, 0xC) ? rd32(proc, 0xC) : rd32(proc, 0x10);
    if (rd32(proc, 0x10) == 0x80059240u || fn == 0x80059240u) {   /* AutoProc: calls +0x30, a host code word */
        fn = rd32(proc, 0x30);
        if (fn == (u32)(uintptr_t)&fn_8009A970) fn = 0x8009A970u;
        else if (fn == (u32)(uintptr_t)&fn_8018DE24) fn = 0x8018DE24u;
    }
    switch (fn) {
    case 0x8009A970u:   /* terrain, clear condition, turn */
    case 0x8008D884u:   /* E_Popup */
        gW.anchor = wideMap() ? kLeft : kClip;   /* parked beside the picture on other screens */
        break;
    case 0x8018DE24u:   /* button help */
    case 0x80091B84u:   /* E_CmdPlate: "Attack / Trainer" */
        gW.anchor = wideMap() ? kRight : kClip;
        break;
    case 0x800A82B0u:   /* E_BackDraw: the cloth behind the full-screen menus */
    case 0x800A80F0u:   /* E_BackLetter: the handwriting on it */
        gW.anchor = kBack;
        break;
    case 0x80168D3Cu:   /* E_Help: the balloon stands at its menu entry, so it goes with the menu */
        if (gFrameNo - gW.topMenu <= 2) gW.anchor = gW.topSide;
        break;
    default: break;
    }
    const u32 n = rd32(proc, 0x14);
    if (n - 0x80000000u < 0x1800000u && !memcmp(hostPtr((const void*)(uintptr_t)n), "Bases", 5)) gW.bases = gFrameNo;
    if (n - 0x80000000u < 0x1800000u && !strncmp((const char*)hostPtr((const void*)(uintptr_t)n), "E_Event", 8)) {
        if (gFrameNo - gW.event > 2) gW.roll = false;
        gW.event = gFrameNo;
    }
    if (n - 0x80000000u < 0x1800000u && !strncmp((const char*)hostPtr((const void*)(uintptr_t)n), "StaffRoll", 9)) gW.roll = true;
    if (!wideTrace()) return;
    if (n - 0x80000000u < 0x1800000u)
        snprintf(gWideProc, sizeof gWideProc, "%.20s/%x", (const char*)hostPtr((const void*)(uintptr_t)n), fn);
}
float fe9_wide_shift(void) { return !gW.on ? 0.f : gW.anchor == kLeft ? -kWideM : gW.anchor == kRight ? kWideM : 0.f; }
/* E_Menu window: s16 x, y, w, h at +0x30; the narrow command menus over the map go to their side */
static WideSide menuSide(const void* menu) {
    s16 r[4];
    memcpy(r, (const u8*)menu + 0x30, sizeof r);
    const int c = r[0] + r[2] / 2;
    /* the base's main menu (its wooden column over the whole height) keeps its margin to the picture's
       edge, and what opens beside it (Manage) goes along; the screens behind it stay in the middle */
    if (gW.on && gFrameNo - gW.bases <= 2) {
        if (r[0] == 26 && r[1] == 0 && r[2] == 148 && r[3] == 448) gW.baseMenu = gFrameNo;
        if (gFrameNo - gW.baseMenu <= 2 && r[0] < 200 && r[2] <= 180) return kLeft;
    }
    return !gW.on || !wideMap() || r[2] > 180 ? kMiddle : c > 400 ? kRight : c < 208 ? kLeft : kMiddle;
}
int fe9_wide_menu_shift(const void* menu) {
    const WideSide s = menuSide(hostPtr(menu));
    return s == kLeft ? -101 : s == kRight ? 101 : 0;
}
enum WideHook { kBattleWin = 1, kMenu, kForecast, kMapShown };
void fe9_wide_hook(int kind, const void* obj, int x) {
    if (!gW.on) return;
    if (kind == kMapShown) { gW.map = gFrameNo; return; }
    obj = hostPtr(obj);
    if (kind == kBattleWin) {
        gW.anchor = kBySide;
        if (wideTrace()) snprintf(gWideProc, sizeof gWideProc, "bt%d:%x", x, rd32(obj, 0x40));
    } else if (kind == kMenu) {
        gW.anchor = gW.topSide = menuSide(obj);
        gW.topMenu = gFrameNo;
        s16 r[4];
        memcpy(r, (const u8*)obj + 0x30, sizeof r);
        if (wideTrace()) snprintf(gWideProc, sizeof gWideProc, "menu:%d,%d:%dx%d", r[0], r[1], r[2], r[3]);
    } else if (kind == kForecast) {   /* its window: 168 wide from x + 32 */
        if (wideMap()) gW.anchor = x + 32 + 84 < 304 ? kLeft : kRight;
        if (wideTrace()) snprintf(gWideProc, sizeof gWideProc, "forecast/%d", x);
    }
}
static u8* gNewNode;
/* a node of the 2D draw list (fn_80007898): byte +6 is free, it keeps the edge */
void fe9_wide_node_new(u8* node) {
    node[6] = (u8)(gW.on ? gW.anchor : kMiddle);
    node[7] = 0;   /* free too: fe9_node_over_hole */
    gNewNode = node;
    if (FE9_ENV_ONCE("FE9_TRACE_NODES")) gWideOwner[node] = gWideProc[0] ? gWideProc : "-";
}
/* the node made last is drawn exactly over a hole of the picture below: see snapAxis */
extern "C" void fe9_node_over_hole(void) { if (gNewNode) gNewNode[7] = 1; }
/* NULL: the end of a list */
void fe9_wide_node_draw(const u8* node) {
    if (!gW.on) return;
#ifndef _WIN32
    if (static const char* t = getenv("FE9_TRACE_NODES"); t && node && atoi(t) > 0 && gFrameNo % atoi(t) == 0) {
        float x, y, x2 = 0, y2 = 0;
        memcpy(&x, node + 0x10, 4), memcpy(&y, node + 0x14, 4);
        if (node[4] <= 4) memcpy(&x2, node + 0x20, 4), memcpy(&y2, node + 0x24, 4);
        const float* m = gW.mtx[gW.cur];
        fprintf(stderr, "fe9-node: draw %s %g %g %g %g\n", gWideOwner[node].c_str(), m[0] * x + m[1] * y + m[3], m[4] * x + m[5] * y + m[7],
                m[0] * x2 + m[1] * y2 + m[3], m[4] * x2 + m[5] * y2 + m[7]);
    }
#endif
    u8 side = node ? node[6] : (u8)kMiddle;
    if (side == kBySide) {
        /* battle: the panels of the two fighters, each in its half (names and weapons above, HP
           below; they slide in from their side); effects and layers over the picture stay */
        float x, y, x2, y2;
        memcpy(&x, node + 0x10, 4), memcpy(&y, node + 0x14, 4);
        x2 = x, y2 = y;
        if (node[4] <= 4) memcpy(&x2, node + (node[4] == 2 ? 0x40 : 0x20), 4), memcpy(&y2, node + (node[4] == 2 ? 0x44 : 0x24), 4);
        const float* m = gW.mtx[gW.cur];
        const float ax = m[0] * x + m[1] * y + m[3], ay = m[4] * x + m[5] * y + m[7];
        const float bx = m[0] * x2 + m[1] * y2 + m[3], by = m[4] * x2 + m[5] * y2 + m[7];
        const float cy = (ay + by) / 2;
        const bool panel = std::fabs(bx - ax) <= 320.f && std::fabs(by - ay) <= 120.f && (cy < 110.f || cy > 340.f);
        side = !panel ? kMiddle : (ax + bx) / 2 < 304.f ? kLeft : kRight;
    }
    const float sh = side == kLeft ? -kWideM : side == kRight ? kWideM : 0.f;
    const bool clip = side == kClip, back = side == kBack;
    if (sh == gW.shift && clip == gW.clip && back == gW.back) return;
    wideRelease();
    gW.clip = clip;
    gW.back = back;
    gW.shift = sh;
    wideViewport();
    wideScissor();
}
/* the horizontal field of view of a full-screen camera (tan(half) x aspect) */
f32 fe9_wide_aspect(f32 a) { return gW.on ? a * (4.f / 3.f) : a; }
/* a full-screen camera's viewport in 4:3 space: GXProject with it gives 4:3-space positions */
void fe9_wide_vp(f32* vp) {
    if (gW.on && vp[2] >= kWideW) vp[0] -= vp[2] / 6.f, vp[2] *= 4.f / 3.f;
}
/* on: a small 2D render target that is projected back with the camera (fn_8004D5D4) holds the
   whole wide picture */
void fe9_wide_squeeze(int on) {
    gW.squeeze = on != 0;
    if (gW.on) wideViewport();
}
void fe9_GXSetViewport(f32 l, f32 t, f32 w, f32 h, f32 n, f32 f) {
    const float v[6] = {l, t, w, h, n, f};
    memcpy(gW.vp, v, sizeof v);
    if (gW.on) { wideRelease(); wideViewport(); }
    else GXSetViewport(l, t, w, h, n, f);
}
void fe9_GXGetViewportv(f32* v) { memcpy(v, gW.vp, sizeof gW.vp); }
void fe9_GXSetScissor(u32 l, u32 t, u32 w, u32 h) {
    gW.sc[0] = (s32)l, gW.sc[1] = (s32)t, gW.sc[2] = (s32)w, gW.sc[3] = (s32)h;
    if (gW.on) { wideRelease(); wideScissor(); }
    else GXSetScissor(l, t, w, h);
}
void fe9_GXGetScissor(u32* l, u32* t, u32* w, u32* h) {
    if (!gW.on) { GXGetScissor(l, t, w, h); return; }
    *l = (u32)gW.sc[0], *t = (u32)gW.sc[1], *w = (u32)gW.sc[2], *h = (u32)gW.sc[3];
}
int fe9_gfx_hide_2d;
void fe9_GXSetProjection(const void* m, GXProjectionType type) {
    if (gW.on) wideRelease();
    memcpy(gW.proj, hostPtr(m), sizeof gW.proj);
    gW.hasProj = true, gW.wideProj = false;
    if (type == GX_ORTHOGRAPHIC && fe9_gfx_hide_2d) {   /* model gallery "bmhud 0": 2D windows out of the picture */
        f32 off[4][4];
        memcpy(off, gW.proj, sizeof off);
        off[0][3] += 8.f;
        GXSetProjection(off, type);
    } else GXSetProjection(gW.proj, type);
    gW.persp = type == GX_PERSPECTIVE;
    if (!gW.on) return;
    if (gW.persp && gW.vp[2] >= kWideW) gW.scene = true;
    wideViewport();
    wideScissor();
}
void fe9_GXSetTexCopySrc(u16 l, u16 t, u16 w, u16 h) {
    if (gW.on) {
        wideRelease();
        gW.copyFull = w >= (u16)kWideW;
        if (!gW.copyFull) {
            const float a = kWideX + kWideS * l, b = kWideX + kWideS * (l + w);
            l = (u16)std::lround(a), w = (u16)std::lround(b - a);
        }
    }
    GXSetTexCopySrc(l, t, w, h);
}
void fe9_GXLoadPosMtxImm(const void* m, u32 id) {
    m = hostPtr(m);
    if (gW.on) wideRelease();
    if (id / 3 < 10) memcpy(gW.mtx[id / 3], m, sizeof gW.mtx[0]);
    GXLoadPosMtxImm((const f32(*)[4])m, id);
}
void fe9_GXSetCurrentMtx(u32 id) {
    if (gW.on) wideRelease();
    if (id / 3 < 10) gW.cur = id / 3;
    GXSetCurrentMtx(id);
}
void fe9_GXSetNumTexGens(u8 n) {
    if (gW.on) wideRelease();
    gW.texGens = n;
    GXSetNumTexGens(n);
}
}
extern "C" {
int fe9_gfx_active(void) { return gActive; }
/* mouse.cpp: the current GX projection and viewport, and the logical frame buffer size */
int fe9_gfx_camera(float* proj, float* vp, float* fb) {
    if (!gActive) return 0;
    GXGetProjectionv(proj);
    if (gW.wideProj) proj[1] = gW.proj[0][0], proj[2] = gW.proj[0][3];
    memcpy(vp, gW.vp, sizeof gW.vp);
    if (gW.persp) fe9_wide_vp(vp);   /* 16:9: positions in 4:3 space, like the mouse's */
    fb[0] = gViFbW ? (float)gViFbW : 640.f;   /* the game's render mode (fe9_gfx_vi_mode) */
    fb[1] = gViEfbH ? (float)gViEfbH : 480.f;
    return 1;
}

/* ---- 2D sprites of the draw list (fn_80009008, texture state from fn_80009728): atlas bleed ----
   A sprite cut from a texture atlas (the talk window's left / mirrored right panel half,
   window/talk2.tpl u 0..304 next to transparent columns 304..307) is drawn with bilinear
   filtering. At 1x every pixel centre samples a texel centre; above 1x the outermost pixels
   sample within half a texel of the sub-rectangle's edge and blend in the texel beyond it (a
   see-through seam where the two halves meet). fe9_sprite_uv_fix pulls the UVs of such an edge
   in by d = 0.5 (1 - 1/s) / k texels (s = EFB scale over the game's 640x480, k = 1x pixels per
   texel), which puts the outermost sample where it lies at 1x. Only edges inside the texture
   (not at 0 or the full size) move; up to s 1.1 (the default 640x480 surface) nothing moves.
   FE9_TRACE_SPRITE_UV=N logs the textured quads of frame N.

   With MSAA an edge between two pixels' centres covers a pixel in part, but the texture is still
   read once, at the centre. A portrait is a base with see-through holes and the eyes / mouth drawn
   exactly over them (fn_8007A524, fn_8007A8D8, fn_8007B1C4): such a pixel had the hole of the base
   and only half of the eyes, and the background showed as a thin line. snapAxis moves the edges of these parts
   (fe9_node_over_hole) to the pixel edges, so that they cover the pixels whose centre is inside,
   as without MSAA; the UVs go along. All other quads stay as they are. */
namespace {
int gSpriteUvMode = -1;   /* fn_80009728 (flags & 3): 0 normalised UVs, 1 texel UVs; -1 none */
float gEfbScale = 1.f;    /* fe9_gfx_frame */
float gFbScale[2] = {1.f, 1.f};   /* pixels per EFB pixel, x / y */
void updateEfbScale() {
    const AuroraWindowSize ws = aurora_get_window_size();
    const float bw = gViFbW ? (float)gViFbW : 640.f, bh = gViEfbH ? (float)gViEfbH : 480.f;
    const float s = std::min(ws.fb_width / bw, ws.fb_height / bh);
    gFbScale[0] = ws.fb_width / bw, gFbScale[1] = ws.fb_height / bh;
    /* the default 640x480 surface already scales the game's 608x448 EFB by 1.05: bleed weight
       below 2.5 %, left alone so that output stays bit-identical to the plain draw */
    gEfbScale = s > 1.1f ? s : 1.f;
}
/* one axis of a quad: the UV floats a / b at its two edges (offsets in the node), the 1x
   length of that side; unit: texels per UV unit, size: texture size in texels */
bool insetAxis(u8* buf, int a, int b, float len, float unit, float size, float s) {
    float ua, ub;
    memcpy(&ua, buf + a, 4);
    memcpy(&ub, buf + b, 4);
    const float ta = ua * unit, tb = ub * unit, span = std::fabs(tb - ta);
    if (!(span > 0.01f) || !(len > 0.01f)) return false;
    const float k = len / span;   /* 1x pixels per texel */
    float d = std::min({0.5f * (1.f - 1.f / s) / k, 0.5f, span * 0.25f});
    if (!(d > 0.f)) return false;
    const float dir = tb > ta ? 1.f : -1.f;
    const float eps = 1.f / 64.f;
    bool any = false;
    if (ta > eps && ta < size - eps) { ua += dir * d / unit; memcpy(buf + a, &ua, 4); any = true; }
    if (tb > eps && tb < size - eps) { ub -= dir * d / unit; memcpy(buf + b, &ub, 4); any = true; }
    return any;
}
float nodeF(const u8* n, int o) { float f; memcpy(&f, n + o, 4); return f; }
/* one axis of a type 1 quad: position floats at a / b, their UV floats at a + 8 / b + 8; pixel =
   k * position + c */
bool snapAxis(u8* buf, int a, int b, float k, float c) {
    const float pa = nodeF(buf, a), pb = nodeF(buf, b), ua = nodeF(buf, a + 8), ub = nodeF(buf, b + 8);
    if (k == 0.f || pa == pb) return false;
    /* a pixel whose centre lies on the edge itself (to 0.01) counts as inside at both edges: the
       base's hole may include it or not */
    const float e = k * (pb - pa) > 0 ? 0.01f : -0.01f;
    const float na = (std::ceil(k * pa + c - 0.5f - e) - c) / k, nb = (std::ceil(k * pb + c - 0.5f + e) - c) / k;
    if ((pb > pa) != (nb > na) || std::fabs(k * (nb - na)) < 0.5f) return false;   /* thinner than a pixel */
    const float du = (ub - ua) / (pb - pa);
    /* 0.02 texels inwards: that pixel then reads the part's own last texel, not the opposite edge */
    const float in = ub > ua ? 0.02f : -0.02f;
    const float va = ua + (na - pa) * du + in, vb = ub + (nb - pb) * du - in;
    memcpy(buf + a, &na, 4), memcpy(buf + b, &nb, 4);
    memcpy(buf + a + 8, &va, 4), memcpy(buf + b + 8, &vb, 4);
    return true;
}
bool snapQuad(u8* buf) {
    const float* m = gW.mtx[gW.cur];
    float p[7], vp[6];
    GXGetProjectionv(p);
    GXGetViewportv(vp);   /* as loaded: with the 16:9 move */
    if (p[0] == 0.f || m[1] != 0.f || m[4] != 0.f) return false;
    const float hx = vp[2] / 2 * gFbScale[0], hy = -vp[3] / 2 * gFbScale[1];
    const bool x = snapAxis(buf, 0x10, 0x20, hx * p[1] * m[0], hx * (p[1] * m[3] + p[2] + 1.f) + vp[0] * gFbScale[0]);
    const bool y = snapAxis(buf, 0x14, 0x24, hy * p[3] * m[5], hy * (p[3] * m[7] + p[4] - 1.f) + vp[1] * gFbScale[1]);
    return x || y;
}
} // namespace

extern "C" void fe9_sprite_uv_mode(int mode) { gSpriteUvMode = mode; }
/* node: a draw-list node of fn_80009008; buf: 0x50 bytes. Returns the memory to read the UVs
   (node + 0x18.. / 0x38..) and, for type 1, the positions from: the node itself, or buf with the
   moved ones */
extern "C" const u8* fe9_sprite_uv_fix(const u8* node, u8* buf) {
    const int type = node[4];
    if (type < 1 || type > 3 || (gSpriteUvMode != 0 && gSpriteUvMode != 1) || !gBoundSet[0]) return node;
    static const char* trace = getenv("FE9_TRACE_SPRITE_UV");
    const bool tr = trace && gFrameNo == atoi(trace);
    const float s = gEfbScale;
    const bool snap = type == 1 && node[7] == 1 && gMsaa > 1;
    if (!(s > 1.f) && !snap && !tr) return node;
    const float w = GXGetTexObjWidth(&gBound[0]), h = GXGetTexObjHeight(&gBound[0]);
    const float uu = gSpriteUvMode == 0 ? w : 1.f, uv = gSpriteUvMode == 0 ? h : 1.f;
    memcpy(buf + 0x10, node + 0x10, 0x20);   /* 0x10..0x2F: x0 y0 u0 v0 x1 y1 u1 v1 */
    if (type != 1) memcpy(buf + 0x38, node + 0x38, 0x18);
    bool moved = false;
    if (s > 1.f) {
        if (type == 1) {   /* axis-aligned: (x0 y0 u0 v0) at 0x10, (x1 y1 u1 v1) at 0x20 */
            moved |= insetAxis(buf, 0x18, 0x28, std::fabs(nodeF(node, 0x20) - nodeF(node, 0x10)), uu, w, s);
            moved |= insetAxis(buf, 0x1C, 0x2C, std::fabs(nodeF(node, 0x24) - nodeF(node, 0x14)), uv, h, s);
        } else {
            /* four corners (x y u v) at 0x10, 0x30, 0x40, 0x20, drawn in that order: an
               axis-aligned UV rectangle has corner 0 opposite corner 3 (0x20); each corner's u / v
               moves toward the opposite side's when it lies on an inner edge */
            static const int kCorner[4] = {0x10, 0x30, 0x40, 0x20};
            float minU = 1e30f, maxU = -1e30f, minV = 1e30f, maxV = -1e30f;
            for (int c : kCorner) {
                minU = std::min(minU, nodeF(node, c + 8)); maxU = std::max(maxU, nodeF(node, c + 8));
                minV = std::min(minV, nodeF(node, c + 12)); maxV = std::max(maxV, nodeF(node, c + 12));
            }
            auto dist = [&](int a, int b) {
                const float dx = nodeF(node, a) - nodeF(node, b), dy = nodeF(node, a + 4) - nodeF(node, b + 4);
                return std::sqrt(dx * dx + dy * dy);
            };
            /* side lengths: the corners 0-1 / 0-2 span one axis each in a rectangle */
            const float l01 = dist(0x10, 0x30), l02 = dist(0x10, 0x40);
            const float du01 = std::fabs(nodeF(node, 0x38) - nodeF(node, 0x18)) * uu;
            const float lenU = du01 > 0.01f ? l01 : l02, lenV = du01 > 0.01f ? l02 : l01;
            /* the axis inset on a scratch pair {min, max}, then mapped onto the corners */
            u8 pair[8];
            float dU[2] = {0, 0}, dV[2] = {0, 0};
            memcpy(pair, &minU, 4); memcpy(pair + 4, &maxU, 4);
            if (insetAxis(pair, 0, 4, lenU, uu, w, s)) {
                dU[0] = nodeF(pair, 0) - minU; dU[1] = nodeF(pair, 4) - maxU;
            }
            memcpy(pair, &minV, 4); memcpy(pair + 4, &maxV, 4);
            if (insetAxis(pair, 0, 4, lenV, uv, h, s)) {
                dV[0] = nodeF(pair, 0) - minV; dV[1] = nodeF(pair, 4) - maxV;
            }
            for (int c : kCorner) {
                float u = nodeF(node, c + 8), v = nodeF(node, c + 12);
                if (u == minU && dU[0] != 0.f) { u += dU[0]; moved = true; }
                else if (u == maxU && dU[1] != 0.f) { u += dU[1]; moved = true; }
                if (v == minV && dV[0] != 0.f) { v += dV[0]; moved = true; }
                else if (v == maxV && dV[1] != 0.f) { v += dV[1]; moved = true; }
                memcpy(buf + c + 8, &u, 4);
                memcpy(buf + c + 12, &v, 4);
            }
        }
    }
    if (snap) moved |= snapQuad(buf);
    if (tr)
        fprintf(stderr, "fe9: sprite uv f%d type %d mode %d tex %gx%g s %.3f xy (%g %g)-(%g %g) uv (%g %g)-(%g %g) -> (%g %g)-(%g %g)%s\n",
                gFrameNo, type, gSpriteUvMode, w, h, s, nodeF(node, 0x10), nodeF(node, 0x14), nodeF(node, 0x20),
                nodeF(node, 0x24), nodeF(node, 0x18), nodeF(node, 0x1C), nodeF(node, 0x28), nodeF(node, 0x2C),
                nodeF(buf, 0x18), nodeF(buf, 0x1C), nodeF(buf, 0x28), nodeF(buf, 0x2C), moved ? " moved" : "");
    return moved ? buf : node;
}

/* main thread: window events (returns 0 when the window was closed) */
int fe9_gfx_pump(void) {
    if (!gActive) return 1;
    std::lock_guard lk{gGfx};
    const AuroraEvent* ev = aurora_update();
    for (; ev && ev->type != AURORA_NONE; ++ev) {
        if (ev->type == AURORA_EXIT) return 0;
        if (ev->type == AURORA_SDL_EVENT) fe9_input_event(&ev->sdl);
    }
    fe9_input_main_tick();   /* P7: keyboard / controllers -> PAD (input.cpp) */
    fe9_mods_main_tick();    /* F2: HD / original textures (mods.cpp) */
    return 1;
}

/* ---- stores to the write-gather pipe (os_min.cpp fault emulation, fe9/wgpipe.h) ---- */
static std::string gPipeTrace;
static bool pipeTraceOn() {
    static const char* t = getenv("FE9_TRACE_PIPE");
    return t && gFrameNo >= atoi(t);
}
void fe9_wgpipe_write(unsigned size, unsigned long long v) {
    if (!gActive) return;
    if (pipeTraceOn() && gPipeTrace.size() < 600) {
        char b[24];
        snprintf(b, sizeof b, size == 1 ? "%02llx" : size == 2 ? " %04llx " : " %08llx ", v);
        gPipeTrace += b;
    }
    gPipeWrites++;
    gPipeBytes += size;
    gBytesSinceBegin += size;
    if (gW.pend) {
        if (gW.nw < 64) gW.w[gW.nw++] = {(u8)size, v};
        gW.have += size;
        if (gW.have >= gW.stride * 4) wideRelease();
        return;
    }
    pipeOut(size, v);
}

/* EFB of the frame being drawn to a PNG at its end (any thread; FE9_PAD_CTL "shot") */
void fe9_gfx_request_shot(const char* path) {
    std::lock_guard lk{gGfx};
    gShotRequest = path;
}

/* the EFB of the frame being drawn, without menu windows, to fn on a thread of its own (any thread) */
extern "C++" void fe9_gfx_request_picture(const std::string& key, fe9_picture_fn fn) {
    std::lock_guard lk{gPictureLock};
    if (gActive) gPictures.push_back({key, fn});
}

/* EFB of the current frame to a PNG (read back over the next frames; gx_test.cpp) */
bool fe9_gfx_capture(const char* path) {
    if (!gActive) return false;
    std::lock_guard lk{gGfx};
    captureNow(1000000 + gFrameNo, path);
    pollShots(true);
    return true;
}

/* ---- frame pacing statistics (FE9_FRAME_STATS=1): host time between game frames, a
   histogram per 600 frames and the process CPU time in that window ---- */
static void frameStats(bool final) {
    static const bool on = getenv("FE9_FRAME_STATS") != nullptr;
    if (!on) return;
    using clk = std::chrono::steady_clock;
    static clk::time_point last;
    static unsigned hist[7], n;
    static double sum, worst;
    static double cpu0 = -1;
    static clk::time_point win0;
    auto now = clk::now();
    if (cpu0 < 0) {
        cpu0 = processCpuSeconds();
        win0 = now;
    }
    if (!final && last.time_since_epoch().count()) {
        double ms = std::chrono::duration<double, std::milli>(now - last).count();
        static const double edge[6] = {14, 18, 22, 35, 50, 100};
        int b = 0;
        while (b < 6 && ms >= edge[b]) b++;
        hist[b]++;
        n++;
        sum += ms;
        if (ms > worst) worst = ms;
        /* frames over 45 ms by number. FE9_SHOT frames show up two frames after the shot: the
           PNG is encoded on the game thread (~65 ms at 1920x1440), the periodic spike of the
           test runs; the app without FE9_SHOT has none */
        if (ms > 45.0) fprintf(stderr, "fe9-frames: long frame %d: %.1f ms\n", gFrameNo, ms);
    }
    last = now;
    if ((n >= 600 || final) && n) {
        double cpu = processCpuSeconds();
        double wall = std::chrono::duration<double>(now - win0).count();
        fprintf(stderr,
                "fe9-frames: %u frames to %d: mean %.2f ms (%.1f fps), worst %.1f ms; <14 %u, 14-18 %u, 18-22 %u, "
                "22-35 %u, 35-50 %u, 50-100 %u, >100 %u; CPU %.0f%%\n",
                n, gFrameNo, sum / n, 1000.0 * n / sum, worst, hist[0], hist[1], hist[2], hist[3], hist[4], hist[5],
                hist[6], wall > 0 ? 100.0 * (cpu - cpu0) / wall : 0.0);
        memset(hist, 0, sizeof hist);
        n = 0;
        sum = worst = 0;
        cpu0 = cpu;
        win0 = now;
    }
}

/* ---- frame boundary (VIFlush, os_dol.cpp) ---- */
extern "C" void fe9_snd_output_stop(void);
extern "C" void fe9_vi_wait(void);   /* os_dol.cpp */
void fe9_gfx_frame(void) {
    if (!gActive) return;
    frameStats(false);
    std::unique_lock lk{gGfx};
    if (gInFrame && shotFrame(gFrameNo)) {
        char name[512];
        snprintf(name, sizeof name, "%s/shot_%d.png", getenv("FE9_SHOT_DIR") ? getenv("FE9_SHOT_DIR") : ".", gFrameNo);
        captureNow(gFrameNo, name);
    }
    if (gInFrame && !gShotRequest.empty()) {   /* fe9_gfx_request_shot (pad_dol.cpp FE9_PAD_CTL) */
        captureNow(gFrameNo, gShotRequest);
        if (FE9_ENV_ONCE("FE9_TRACE_FRAMES")) fprintf(stderr, "fe9-gfx: shot at frame %d: %s\n", gFrameNo, gShotRequest.c_str());
        gShotRequest.clear();
    }
    if (gInFrame) {
        std::vector<PictureRequest> want;
        {
            std::lock_guard pl{gPictureLock};
            want.swap(gPictures);
        }
        static int sKey = 1 << 30;   /* apart from the frame numbers of the screenshots */
        for (const PictureRequest& r : want) capturePicture(sKey++, r);
    }
    if (gInFrame) aurora_end_frame();
    gInFrame = aurora_begin_frame();
    /* Minimised (or no surface): Aurora begins no frame and would keep every GX command until the
       window is back; one frame then drew all of them, from memory freed long ago, and overflowed
       its buffers (abort). The game waits here instead, one retrace at a time and without gGfx (the
       main thread needs it for the event that ends this); sound, timers and quitting go on.
       Only with a window: headless runs never wait. */
    while (!gInFrame && aurora_get_window()) {
        lk.unlock();
        fe9_vi_wait();
        lk.lock();
        gInFrame = aurora_begin_frame();
    }
    wideFrame();
    updateEfbScale();   /* fe9_sprite_uv_fix: the window / surface may have been resized */
    fe9_mods_frame(gFrameNo);   /* F2 / FE9_TEX_FLIP (mods.cpp) */
    fe9_crash_frame(gFrameNo);   /* crash reports name the frame; FE9_CRASH_TEST */
    if (gFrameNo % 30 == 0) fe9_crash_handlers();   /* SDL / Dawn / Metal may replace them later */
    /* a gallery film takes a picture every other frame: wait for each, the stream keeps one */
    if (!gShots.empty()) pollShots(FE9_ENV_ONCE("FE9_BM_GALLERY") != nullptr);
    ++gFrameNo;
    if (FE9_ENV_ONCE("FE9_TRACE_FRAMES") && gFrameNo % 60 == 0)
        fprintf(stderr, "fe9: aurora frame %d (pipe writes %lu, GXBegin %lu, arrays %lu/%lu)\n", gFrameNo, gPipeWrites,
                gBegins, gArrNew, gArrSets);
    if (const char* q = FE9_ENV_ONCE("FE9_QUIT_FRAME"); q && gFrameNo >= atoi(q)) {
        fprintf(stderr, "fe9: FE9_QUIT_FRAME %d reached\n", gFrameNo);
        frameStats(true);
        fe9_snd_output_stop();
        pollShots(true);
        fflush(NULL);
        _exit(0);
    }
}
int fe9_gfx_frame_no(void) { return gFrameNo; }
} /* extern "C" */

/* ---- vertex arrays: GXSetArray with the GameCube signature, deferred to the next draw ---- */
namespace {
struct PendArr { const void* data; u8 stride; bool dirty; };
PendArr gPend[GX_VA_MAX_ATTR];
bool gPendAny;
std::map<uintptr_t, int> gBases;   /* array base -> last frame it was set */
std::mutex gArrMu;                 /* gBases: draws and frees come from different game threads */
u32 arraySize(const void* p) {
    /* Aurora uploads [p, p+size) for every array change: an upper bound, cut at the next
       array base below (an array cannot reach into the next one) and the end of MEM1 */
    constexpr u32 kCap = 0x40000;
    const uintptr_t a = (uintptr_t)p;
    u32 size = kCap;
    const uintptr_t memEnd = FE9_WIN_BASE + FE9_MEM1_HI;
    if (a >= FE9_WIN_BASE + FE9_MEM1_LO && a < memEnd && memEnd - a < size) size = (u32)(memEnd - a);
    return size;
}
void flushArrays() {
    if (!gPendAny) return;
    gPendAny = false;
    for (int i = 0; i < GX_VA_MAX_ATTR; i++) {
        PendArr& a = gPend[i];
        if (!a.dirty) continue;
        a.dirty = false;
        u32 size = 0;
        if (a.data) {
            std::lock_guard lk{gArrMu};
            size = arraySize(a.data);
            const uintptr_t p = (uintptr_t)a.data;
            auto it = gBases.lower_bound(p + (a.stride ? a.stride : 1));
            while (it != gBases.end() && it->second < gFrameNo - 1) it = gBases.erase(it);   /* stale */
            if (it != gBases.end() && it->first - p < size) size = (u32)(it->first - p);
        }
        GXSetArray((GXAttr)i, a.data, size, a.stride, false);
    }
}
} // namespace

/* Before the game frees a heap block (fn_800C53B0; p == NULL: a new heap is laid over old memory,
   fn_800C4F30 / fn_800C50FC). The game frees models in the middle of a frame, and a new model often
   gets the same memory at once. Two things then stretched meshes across the screen for a frame:
   * Aurora reads vertex arrays, matrices and textures on its own thread, a little after the game
     issued the draw. On a busy CPU it read the block after it had been filled again. So the free
     waits for the draws issued before it.
   * The array bases of the old model (this or the previous frame) cut the arrays of the new one
     short (flushArrays). So they are forgotten here. */
extern "C" void fe9_gfx_mem_free(const void* p, u32 size) {
    if (!gActive) return;
    const uintptr_t lo = (uintptr_t)p;
    AuroraGXWaitDraws();
    std::lock_guard lk{gArrMu};
    if (!p) gBases.clear();
    else gBases.erase(gBases.lower_bound(lo), gBases.lower_bound(lo + size));
}
/* Before the game skins a model into its vertex buffer p (fn_8006D378). The game poses the next
   frame's models right after it drew this one, still before the frame boundary, and into the
   buffers it just drew from. Aurora reads those a little later on its own thread: on a busy CPU
   it got the next pose, and with battle models the plain one, before battlemodels.cpp had made
   the rider bigger. The riders in the unit lists changed size from frame to frame. So the skin
   waits for the draws of this frame, if one of them used the buffer. */
extern "C" void fe9_gfx_skin_write(const void* p) {
    if (!gActive) return;
    {
        std::lock_guard lk{gArrMu};
        auto it = gBases.find((uintptr_t)p);
        if (it == gBases.end() || it->second != gFrameNo) return;
    }
    AuroraGXWaitDraws();
}
extern "C" {
void fe9_GXSetArray(GXAttr attr, const void* data, u8 stride) {
    gArrSets++;
    if ((unsigned)attr >= GX_VA_MAX_ATTR) return;
    data = hostPtr(data);
    PendArr& a = gPend[attr];
    if (a.data != data || a.stride != stride) gArrNew++;
    a = {data, stride, true};
    gPendAny = true;
    if (data) {
        std::lock_guard lk{gArrMu};
        if (gBases.size() > 200000) gBases.clear();
        gBases[(uintptr_t)data] = gFrameNo;
    }
}
void fe9_GXBegin(GXPrimitive p, GXVtxFmt f, u16 n) {
    gBegins++;
    gBeginRing[(gBeginPos + 4095) % 4096].bytes = (u32)gBytesSinceBegin;
    gBeginRing[gBeginPos % 4096] = {__builtin_return_address(0), (u8)p, (u8)f, n, 0, gFrameNo};
    gBeginPos++;
    gBytesSinceBegin = 0;
    if (const char* t = FE9_ENV_ONCE("FE9_TRACE_BEGIN"); t && gFrameNo >= atoi(t)) {
        if (!gPipeTrace.empty()) fprintf(stderr, "fe9:   pipe %s\n", gPipeTrace.c_str());
        gPipeTrace.clear();
        fprintf(stderr, "fe9: begin f%d prim %#x fmt %d n %u <- %s\n", gFrameNo, p, f, n, who(__builtin_return_address(0)));
    }
    if (gW.pend) wideRelease();
    flushArrays();
    if (wideHold(p, f, n)) return;
    GXBegin(p, f, n);
}
/* 16:9, chapter 23: the opening's camera sees a little past the far edge of the sea (top right).
   The sea is one flat sheet over the empty background and its texture coordinates come from the
   position, so the same sheet goes on beyond that edge: drawn right after the game's own, with its
   state and matrices, from the edge's own two corners (no seam, no overlap). The size is read from
   the loaded mesh. docs/port/WIDESCREEN.md */
constexpr uint8_t kSeaMapChapter = 24;   /* chapter 23, map bmap24 */
static void seaBeyondEdge(const void* list, u32 nbytes) {
    if (!gW.on || lbl_80330708[0x10] != kSeaMapChapter || !gW.persp || gW.vp[2] < kWideW || gW.texGens != 3) return;
    const PendArr& pos = gPend[GX_VA_POS];
    if (!lbl_8036730C || !pos.data || pos.stride != 6) return;
    auto be16 = [](const u8* p) { return (u16)(p[0] << 8 | p[1]); };
    const u8* part = (const u8*)hostPtr((const void*)(uintptr_t)lbl_8036730C);
    const u8* dl = (const u8*)hostPtr(list);
    u32 desc, own;   /* native words (the game's structures are converted at load) */
    memcpy(&desc, part + 0x10, 4);
    memcpy(&own, part + 0x14, 4);
    if (own != (u32)(uintptr_t)list || (desc & 0x0FFFFFFF) != 0x4600) return;   /* 16-bit indices: position, normal, texture */
    int x0 = 32767, x1 = -32768, z0 = 32767, y = 0;
    bool any = false;
    for (u32 i = 0; i + 3 <= nbytes && dl[i];) {
        const u32 n = be16(dl + i + 1);
        i += 3;
        if (i + n * 6 > nbytes) return;
        for (u32 k = 0; k < n; k++, i += 6) {
            const u8* v = (const u8*)pos.data + be16(dl + i) * 6;
            const int vx = (s16)be16(v), vy = (s16)be16(v + 2), vz = (s16)be16(v + 4);
            if (any && vy != y) return;   /* not a flat sheet: not the sea */
            any = true, y = vy;
            x0 = std::min(x0, vx), x1 = std::max(x1, vx), z0 = std::min(z0, vz);
        }
    }
    if (!any || x1 - x0 < 8192) return;
    /* Aurora reads both on its own thread, later: kept, and the same bytes for the whole map */
    alignas(32) static u8 sPos[8 * 6], sList[64];
    constexpr int kFar = 12000;
    const int xs[4] = {std::max(x0 - kFar, -32768), x0, x1, std::min(x1 + kFar, 32767)};
    u8 np[sizeof sPos];
    for (int i = 0; i < 8; i++) {
        const int c[3] = {xs[i / 2], y, i & 1 ? std::max(z0 - kFar, -32768) : z0};
        for (int k = 0; k < 3; k++) np[i * 6 + k * 2] = (u8)(c[k] >> 8), np[i * 6 + k * 2 + 1] = (u8)c[k];
    }
    if (memcmp(np, sPos, sizeof np) != 0) {
        AuroraGXWaitDraws();
        memcpy(sPos, np, sizeof np);
        memset(sList, 0, sizeof sList);
        sList[0] = (u8)(GX_TRIANGLESTRIP | (dl[0] & 7)), sList[2] = 8;
        for (int i = 0; i < 8; i++) sList[3 + i * 6 + 1] = (u8)i;   /* normal and texture index 0, as in the game's list */
    }
    GXSetArray(GX_VA_POS, sPos, sizeof sPos, 6, false);
    GXCallDisplayList(sList, sizeof sList);
    gPend[GX_VA_POS].dirty = true, gPendAny = true;   /* the game's array again for the next draw */
}
/* the buffer often arrives as a 32-bit game address (callers declare the allocator's result as
   a pointer while it returns a 32-bit word) */
void fe9_GXBeginDisplayList(void* list, u32 size) {
    flushArrays();
    GXBeginDisplayList(const_cast<void*>(hostPtr(list)), size);
}
void fe9_GXCallDisplayList(const void* list, u32 nbytes) {
    if (const char* t = FE9_ENV_ONCE("FE9_TRACE_DL"); t && gFrameNo >= atoi(t)) {
        const u8* b = (const u8*)hostPtr(list);
        fprintf(stderr, "fe9: calldl f%d %p n %#x [%02x %02x %02x %02x %02x %02x %02x %02x] <- %s\n", gFrameNo, list, nbytes,
                b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7], who(__builtin_return_address(0)));
    }
    flushArrays();
    /* the light of a spell over a battle: a unit quad model scaled to 800x600 around the middle of
       the 2D screen, wider than 4:3 but not as wide as the picture */
    const float* m = gW.mtx[gW.cur];
    if (gW.persp && gW.vp[2] >= kWideW) gW.drawn3d = true;
    const bool veil = gW.on && gW.scene && !gW.painted && !gW.persp && !gW.stretch && gW.vp[2] >= kWideW && nbytes <= 64 &&
                      m[3] - m[0] / 2 <= 0.f && m[3] + m[0] / 2 >= kWideW && m[7] - m[5] / 2 <= 0.f && m[7] + m[5] / 2 >= 448.f;
    if (veil) { gW.stretch = true; wideViewport(); wideScissor(); }
    GXCallDisplayList(hostPtr(list), nbytes);
    if (veil) { gW.stretch = false; wideViewport(); wideScissor(); }
    seaBeyondEdge(list, nbytes);
}

/* EFB copies to textures: Aurora names a copy by its destination pointer and finds it again
   from GXInitTexObj's data pointer, which the shim widens (hostPtr); the game hands the
   destination over as a 32-bit game address (the item menu's weapon-triangle disc, map
   minimaps, battle backdrops), so widen it the same way */
void fe9_GXCopyTex(void* dest, GXBool clear) {
    if (FE9_ENV_ONCE("FE9_TRACE_COPY"))
        fprintf(stderr, "fe9: GXCopyTex f%d %p -> %p clear %d <- %s\n", gFrameNo, dest, hostPtr(dest), clear,
                who(__builtin_return_address(0)));
    if (gW.on) {
        wideRelease();
        if (gW.copyFull) gW.copies.insert(hostPtr(dest));
        else gW.copies.erase(hostPtr(dest));
    }
    GXCopyTex(const_cast<void*>(hostPtr(dest)), clear);
}

/* GXInitFogAdjTable is not in Aurora (SDK algorithm, lib GXPixel.c) */
void fe9_GXInitFogAdjTable(GXFogAdjTable* table, u16 width, const f32 proj[4][4]) {
    f32 nearZ, sideX;
    if (proj[3][3] == 0.0f) {
        nearZ = proj[2][3] / (proj[2][2] - 1.0f);
        sideX = nearZ / proj[0][0];
    } else {
        sideX = 1.0f / proj[0][0];
        nearZ = 1.7320508f * sideX;
    }
    const f32 iw = 2.0f / width;
    for (u32 i = 0; i < 10; i++) {
        f32 xi = (f32)((i + 1) * 32) * iw * sideX;
        f32 r = sqrtf(1.0f + (xi * xi) / (nearZ * nearZ));
        table->r[i] = (u16)((u32)(r * 256.0f) & 0xFFF);
    }
}

/* ---- texture objects ---- */
void fe9_GXInitTexObj(void* o, const void* data, u16 w, u16 h, GXTexFmt fmt, GXTexWrapMode ws, GXTexWrapMode wt,
                      GXBool mip) {
    switch ((int)fmt) {   /* depth copy formats: Aurora has no converter; same texel sizes */
    case 0x11: fmt = GX_TF_I8; break;      /* GX_TF_Z8 */
    case 0x13: fmt = GX_TF_IA8; break;     /* GX_TF_Z16 */
    case 0x16: fmt = GX_TF_RGBA8; break;   /* GX_TF_Z24X8 */
    default: break;
    }
    const void* hp = hostPtr(data);
    if (FE9_ENV_ONCE("FE9_TRACE_TEX") || (hp && ((uintptr_t)hp < FE9_WIN_BASE + FE9_MEM1_LO || (uintptr_t)hp >= FE9_WIN_BASE + FE9_MEM1_HI))) {
        static int n;
        if (n++ < 20 || FE9_ENV_ONCE("FE9_TRACE_TEX"))
            fprintf(stderr, "fe9: GXInitTexObj %p data %p (%#lx) %ux%u fmt %d wrap %d/%d <- %s\n", o, data,
                    (unsigned long)((uintptr_t)hp - FE9_WIN_BASE), w, h, (int)fmt, ws, wt, who(__builtin_return_address(0)));
    }
    texInit(o, keyOf(1, (uintptr_t)hp, w, h, (int)fmt, (int)ws, (int)wt, (int)mip),
            [&](GXTexObj* t) { GXInitTexObj(t, hp, w, h, fmt, ws, wt, mip); }, true);
}
void fe9_GXInitTexObjCI(void* o, const void* data, u16 w, u16 h, GXCITexFmt fmt, GXTexWrapMode ws,
                        GXTexWrapMode wt, GXBool mip, u32 tlutName) {
    if (FE9_ENV_ONCE("FE9_TRACE_TEX"))
    {
        unsigned mx = 0;
        if ((int)fmt == 9)
            for (unsigned k = 0; k < (unsigned)w * h; k++) mx = std::max<unsigned>(mx, ((const u8*)hostPtr(data))[k]);
        fprintf(stderr, "fe9: GXInitTexObjCI %p data %p %ux%u fmt %d tlut %u max index %u <- %s\n", o, hostPtr(data), w, h,
                (int)fmt, tlutName, mx, who(__builtin_return_address(0)));
    }
    const void* hp = hostPtr(data);
    texInit(o, keyOf(2, (uintptr_t)hp, w, h, (int)fmt, (int)ws, (int)wt, (int)mip, tlutName),
            [&](GXTexObj* t) { GXInitTexObjCI(t, hp, w, h, fmt, ws, wt, mip, tlutName); }, true);
}
void fe9_GXInitTexObjLOD(void* o, GXTexFilter minf, GXTexFilter magf, f32 minLod, f32 maxLod, f32 bias,
                         GXBool clamp, GXBool edge, GXAnisotropy aniso) {
    texInit(o, keyOf(3, texKey(objPtr(o)), (int)minf, (int)magf, fbits(minLod), fbits(maxLod), fbits(bias), (int)clamp,
                     (int)edge, (int)aniso),
            [&](GXTexObj* t) { GXInitTexObjLOD(t, minf, magf, minLod, maxLod, bias, clamp, edge, aniso); });
}
void fe9_GXInitTexObjFilter(void* o, GXTexFilter minf, GXTexFilter magf) {
    texInit(o, keyOf(4, texKey(objPtr(o)), (int)minf, (int)magf),
            [&](GXTexObj* t) { GXInitTexObjFilter(t, minf, magf); });
}
/* the game has rewritten the picture of a texture object in place: Aurora uploads it again */
void fe9_tex_rewritten(void* o) {
    GXTexObj* t = tex(o);
    GXInitTexObjData(t, GXGetTexObjData(t));
}
void fe9_GXLoadTexObj(void* o, GXTexMapID id) {
    GXTexObj* t = tex(o);
    if ((unsigned)id < 8) { gBound[id] = *t; gBoundSet[id] = true; }
    if (const char* lf = FE9_ENV_ONCE("FE9_TRACE_LOADTEX"); lf && gFrameNo == atoi(lf) && getenv("FE9_DUMP_TEXDIR")) {
        static std::unordered_set<const void*> sDumped;   /* raw texel data, once per address */
        const void* d = GXGetTexObjData(t);
        const u32 tw = GXGetTexObjWidth(t), th = GXGetTexObjHeight(t);
        const int tf = (int)GXGetTexObjFmt(t);
        const u32 bpp4 = tf == 0 || tf == 8 || tf == 14 ? 1 : tf == 1 || tf == 2 || tf == 9 ? 2 : tf == 6 ? 8 : 4;
        if (d && sDumped.insert(d).second) {
            char path[512];
            snprintf(path, sizeof path, "%s/tex_%lx_%ux%u_f%d.bin", getenv("FE9_DUMP_TEXDIR"), (unsigned long)(uintptr_t)d, tw,
                     th, tf);
            if (FILE* f = fopen(path, "wb")) {
                fwrite(d, 1, ((tw + 7) & ~7u) * ((th + 7) & ~7u) * bpp4 / 2, f);
                fclose(f);
            }
        }
    }
    if (const char* lf = FE9_ENV_ONCE("FE9_TRACE_LOADTEX"); lf && gFrameNo == atoi(lf))
        fprintf(stderr, "fe9: loadtex f%d %p data %p %ux%u fmt %d map %d <- %s\n", gFrameNo, o, GXGetTexObjData(t),
                GXGetTexObjWidth(t), GXGetTexObjHeight(t), (int)GXGetTexObjFmt(t), id, who(__builtin_return_address(0)));
    if (FE9_ENV_ONCE("FE9_TRACE_TEX"))
        fprintf(stderr, "fe9: GXLoadTexObj %p -> %p data %p map %d <- %s\n", o, (void*)t, GXGetTexObjData(t), id,
                who(__builtin_return_address(0)));
    GXLoadTexObj(t, id);
}
GXBool fe9_GXGetTexObjMipMap(const void* o) { return GXGetTexObjMipMap(texc(o)); }
GXTexFmt fe9_GXGetTexObjFmt(const void* o) { return GXGetTexObjFmt(texc(o)); }
u16 fe9_GXGetTexObjHeight(const void* o) { return GXGetTexObjHeight(texc(o)); }
u16 fe9_GXGetTexObjWidth(const void* o) { return GXGetTexObjWidth(texc(o)); }
void* fe9_GXGetTexObjData(const void* o) { return GXGetTexObjData(texc(o)); }
GXTexFilter fe9_GXGetTexObjMinFilt(const void* o) { return GXGetTexObjMinFilt(texc(o)); }
void fe9_GXInitTlutObj(void* o, const void* data, GXTlutFmt fmt, u16 n) {
    data = hostPtr(data);
    o = (void*)objPtr(o);
    const uint64_t key = keyOf(5, (uintptr_t)data, (int)fmt, n);
    bool fresh;
    const uint32_t idx = gTlut.intern(key, &fresh);
    TlutRec* r = &gTlut[idx];
    GCHandle* h = (GCHandle*)o;
    h->magic = kTlutMagic;
    h->index = idx;
    h->key = (uint32_t)key;
    if (FE9_ENV_ONCE("FE9_TRACE_TEX"))
        fprintf(stderr, "fe9: GXInitTlutObj %p data %p fmt %d n %u first %02x%02x %02x%02x <- %s\n", o, data, (int)fmt, n,
                ((const u8*)data)[0], ((const u8*)data)[1], ((const u8*)data)[2], ((const u8*)data)[3],
                who(__builtin_return_address(0)));
    GXInitTlutObj(&r->obj, data, fmt, n);
    r->data = data;
    r->n = n;
}
/* The game may load a CI texture before its palette (fn_800117B0: GXLoadTexObj, then
   GXLoadTlut; the console reads TMEM at draw time). Aurora binds the palette when the texture
   is loaded: reload the CI textures that use this TLUT (face eyes / mouths were black). */
void fe9_GXLoadTlut(const void* o, u32 idx) {
    if (FE9_ENV_ONCE("FE9_TRACE_TEX")) {
        const TlutRec* r = tlutc(o);
        fprintf(stderr, "fe9: GXLoadTlut %p idx %u data %p n %u <- %s\n", o, idx, r->data, r->n, who(__builtin_return_address(0)));
    }
    GXLoadTlut(&tlutc(o)->obj, idx);
    for (int m = 0; m < 8; m++) {
        if (!gBoundSet[m]) continue;
        int f = (int)GXGetTexObjFmt(&gBound[m]);
        if ((f == GX_TF_C4 || f == GX_TF_C8 || f == GX_TF_C14X2) && GXGetTexObjTlut(&gBound[m]) == idx)
            GXLoadTexObj(&gBound[m], (GXTexMapID)m);
    }
}
void* fe9_GXGetTlutObjData(const void* o) { return (void*)tlutc(o)->data; }
u16 fe9_GXGetTlutObjNumEntries(const void* o) { return tlutc(o)->n; }
} /* extern "C" */

/* ---- GameCube SDK functions Aurora does not have (the game links them directly) ---- */
extern "C" {
/* FIFO objects (GameCube GXFifoObj, 0x80 bytes: base @0, top @4, size @8, 32-bit addresses).
   Aurora runs its own command FIFO; the game only reads base/size back in its frame-abort
   path (fn_8006DFD8 / text_8006DA98) and re-initialises a FIFO there. */
void fe9_GXInitFifoBase(void* fifo, void* base, u32 size) {
    if (!fifo) return;
    u32* f = (u32*)hostPtr(fifo);
    const uintptr_t b = (uintptr_t)hostPtr(base);
    f[0] = b >= FE9_WIN_BASE ? (u32)(b - FE9_WIN_BASE) : 0;
    f[1] = f[0] ? f[0] + size - 4 : 0;
    f[2] = size;
}
void* GXGetFifoBase(const GXFifoObj* fifo) {
    if (!fifo) return nullptr;
    u32 b = ((const u32*)hostPtr(fifo))[0];
    return b ? FE9_WII(b) : nullptr;
}
u32 GXGetFifoSize(const GXFifoObj* fifo) { return fifo ? ((const u32*)hostPtr(fifo))[2] : 0; }
/* read/write pointers: the game passes 32-bit slots (struct fields) */
void fe9_GXGetFifoPtrs(const void*, void* rd, void* wr) {
    if (rd) *(u32*)rd = 0;
    if (wr) *(u32*)wr = 0;
}
u32 GXGetOverflowCount(void) { return 0; }
void GXAbortFrame(void) {}
/* performance counters: nothing to count */
void GXSetGPMetric(u32, u32) {}
void GXClearGPMetric(void) {}
void GXReadGPMetric(u32* c0, u32* c1) {
    if (c0) *c0 = 0;
    if (c1) *c1 = 0;
}
void GXReadXfRasMetric(u32* xfWaitIn, u32* xfWaitOut, u32* rasBusy, u32* clocks) {
    for (u32* p : {xfWaitIn, xfWaitOut, rasBusy, clocks})
        if (p) *p = 0;
}
/* EFB z readback: the depth under the sun, for its lens flare (fn_8016632C, the only linked
   caller; the flare fades out while something stands in front of the sun). The value comes from a
   capture of an earlier frame. Where depth cannot be read back (4x MSAA) it is the far plane: only
   the sun's position decides, as if nothing stood in front of it */
void GXPeekZ(u16 x, u16 y, u32* z) {
    static AuroraReadbackStream stream;
    static u32 last = 0xFFFFFF;
    if (gActive && gMsaa <= 1) {
        if (!stream) stream = AuroraReadbackCreateStream();
        AuroraReadbackDest d{0, &last, sizeof last, GX_FALSE};
        AuroraReadbackGet(stream, &d, 1);
        const AuroraReadbackPeekRequest rq{0, AURORA_READBACK_PEEK_Z, x, y};
        if (!AuroraReadbackCapturePeeks(stream, &rq, 1)) last = 0xFFFFFF;
    }
    if (z) *z = last;
}

/* 4x4 matrices: Aurora's mtx has only the 3x4 set and C_MTXPerspective/Ortho/Frustum */
typedef f32 M44[4][4];
void PSMTX44Copy(const M44 src, M44 dst) {
    if (src != dst) memcpy(dst, src, sizeof(M44));
}
void PSMTX44Concat(const M44 a, const M44 b, M44 ab) {
    M44 t;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            t[i][j] = a[i][0] * b[0][j] + a[i][1] * b[1][j] + a[i][2] * b[2][j] + a[i][3] * b[3][j];
    memcpy(ab, t, sizeof t);
}
void PSMTX44MultVec(const M44 m, const f32* src, f32* dst) {
    f32 x = src[0], y = src[1], z = src[2];
    f32 w = m[3][0] * x + m[3][1] * y + m[3][2] * z + m[3][3];
    w = 1.0f / w;
    dst[0] = (m[0][0] * x + m[0][1] * y + m[0][2] * z + m[0][3]) * w;
    dst[1] = (m[1][0] * x + m[1][1] * y + m[1][2] * z + m[1][3]) * w;
    dst[2] = (m[2][0] * x + m[2][1] * y + m[2][2] * z + m[2][3]) * w;
}
/* Gauss-Jordan with partial pivoting (SDK C_MTX44Inverse); returns 0 for a singular matrix */
u32 C_MTX44Inverse(const M44 src, M44 inv) {
    f32 a[4][8];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) {
            a[i][j] = src[i][j];
            a[i][j + 4] = i == j ? 1.0f : 0.0f;
        }
    for (int c = 0; c < 4; c++) {
        int p = c;
        for (int r = c + 1; r < 4; r++)
            if (fabsf(a[r][c]) > fabsf(a[p][c])) p = r;
        if (a[p][c] == 0.0f) return 0;
        if (p != c)
            for (int k = 0; k < 8; k++) std::swap(a[p][k], a[c][k]);
        const f32 d = 1.0f / a[c][c];
        for (int k = 0; k < 8; k++) a[c][k] *= d;
        for (int r = 0; r < 4; r++)
            if (r != c) {
                const f32 f = a[r][c];
                for (int k = 0; k < 8; k++) a[r][k] -= f * a[c][k];
            }
    }
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) inv[i][j] = a[i][j + 4];
    return 1;
}
} /* extern "C" */

/* ---- GXColor / GXColorS10 arguments ----
   The SDK passes these small structs by value; on the PPC EABI a struct argument travels by
   reference, so m2c drafts (and their host prototypes `void GXSetTevColor(s32, void*)`) pass
   the address. On arm64 both arrive in the same general register: the colour itself (4 or 8
   bytes) or a 64-bit host pointer. A pointer into the game window (game stacks and data live
   there) or into host memory has a non-zero high word that no GXColor in a register has
   (clang zero-extends the 32-bit load); GXColorS10 components are 11-bit, so its high half
   (b, a) never looks like a window/host address either. */
namespace {
#ifdef FE9_LOWWIN
/* Linux (window at 0): a by-value colour and a window pointer both have a zero high word. The
   pointers are (P4_GFX.md) the address of a copy on the caller's stack (a game thread's stack in
   host memory, or a host thread's), host globals of the executable, or widened statics; a value
   in MEM1 range stays a colour (alpha 0x80..0x82 is common, the game passes no MEM1 colours by
   address). */
__attribute__((noinline)) bool argIsPtr(uint64_t v) {
    /* host thread stacks / mmap memory (0x00007Fxx_xxxxxxxx). Not any non-zero high word: a
       GXColorS10 by value fills all 8 bytes (b | a << 16 in the high word, s10 components) */
    if (v >> 32) return (v >> 40) == 0x7F;
    const uintptr_t sp = (uintptr_t)__builtin_frame_address(0);
    if (v >= sp && v < sp + 0x10000) return true;            /* a copy in the caller's frame */
    if (v >= 0x40000000u && v < 0x48000000u) return true;   /* host globals (executable) */
    if (v >= FE9_WIDE_LO && v < FE9_WIDE_HI) return true;   /* widened statics */
    static const bool mem1 = getenv("FE9_COLOR_MEM1") != nullptr;   /* diagnostic */
    if (mem1 && v >= FE9_MEM1_LO && v < FE9_MEM1_HI) return true;
    return false;
}
#else
bool argIsPtr(uint64_t v) {
    const uint64_t hi = v >> 32;
    return hi == (FE9_WIN_BASE >> 32) || (hi >= 1 && hi <= 0x2) || (hi >= 0x6000 && hi < 0x7000);
}
#endif
/* FE9_TRACE_COLOR=F0[-F1]: every colour argument in that frame range with its caller */
bool colorTrace() {
    static const char* spec = getenv("FE9_TRACE_COLOR");
    if (!spec) return false;
    int a = atoi(spec), b = strchr(spec, '-') ? atoi(strchr(spec, '-') + 1) : a;
    return gFrameNo >= a && gFrameNo <= b;
}
GXColor colorArg(uint64_t v) {
    GXColor c;
    if (argIsPtr(v)) {
        memcpy(&c, (const void*)v, 4);
    } else {
        const uint32_t lo = (uint32_t)v;
        memcpy(&c, &lo, 4);
    }
    return c;
}
#define COLOR_TRACE(name, id, v)                                                                                   \
    if (colorTrace()) {                                                                                            \
        GXColor c_ = colorArg(v);                                                                                  \
        fprintf(stderr, "fe9: f%d %s %d %02x%02x%02x%02x%s <- %s\n", gFrameNo, name, (int)(id), c_.r, c_.g, c_.b, c_.a, \
                argIsPtr(v) ? " (by address)" : "", who(__builtin_return_address(0)));                               \
    }
GXColorS10 colorS10Arg(uint64_t v) {
    GXColorS10 c;
    memcpy(&c, argIsPtr(v) ? (const void*)v : (const void*)&v, 8);
    return c;
}
/* 16:9, chapter 25: the opening's camera looks past the end of the scenery (top left, 2 % of the
   picture for 3 s). Everything far away there has the colour of the fog, so the empty background
   gets it too, before the map is drawn. Only this map: elsewhere the background shows on purpose
   (the dark gateway of chapter 18) or through the sea (chapter 3). docs/port/WIDESCREEN.md */
void fogBackdrop(GXFogType type, GXColor k) {
    if (!gW.on || type == GX_FOG_NONE || lbl_80330708[0x10] != kFogMapChapter) return;
    if (!gW.persp || gW.vp[2] < kWideW || gW.drawn3d || gW.painted || gFrameNo - gW.map > 2) return;
    if (FE9_ENV_ONCE("FE9_TEST_VOID")) return;
    wideRelease();
    GXClear(GX_TRUE, GX_FALSE, GX_FALSE, k, 0xFFFFFF);
}
}
extern "C" {
void fe9_GXSetCopyClear(uint64_t c, u32 z) { 
    COLOR_TRACE("SetCopyClear", z, c)
    GXColor k = colorArg(c);
    if (FE9_ENV_ONCE("FE9_TEST_VOID")) k.r = 255, k.g = 0, k.b = 255;   /* where nothing is drawn (map edges) */
    GXSetCopyClear(k, z);
}
void fe9_GXSetTevColor(GXTevRegID id, uint64_t c) { COLOR_TRACE("SetTevColor", id, c) GXSetTevColor(id, colorArg(c)); }
void fe9_GXSetTevColorS10(GXTevRegID id, uint64_t c) { GXSetTevColorS10(id, colorS10Arg(c)); }
void fe9_GXSetTevKColor(GXTevKColorID id, uint64_t c) { COLOR_TRACE("SetTevKColor", id, c) GXSetTevKColor(id, colorArg(c)); }
void fe9_GXSetFog(GXFogType type, f32 startz, f32 endz, f32 nearz, f32 farz, uint64_t c) {
    fogBackdrop(type, colorArg(c));
    GXSetFog(type, startz, endz, nearz, farz, colorArg(c));
}
void fe9_GXSetFogColor(uint64_t c) { GXSetFogColor(colorArg(c)); }
void fe9_GXSetChanAmbColor(GXChannelID ch, uint64_t c) { COLOR_TRACE("SetChanAmbColor", ch, c) GXSetChanAmbColor(ch, colorArg(c)); }
void fe9_GXSetChanMatColor(GXChannelID ch, uint64_t c) { COLOR_TRACE("SetChanMatColor", ch, c) GXSetChanMatColor(ch, colorArg(c)); }
void fe9_GXInitLightColor(GXLightObj* lt, uint64_t c) { GXInitLightColor((GXLightObj*)hostPtr(lt), colorArg(c)); }
} /* extern "C" */

extern "C" {
/* fn_80202A18: unnamed in symbols.txt, the 0x54-byte function after PSMTXMultVec in the SDK's
   mtxvec order (MultVec, [MultVecArray dead-stripped], MultVecSR): PSMTXMultVecSR. Callers
   (fn_800661A8, text_80067058) pass (mtx, src, dst) for direction vectors. */
void fn_80202A18(const f32 m[3][4], const Vec* src, Vec* dst) { C_MTXMultVecSR(m, src, dst); }
}
