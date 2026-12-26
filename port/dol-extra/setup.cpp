/* setup.cpp: the pages the app shows in its window before the game starts (docs/port/RELEASE.md,
 * "First start"):
 *   1. "Set up your game"     when no usable disc is stored (fe9_app_setup returned none): the disc and, on
 *      the first start, the mod folder (an HD texture pack; optional)
 *   2. the HD fonts, button icons and battle models are made at once, without a question, on the
 *      first start (settings.ini mods.setup unset; modbuild.cpp), or
 *      "A mod should be rebuilt"  after an update that changed what the builder makes
 * They run on the main thread in a small window, with Aurora frames of their own
 * (gx_aurora.cpp fe9_gfx_setup_frame); no game code has run yet. Afterwards the window becomes the
 * game's (size, fullscreen) and the texture packs are loaded, so new mods need no restart.
 * Automated runs (fe9_app_automated) never show them.
 *
 * Also here: the light look of these pages, which the mod builder's window in the game uses too.
 * Fonts come from the system (nothing is shipped for it), else the package's, else ImGui's own.
 */
#include <imgui.h>
#include <imgui_internal.h>

#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_video.h>
#include <aurora/aurora.h>

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <string>
#include <thread>
#include <unistd.h>

#include "fe9/mods.h"
#include "fe9/setup.h"
#include "fe9/update.h"

extern "C" {
int fe9_app_mode(void);                          /* app_mac.cpp */
int fe9_app_automated(void);
int fe9_gfx_setup_frame(void (*draw)(void));     /* gx_aurora.cpp */
}

namespace fe9ui {
namespace {
ImFont* gFonts[kFonts];
float gFooterX;

constexpr ImU32 kBack = IM_COL32(27, 38, 62, 255), kPanel = IM_COL32(250, 248, 243, 255),
                kInk = IM_COL32(28, 33, 46, 255), kGrey = IM_COL32(88, 94, 110, 255),
                kLine = IM_COL32(198, 196, 188, 255), kWhite = IM_COL32(255, 255, 255, 255),
                kAccent = IM_COL32(38, 84, 156, 255), kAccentHi = IM_COL32(52, 103, 182, 255),
                kAccentLo = IM_COL32(28, 66, 126, 255), kHover = IM_COL32(232, 239, 250, 255),
                kPress = IM_COL32(214, 226, 245, 255), kErr = IM_COL32(150, 32, 28, 255),
                kErrBack = IM_COL32(252, 232, 228, 255), kGood = IM_COL32(36, 122, 66, 255),
                kGoodHi = IM_COL32(46, 142, 80, 255), kGoodLo = IM_COL32(26, 98, 52, 255);

ImVec4 v4(ImU32 c) { return ImGui::ColorConvertU32ToFloat4(c); }
float density() {
    SDL_Window* w = aurora_get_window();
    float d = w ? SDL_GetWindowPixelDensity(w) : 1.f;
    return d > 0.f ? d : 1.f;
}
}  // namespace

float testScale(void) {
    static const float s = getenv("FE9_SETUP_SCALE") ? (float)atof(getenv("FE9_SETUP_SCALE")) : 0.f;
    return s >= 1.f && s <= 4.f ? s : 0.f;
}
float scale(void) {
    if (float t = testScale(); t > 0.f) return t;
    SDL_Window* w = aurora_get_window();
    float s = w ? SDL_GetWindowDisplayScale(w) / density() : 1.f;
    return s < 1.f ? 1.f : s > 4.f ? 4.f : s;
}

void initFonts(void) {
    ImFontAtlas* at = ImGui::GetIO().Fonts;
    ImGui::GetIO().FontDefault = at->AddFontDefault();   /* the overlay menu's, as before */
    static const struct { const char *regular, *bold; } files[] = {
#if defined(_WIN32)
        /* as on the Mac; Segoe UI has taller lines, so its letters are smaller at the same size */
        {"C:/Windows/Fonts/arial.ttf", "C:/Windows/Fonts/arialbd.ttf"},
        {"C:/Windows/Fonts/segoeui.ttf", "C:/Windows/Fonts/seguisb.ttf"},
#elif defined(__APPLE__)
        {"/System/Library/Fonts/Supplemental/Arial.ttf", "/System/Library/Fonts/Supplemental/Arial Bold.ttf"},
        {"/System/Library/Fonts/Helvetica.ttc", "/System/Library/Fonts/Helvetica.ttc"},
#else
        /* Liberation Sans has the metrics of Arial: the pages look as on the Mac */
        {"/usr/share/fonts/liberation/LiberationSans-Regular.ttf",
         "/usr/share/fonts/liberation/LiberationSans-Bold.ttf"},
        {"/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
         "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf"},
        {"/usr/share/fonts/truetype/liberation2/LiberationSans-Regular.ttf",
         "/usr/share/fonts/truetype/liberation2/LiberationSans-Bold.ttf"},
        {"/usr/share/fonts/liberation-sans/LiberationSans-Regular.ttf",
         "/usr/share/fonts/liberation-sans/LiberationSans-Bold.ttf"},
        {"/usr/share/fonts/liberation-sans-fonts/LiberationSans-Regular.ttf",
         "/usr/share/fonts/liberation-sans-fonts/LiberationSans-Bold.ttf"},
        {"/usr/share/fonts/noto/NotoSans-Regular.ttf", "/usr/share/fonts/noto/NotoSans-Bold.ttf"},
        {"/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf", "/usr/share/fonts/truetype/noto/NotoSans-Bold.ttf"},
        {"/usr/share/fonts/TTF/DejaVuSans.ttf", "/usr/share/fonts/TTF/DejaVuSans-Bold.ttf"},
        {"/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"},
#endif
    };
    std::string reg, bold;
    for (auto& f : files)
        if (access(f.regular, R_OK) == 0) {
            reg = f.regular;
            bold = access(f.bold, R_OK) == 0 ? f.bold : f.regular;
            break;
        }
    if (reg.empty()) reg = bold = fe9_modbuild_font();
    static const ImWchar ranges[] = {0x20, 0x17F, 0x2010, 0x2026, 0};
    static const float px[kFonts] = {22.f, 19.f, 22.f, 37.f};
    for (int i = 0; i < kFonts; i++) {
        ImFontConfig c;
        c.RasterizerDensity = density();
        c.SizePixels = px[i] * scale();
        const std::string& f = i >= Heading ? bold : reg;
        gFonts[i] = f.empty() ? nullptr : at->AddFontFromFileTTF(f.c_str(), c.SizePixels, &c, ranges);
        if (!gFonts[i]) gFonts[i] = at->AddFontDefault(&c);
    }
}

Look::Look() {
    ImGuiStyle& st = ImGui::GetStyle();
    old = new ImGuiStyle(st);
    const float s = scale();
    st = ImGuiStyle();
    ImGui::StyleColorsLight(&st);
    st.WindowPadding = ImVec2(0, 0);
    st.FramePadding = ImVec2(16 * s, 9 * s);
    st.ItemSpacing = ImVec2(10 * s, 7 * s);
    st.ItemInnerSpacing = ImVec2(10 * s, 6 * s);
    st.IndentSpacing = 34 * s;
    st.ScrollbarSize = 14 * s;
    st.WindowBorderSize = 0;
    st.WindowRounding = st.ChildRounding = 10 * s;
    st.ChildBorderSize = 0;
    st.FrameRounding = 6 * s;
    st.FrameBorderSize = s;
    st.DisabledAlpha = 0.45f;
    auto& c = st.Colors;
    c[ImGuiCol_Text] = v4(kInk);
    c[ImGuiCol_TextDisabled] = v4(kGrey);
    c[ImGuiCol_WindowBg] = c[ImGuiCol_ChildBg] = v4(kPanel);
    c[ImGuiCol_Border] = v4(kLine);
    c[ImGuiCol_FrameBg] = v4(kWhite);
    c[ImGuiCol_FrameBgHovered] = v4(kHover);
    c[ImGuiCol_FrameBgActive] = v4(kPress);
    c[ImGuiCol_CheckMark] = v4(kAccent);
    c[ImGuiCol_NavCursor] = v4(kAccentHi);
    ImGui::PushFont(gFonts[Body]);   /* null: the default font */
}
Look::~Look() {
    ImGui::PopFont();
    ImGui::GetStyle() = *(ImGuiStyle*)old;
    delete (ImGuiStyle*)old;
}

void beginPanel(const char* title, bool wholeWindow) {
    const float s = scale();
    const ImVec2 ds = ImGui::GetIO().DisplaySize;
    const ImGuiWindowFlags fl = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings;
    const ImVec2 size(std::min(880 * s, ds.x - 24 * s), std::min(596 * s, ds.y - 24 * s));
    if (wholeWindow) {
        ImGui::PushStyleColor(ImGuiCol_WindowBg, kBack);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.f);
        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(ds);
        ImGui::Begin("##setup", nullptr, fl);
        ImGui::PopStyleVar();
        ImGui::PopStyleColor();
        ImGui::SetCursorPos(ImVec2((ds.x - size.x) * 0.5f, (ds.y - size.y) * 0.5f));
    } else {
        ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(0, 0), ds, IM_COL32(0, 0, 0, 120));
        ImGui::SetNextWindowPos(ImVec2(ds.x * 0.5f, ds.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
        ImGui::SetNextWindowSize(size);
        ImGui::Begin("##modbuild", nullptr, fl);
    }
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(36 * s, 28 * s));
    ImGui::BeginChild("panel", size, ImGuiChildFlags_AlwaysUseWindowPadding, ImGuiWindowFlags_NoScrollbar);
    ImGui::PopStyleVar();
    ImGui::PushFont(gFonts[Title]);
    ImGui::TextUnformatted(title);
    ImGui::PopFont();
    gap(4);
    /* the content scrolls when the window is small; the footer stays */
    ImGui::BeginChild("content", ImVec2(0, -(ImGui::GetFrameHeight() + 22 * s)), ImGuiChildFlags_NavFlattened);
}
void beginFooter(void) {
    const float s = scale();
    ImGui::EndChild();
    const ImVec2 p = ImGui::GetCursorScreenPos();
    const float w = ImGui::GetContentRegionAvail().x;
    ImGui::GetWindowDrawList()->AddLine(ImVec2(p.x, p.y), ImVec2(p.x + w, p.y), kLine, s);
    ImGui::SetCursorPosY(ImGui::GetWindowHeight() - 28 * s - ImGui::GetFrameHeight());
    gFooterX = ImGui::GetCursorPosX() + w;
}
void endPanel(void) {
    ImGui::Dummy(ImVec2(0, 0));   /* the footer moved the cursor */
    ImGui::EndChild();
    ImGui::End();
}

void gap(float units) { ImGui::Dummy(ImVec2(0, units * scale())); }
void text(const char* s) {
    ImGui::PushTextWrapPos(0.f);
    ImGui::TextUnformatted(s);
    ImGui::PopTextWrapPos();
}
void path(const char* s) {
    const float w = ImGui::GetContentRegionAvail().x;
    std::string t = s;
    for (const char* p = s; *p && ImGui::CalcTextSize(t.c_str()).x > w;) {
        do p++; while ((*p & 0xC0) == 0x80);   /* whole UTF-8 characters */
        t = std::string("...") + p;
    }
    ImGui::TextUnformatted(t.c_str());
}
void hint(const char* s) {
    ImGui::PushFont(gFonts[Small]);
    ImGui::PushStyleColor(ImGuiCol_Text, kGrey);
    text(s);
    ImGui::PopStyleColor();
    ImGui::PopFont();
}
void heading(const char* s) {
    ImGui::PushFont(gFonts[Heading]);
    ImGui::TextUnformatted(s);
    ImGui::PopFont();
}
void error(const char* s) {
    const float k = scale();
    ImGui::PushStyleColor(ImGuiCol_ChildBg, kErrBack);
    ImGui::PushStyleColor(ImGuiCol_Text, kErr);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(14 * k, 10 * k));
    ImGui::PushID(s);
    ImGui::BeginChild("error", ImVec2(0, 0), ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysUseWindowPadding);
    text(s);
    ImGui::EndChild();
    ImGui::PopID();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor(2);
}
void progress(const char* name, float f, const char* state, bool failed) {
    const float s = scale(), w = ImGui::GetContentRegionAvail().x, x = ImGui::GetCursorPosX();
    ImGui::TextUnformatted(name);
    ImGui::SameLine(x + w - ImGui::CalcTextSize(state).x);
    ImGui::PushStyleColor(ImGuiCol_Text, failed ? kErr : kGrey);
    ImGui::TextUnformatted(state);
    ImGui::PopStyleColor();
    const ImVec2 p = ImGui::GetCursorScreenPos();
    const float h = 8 * s, r = h * 0.5f;
    f = f < 0.f ? 0.f : f > 1.f ? 1.f : f;
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(p, ImVec2(p.x + w, p.y + h), IM_COL32(222, 220, 212, 255), r);
    if (f > 0.f) dl->AddRectFilled(p, ImVec2(p.x + std::max(h, w * f), p.y + h), failed ? kErr : kAccent, r);
    ImGui::Dummy(ImVec2(w, h + 8 * s));
}
bool button(const char* label, ButtonKind kind) {
    const bool ok = kind == Found, pr = kind != Secondary;
    ImGui::PushStyleColor(ImGuiCol_Button, ok ? kGood : pr ? kAccent : kWhite);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ok ? kGoodHi : pr ? kAccentHi : kHover);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ok ? kGoodLo : pr ? kAccentLo : kPress);
    ImGui::PushStyleColor(ImGuiCol_Text, pr ? kWhite : kInk);
    ImGui::PushStyleColor(ImGuiCol_Border, ok ? kGood : pr ? kAccent : IM_COL32(150, 152, 160, 255));
    const ImGuiStyle& st = ImGui::GetStyle();
    const float tick = ImGui::GetFontSize() * 0.8f;   /* drawn: not every system font has one */
    ImVec2 size(0, 0);
    if (ok) {
        size.x = ImGui::CalcTextSize(label, nullptr, true).x + 2 * st.FramePadding.x + tick + st.ItemInnerSpacing.x;
        ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(1.f, 0.5f));
    }
    const bool hit = ImGui::Button(label, size);
    if (ok) {
        ImGui::PopStyleVar();
        const ImVec2 a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
        ImGui::RenderCheckMark(ImGui::GetWindowDrawList(), ImVec2(a.x + st.FramePadding.x, (a.y + b.y - tick) * 0.5f),
                               ImGui::GetColorU32(kWhite), tick);
    }
    if (kind == Primary) ImGui::SetItemDefaultFocus();
    ImGui::PopStyleColor(5);
    return hit;
}
bool footerButton(const char* label, ButtonKind kind) {
    const float w = ImGui::CalcTextSize(label, nullptr, true).x + 2 * ImGui::GetStyle().FramePadding.x;
    const ImVec2 p = ImGui::GetCursorPos();
    gFooterX -= w;
    ImGui::SetCursorPosX(gFooterX);
    const bool hit = button(label, kind);
    gFooterX -= ImGui::GetStyle().ItemSpacing.x;
    ImGui::SetCursorPos(p);
    return hit;
}
bool footerLeft(const char* label) {
    const ImVec2 p = ImGui::GetCursorPos();
    const bool hit = button(label, Secondary);
    ImGui::SetCursorPos(p);
    return hit;
}

bool autoPress(const char* what) {
    struct Seen { int last = -2, frames = 0; };
    static std::map<std::string, Seen> seen;
    const char* e = getenv("FE9_MODBUILD_AUTO");
    if (!e || !strstr(e, what)) return false;
    Seen& s = seen[what];
    const int now = ImGui::GetFrameCount();
    if (now - s.last > 1) s.frames = 0;   /* shown again */
    s.last = now;
    const char* d = getenv("FE9_MODBUILD_AUTO_DELAY");
    if (++s.frames != (d && *d ? atoi(d) : 300)) return false;
    fprintf(stderr, "fe9-setup: FE9_MODBUILD_AUTO presses %s\n", what);
    return true;
}
}  // namespace fe9ui

namespace {
/* the file dialog and the check of the chosen disc, off the main thread */
std::atomic<int> gPick{0};   /* 0 idle, 1 dialog / check running, 2 result ready */
std::mutex gPickLock;
int gPickRc;
std::string gPickRoot, gPickErr;

void pickDisc(bool folder) {
    if (gPick.exchange(1)) return;
    std::thread([folder] {
        std::string root, err;
        int rc = fe9_app_pick_disc(folder, root, err);
        {
            std::lock_guard<std::mutex> g(gPickLock);
            gPickRc = rc, gPickRoot = root, gPickErr = err;
        }
        gPick = 2;
    }).detach();
}

std::string gDiscError, gDisc;   /* gDisc: chosen and checked, stored with Start */
const char* gRoot;
bool modsPageDue();

/* true = Start pressed with a usable disc (gRoot) */
bool discPage() {
    if (gPick.load() == 2) {
        std::lock_guard<std::mutex> g(gPickLock);
        gPick = 0;
        if (gPickRc > 0) gDisc = gPickRoot, gDiscError.clear();
        if (gPickRc < 0) gDiscError = gPickErr;
    }
    const bool busy = gPick.load() != 0 || fe9_modbuild_choosing();   /* one dialog at a time */
    fe9ui::beginPanel("Set up your game", true);
    fe9ui::heading("Your game disc");
    fe9ui::hint("Your own copy of Fire Emblem: Path of Radiance for the GameCube (US release, GFEE01): a disc image (.iso, "
                ".gcm, .ciso, .gcz, .rvz or .wia) or the folder of an extracted disc. It is only read, never changed.");
    if (!gDisc.empty()) fe9ui::path(gDisc.c_str());
    ImGui::BeginDisabled(busy);
    bool image = gDisc.empty() ? fe9ui::button("Choose Disc Image...", fe9ui::Primary)
                               : fe9ui::button("Disc found", fe9ui::Found);   /* pressed: choose another one */
    ImGui::SameLine();
    const bool folder = fe9ui::button("Choose Extracted Folder...", fe9ui::Secondary);
    ImGui::EndDisabled();
    if (!gDiscError.empty()) fe9ui::error(gDiscError.c_str());
    if (modsPageDue()) {   /* the first start; later in the mod menu */
        fe9ui::gap(14);
        ImGui::BeginDisabled(gPick.load() != 0);
        fe9_modbuild_folder_row();
        ImGui::EndDisabled();
    }
    fe9ui::beginFooter();
    ImGui::BeginDisabled(busy || gDisc.empty());
    const bool go = fe9ui::footerButton("Start", gDisc.empty() ? fe9ui::Blue : fe9ui::Primary);
    ImGui::EndDisabled();
    if (fe9ui::footerLeft("Quit")) {
        fe9_update_clean_exit();
        fflush(nullptr);
        _exit(0);
    }
    bool done = false;
    if (!busy) {
        image |= gDisc.empty() && fe9ui::autoPress("disc");
        if (image || folder) pickDisc(folder && !image);
        else if (!gDisc.empty() && (go || fe9ui::autoPress("start"))) {
            gRoot = fe9_app_use_disc(gDisc);
            done = true;
        }
    }
    fe9ui::endPanel();
    return done;
}

bool (*gPage)(void);
bool gDone;
void drawPage() {
    if (!ImGui::GetCurrentContext() || !GImGui->WithinFrameScope) return;
    fe9ui::Look look;
    if (!gDone) gDone = gPage();
}
void runPage(bool (*page)(void)) {
    gPage = page;
    gDone = false;
    while (!gDone) {
        if (!fe9_gfx_setup_frame(drawPage)) {
            fprintf(stderr, "fe9-setup: window closed\n");
            fe9_modbuild_stop();
            fe9_update_clean_exit();
            fflush(nullptr);
            _exit(0);
        }
        SDL_Delay(4);
    }
}
bool modsPageDue() {
    const char* s = fe9_setting("mods.setup");
    return !(s && *s) && !getenv("FE9_NO_MODS_SETUP");
}
bool rebuildPageDue() { return !getenv("FE9_NO_MODS_SETUP") && fe9_modbuild_outdated(); }
}  // namespace

extern "C" {
/* is there something to set up before the game (host_main.cpp)? */
int fe9_setup_needed(int noDisc) {
    const char* g = getenv("FE9_GFX");
    const bool window = g && *g && strcmp(g, "off") && strcmp(g, "0") && strncmp(g, "offscreen", 9);
    return fe9_app_mode() && !fe9_app_automated() && window && (noDisc || modsPageDue() || rebuildPageDue());
}
const char* fe9_setup_disc(void) {
    gDiscError = fe9_app_disc_error();
    if (!gDiscError.empty()) gDiscError = "The disc used last time cannot be used any more. " + gDiscError;
    fprintf(stderr, "fe9-setup: page: disc\n");
    runPage(discPage);
    return gRoot;
}
void fe9_setup_mods(void) {
    const bool first = modsPageDue();
    if (!first && !rebuildPageDue()) return;
    fprintf(stderr, "fe9-setup: page: %s\n", first ? "first build" : "rebuild mods");
    runPage(first ? fe9_modbuild_setup_page : fe9_modbuild_outdated_page);
    fprintf(stderr, "fe9-setup: done\n");
}
}
