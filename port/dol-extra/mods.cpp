/* mods.cpp: texture packs (docs/port/MODS.md), a reduced copy of the FE10 port's mod layer.

   <user dir>/mods/<mod>/              (FE9_MODS_DIR overrides the mods folder)
     mod.ini                           optional: [mod] name, priority (higher wins)
     textures/<category>/tex1_*.png    Aurora replacement files (Dolphin naming)

   Categories: portraits, illustrations, icons, labels, fonts, other (any other subfolder of
   textures/ counts as "other"). Every (mod, category) pair is one Aurora ReplacementGroup,
   registered while the category is set to hd and the mod is on.

   settings.ini (flat keys, app_mac.cpp):
     textures.<category> = hd | original     (default hd)
     mods.<mod>          = on | off          (default on)
   F2 flips every category between HD and original (and saves it), like the FE10 port.
   FE9_MODS=off loads no mods; FE9_TEX_FLIP=N[,M...] presses F2 at those game frames (tests).
   FE9_TEX_DUMP=DIR (gx_aurora.cpp): Aurora writes every texture it binds without a
   replacement to DIR/texture_dumps/tex1_*.dds (used to check tools/mods/texkeys.py).

   Overlay menu (F1, controller Back/Guide; input.cpp): Dear ImGui window "PoR Mods" with the
   pages Graphics, Textures, Mods, Speed, Game rules, Controls. Every
   change is saved to settings.ini at once. FE9_MENU=1 opens it at start; FE9_MENU_ONLY=<page>
   opens only that page (screenshots). FE9_SET_AT="F:key=value;..." changes a setting at
   frame F (tests of live switches).

   Graphics (settings.ini):
     graphics.resolution = window | 1 | 2 | 3 | 4   internal resolution: the window's pixels
                           (Retina, default) or a multiple of the game's 608x448 frame; live
     graphics.msaa = 1 | 4, graphics.anisotropy = 1 | 4 | 16   at start
     graphics.vsync = on | off (default on)          live; off while turbo / a fast scene runs
     graphics.aspect = 16:9 | 4:3 | stretch            live
     graphics.side_pattern = on | off (default on)   live; the ornament beside painted pictures in 16:9 */
#include <dolphin/gx.h>
#include <dolphin/vi.h>
#include <dolphin/gx/GXAurora.h>
#include <aurora/aurora.h>
#include <aurora/gfx.h>
#include <aurora/texture.hpp>
#include <imgui.h>
#include <imgui_internal.h>

#include "fe9/gamemenu.h"
#include "fe9/update.h"
#include "fe9/hdpack.h"
#include "fe9/mods.h"

void fe9_modbuild_frame(int frame);   /* modbuild.cpp */
int fe9_modbuild_open(void);
void fe9_modbuild_show(void);
void fe9_modbuild_build(const char* only);
void fe9_modbuild_choose_hd(void);
bool fe9_modbuild_newer(const std::string& folder, int version, std::string* note);
int fe9_modbuild_choosing(void);

#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_properties.h>
#include <SDL3/SDL_video.h>
#include <dlfcn.h>

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

extern "C" {
const char* fe9_user_dir(void);                              /* app_mac.cpp */
}

namespace fs = std::filesystem;

namespace {
constexpr const char* kCats[] = {"portraits", "illustrations", "icons", "labels", "fonts", "other"};
constexpr const char* kCatNames[] = {"Portraits", "Illustrations", "Icons (items, weapons)", "Text labels (HP, Turn ...)",
                                     "Fonts", "Other (map, menus, 3D)"};
constexpr int kNumCats = 6;
extern "C" void fn_801475FC(const char* name, int volume);   /* game: sound effect by name */
void fe9_sound(const char* name) { fn_801475FC(name, 100); }   /* game thread */
std::atomic<bool> gMenu{false};
std::atomic<bool> gRewindOpen{false};   /* rewind overlay (rewind.cpp points) */
std::atomic<bool> gRewindWant{false};   /* open request from the input thread */
std::atomic<bool> gDirty{false};
std::atomic<int> gDangerToggles{0};     /* the danger-zone key (input thread -> game thread) */
std::string gModsRoot;
const char kHdFolderMod[] = "hd-folder";   /* settings.ini mods.hd_folder (modbuild.cpp) */

struct Mod {
    std::string id;
    fs::path base;                     /* the mod folder */
    std::vector<std::string> variants; /* mod.ini "variants = a, b": textures in <mod>/<variant>/ */
    std::string variant;               /* the variant whose folders are in catDir */
    bool hasFiles = false;             /* files/ overlay (dvd_dol.cpp, at start) */
    bool ignoreCats = false;           /* mod.ini "categories = ignore": only the mod's own switch
                                          counts, not the texture categories or F2 (button-icons) */
    int priority = 0;
    int version = 1;                   /* mod.ini "version": which state of the builder made it */
    fs::path catDir[kNumCats];
    std::vector<fs::path> otherDirs;   /* unknown subfolders of textures/ count as "other" */
    aurora::texture::ReplacementGroup group[kNumCats];
    bool loaded[kNumCats] = {};
};
std::vector<Mod> gMods;
bool gInit;
std::atomic<int> gFlipRequests;

bool catHd(int c) {
    std::string k = std::string("textures.") + kCats[c];
    const char* v = fe9_setting(k.c_str());
    return !v || strcmp(v, "original") != 0;
}
bool modOn(const Mod& m) {
    std::string k = "mods." + m.id;
    const char* v = fe9_setting(k.c_str());
    return !v || strcmp(v, "off") != 0;
}

std::string trimS(const std::string& v) {
    size_t a = v.find_first_not_of(" \t\r\n"), b = v.find_last_not_of(" \t\r\n");
    return a == std::string::npos ? "" : v.substr(a, b - a + 1);
}
void readModIni(Mod& m) {
    std::ifstream f(m.base / "mod.ini");
    std::string l;
    while (std::getline(f, l)) {
        size_t eq = l.find('=');
        if (eq == std::string::npos) continue;
        std::string k = trimS(l.substr(0, eq)), v = trimS(l.substr(eq + 1));
        if (k == "priority") m.priority = atoi(v.c_str());
        else if (k == "version") m.version = atoi(v.c_str());
        else if (k == "categories") m.ignoreCats = v == "ignore";
        else if (k == "variants")
            for (size_t p = 0; p <= v.size();) {
                size_t q = v.find(',', p);
                std::string it = trimS(v.substr(p, q == std::string::npos ? std::string::npos : q - p));
                if (!it.empty()) m.variants.push_back(it);
                if (q == std::string::npos) break;
                p = q + 1;
            }
    }
}
/* the variant the settings ask for (first one by default) */
std::string wantVariant(const Mod& m) {
    if (m.variants.empty()) return "";
    std::string v = fe9_setting_str(("mods." + m.id + ".variant").c_str(), m.variants[0].c_str());
    for (auto& x : m.variants)
        if (x == v) return v;
    return m.variants[0];
}
/* catDir / otherDirs of the wanted variant */
void fillDirs(Mod& m) {
    std::error_code ec;
    m.variant = wantVariant(m);
    for (auto& d : m.catDir) d.clear();
    m.otherDirs.clear();
    fs::path root = m.variant.empty() ? m.base : m.base / m.variant;
    m.hasFiles = fs::is_directory(root / "files", ec);
    fs::path tex = root / "textures";
    /* a pack in this port's own layout (textures/portraits ...) can be switched by category */
    bool byCategory = m.id != kHdFolderMod;
    for (const char* c : kCats) byCategory |= fs::is_directory(tex / c, ec);
    if (!byCategory) {
        /* a Dolphin-format pack chosen by the player: any layout, all of it "other" */
        if (fs::is_directory(root, ec)) m.otherDirs.push_back(root);
        return;
    }
    if (!fs::is_directory(tex, ec)) return;
    for (auto& d : fs::directory_iterator(tex, ec)) {
        if (!fs::is_directory(d.path(), ec)) continue;
        std::string n = d.path().filename().string();
        int c = 0;
        while (c < kNumCats && n != kCats[c]) c++;
        if (c < kNumCats) m.catDir[c] = d.path();
        else m.otherDirs.push_back(d.path());
    }
}

void apply() {
    size_t files = 0;
    int on = 0;
    for (auto& m : gMods) {
        if (wantVariant(m) != m.variant) {   /* variant switch: drop every group, new folders */
            for (int c = 0; c < kNumCats; c++)
                if (m.loaded[c]) {
                    aurora::texture::unregister_replacements(m.group[c]);
                    m.group[c] = {};
                    m.loaded[c] = false;
                }
            fillDirs(m);
        }
        bool enabled = modOn(m);
        for (int c = 0; c < kNumCats; c++) {
            bool want = enabled && (m.ignoreCats || catHd(c));
            if (want == m.loaded[c]) continue;
            if (want) {
                aurora::texture::ReplacementOptions opt{.priority = m.priority};
                m.group[c] = {};
                if (!m.catDir[c].empty()) m.group[c] = aurora::texture::load_replacement_directory(m.catDir[c], opt);
                if (c == kNumCats - 1)
                    for (auto& d : m.otherDirs) {
                        auto g = aurora::texture::load_replacement_directory(d, opt);
                        m.group[c].registrations.insert(m.group[c].registrations.end(), g.registrations.begin(),
                                                        g.registrations.end());
                    }
            } else {
                aurora::texture::unregister_replacements(m.group[c]);
                m.group[c] = {};
            }
            m.loaded[c] = want;
        }
        for (int c = 0; c < kNumCats; c++) {
            files += m.group[c].registrations.size();
            on += m.loaded[c];
        }
    }
    fprintf(stderr, "fe9-mods: %zu mod(s), %d category group(s) active, %zu replacement file(s)\n", gMods.size(), on,
            files);
}

/* ---- FE9_SET_AT="F:key=value;...": a setting changes at frame F (tests of live switches) ---- */
void setAt(int frame) {
    for (const char* p = getenv("FE9_SET_AT"); p && *p;) {
        const char* c = strchr(p, ':');
        const char* e = strchr(p, ';');
        if (!e) e = p + strlen(p);
        if (c && c < e && atoi(p) == frame) {
            std::string kv(c + 1, e);
            size_t q = kv.find('=');
            if (q != std::string::npos) {
                fe9_setting_set(kv.substr(0, q).c_str(), kv.substr(q + 1).c_str());
                fprintf(stderr, "fe9-mods: frame %d set %s\n", frame, kv.c_str());
                gDirty = true;
            }
        }
        p = *e ? e + 1 : e;
    }
}

/* ---- graphics ---- */
constexpr const char* kResVals[] = {"window", "1", "2", "3", "4"};
constexpr const char* kResNames[] = {"Window (Retina)", "1x (Original)", "2x", "3x", "4x"};
constexpr int kNumRes = 5;
int gStartMsaa = 1, gStartAniso = 16;
int gAppliedRes = -1, gAppliedVsync = -1, gAppliedAspect = -1;
float gSceneFactor = 1.f;
int resIndex() {
    std::string v = fe9_setting_str("graphics.resolution", "window");
    for (int i = 0; i < kNumRes; i++)
        if (v == kResVals[i]) return i;
    return 0;
}
void applyGraphics() {
    if (!gInit) return;
    const char* as = fe9_aspect();
    int a = strcmp(as, "stretch") == 0 ? 1 : strcmp(as, "16:9") == 0 ? 2 : 0;
    if (a != gAppliedAspect) {
        gAppliedAspect = a;
        if (a == 1) {
            AuroraSetViewportPolicy(AURORA_VIEWPORT_STRETCH);
            VIUnlockAspectRatio();
        } else {
            a == 2 ? VILockAspectRatio(16, 9) : VILockAspectRatio(4, 3);
            AuroraSetViewportPolicy(AURORA_VIEWPORT_FIT);
        }
    }
    int r = resIndex();
    if (r != gAppliedRes) {
        VISetFrameBufferScale(r == 0 ? 0.f : (float)atoi(kResVals[r]));
        if (gAppliedRes >= 0 || r) fprintf(stderr, "fe9-mods: internal resolution %s\n", kResNames[r]);
        gAppliedRes = r;
    }
    /* turbo and fast scenes run with vsync off (it would cap them at the display rate) */
    static const bool window = getenv("FE9_GFX") && !strcmp(getenv("FE9_GFX"), "metal");
    int v = window && fe9_setting_bool("graphics.vsync", 1) && !fe9_input_turbo() && gSceneFactor <= 1.f ? 1 : 0;
    if (v != gAppliedVsync) {
        if (gAppliedVsync >= 0 || window) aurora_enable_vsync(v != 0);
        gAppliedVsync = v;
    }
}

/* ---- overlay menu (Dear ImGui, inside Aurora's frame) ---- */
bool radioRow(const char* label, const char* key, const char* const* vals, const char* const* names, int n,
              const char* const* tips = nullptr, float col = 190.f) {
    std::string cur = fe9_setting_str(key, vals[0]);
    bool changed = false;
    ImGui::PushID(key);
    ImGui::TextUnformatted(label);
    ImGui::SameLine(col);
    for (int i = 0; i < n; i++) {
        if (i) ImGui::SameLine();
        if (ImGui::RadioButton(names[i], cur == vals[i])) {
            fe9_setting_set(key, vals[i]);
            changed = true;
        }
        if (tips && tips[i] && ImGui::IsItemHovered()) ImGui::SetTooltip("%s", tips[i]);
    }
    ImGui::PopID();
    return changed;
}
bool onOff(const char* label, const char* key, const char* tip, int def = 0) {
    bool on = fe9_setting_bool(key, def) != 0;
    bool changed = ImGui::Checkbox(label, &on);
    if (changed) fe9_setting_set(key, on ? "on" : "off");
    if (tip && ImGui::IsItemHovered()) ImGui::SetTooltip("%s", tip);
    return changed;
}

void graphicsMenu() {
    int r = resIndex();
    ImGui::TextUnformatted("Internal resolution");
    for (int i = 0; i < kNumRes; i++) {
        if (i) ImGui::SameLine();
        if (ImGui::RadioButton(kResNames[i], r == i)) fe9_setting_set("graphics.resolution", kResVals[i]);
    }
    static const char* kAsV[] = {"16:9", "4:3", "stretch"};
    static const char* kAsN[] = {"16:9", "4:3", "Fill window"};
    radioRow("Aspect ratio", "graphics.aspect", kAsV, kAsN, 3);
    ImGui::BeginDisabled(strcmp(fe9_aspect(), "16:9") != 0);
    onOff("Side pattern beside painted pictures (16:9; off: black)", "graphics.side_pattern", nullptr, 1);
    ImGui::EndDisabled();
    AuroraWindowSize ws = aurora_get_window_size();
    ImGui::TextDisabled("Frame buffer %ux%u, window %ux%u", ws.fb_width, ws.fb_height, ws.native_fb_width,
                        ws.native_fb_height);
    static const char* kMsV[] = {"1", "4"};
    static const char* kMsN[] = {"Off", "4x MSAA"};
    radioRow("Anti-aliasing", "graphics.msaa", kMsV, kMsN, 2);
    static const char* kAnV[] = {"16", "4", "1"};
    static const char* kAnN[] = {"16x aniso.", "4x aniso.", "Bilinear"};
    radioRow("Texture filter", "graphics.anisotropy", kAnV, kAnN, 3);
    if ((fe9_setting_int("graphics.msaa", 1) >= 4 ? 4 : 1) != gStartMsaa || fe9_setting_int("graphics.anisotropy", 16) != gStartAniso)
        ImGui::TextColored(ImVec4(1.f, 0.8f, 0.3f, 1.f), "Anti-aliasing / texture filter take effect after a restart");
    onOff("VSync (prevents tearing; off while turbo runs)", "graphics.vsync", nullptr, 1);
}

/* the menus' line about the HD texture folder: why the folder chosen last was not taken, else what
   the folder in use holds; "" = no folder, or not looked at yet */
std::string hdFolderNote(bool* bad = nullptr) {
    std::string e = fe9_modbuild_hd_error();
    if (bad) *bad = !e.empty();
    if (!e.empty()) return e;
    const char* hd = fe9_setting("mods.hd_folder");
    HdPack p;
    if (!hd || !*hd || !fe9_hdpack_status(hd, p)) return "";
    if (bad) *bad = !p.ok();
    return fe9_hdpack_text(p);
}

void texturesMenu() {
    for (int c = 0; c < kNumCats; c++) {
        int v = catHd(c) ? 1 : 0;
        ImGui::TextUnformatted(kCatNames[c]);
        ImGui::SameLine(220);
        ImGui::PushID(c);
        bool ch = false;
        if (ImGui::RadioButton("Original", v == 0)) v = 0, ch = true;
        ImGui::SameLine();
        if (ImGui::RadioButton("HD", v == 1)) v = 1, ch = true;
        ImGui::PopID();
        if (ch) {
            fe9_setting_set((std::string("textures.") + kCats[c]).c_str(), v ? "hd" : "original");
            gDirty = true;
        }
    }
    ImGui::TextDisabled("F2 switches everything between Original and HD");
    /* button-icons mod: Original / one of its variants (textures/<variant>/ folders) */
    for (Mod& m : gMods) {
        if (m.id != "button-icons" || m.variants.empty()) continue;
        std::string cur = modOn(m) ? fe9_setting_str("mods.button-icons.variant", m.variants[0].c_str()) : "";
        ImGui::TextUnformatted("Button icons");
        ImGui::SameLine(220);
        ImGui::PushID("bi");
        if (ImGui::RadioButton("GameCube", cur.empty())) fe9_setting_set("mods.button-icons", "off"), gDirty = true;
        for (auto& v : m.variants) {
            ImGui::SameLine();
            if (ImGui::RadioButton(v.c_str(), cur == v)) {
                fe9_setting_set("mods.button-icons", "on");
                fe9_setting_set("mods.button-icons.variant", v.c_str());
                gDirty = true;
            }
        }
        ImGui::PopID();
    }
    for (Mod& m : gMods) {
        if (m.id != "sharp-font") continue;
        bool on = modOn(m);
        if (ImGui::Checkbox("Sharp font (after a restart)", &on)) {
            fe9_setting_set("mods.sharp-font", on ? "on" : "off");
            gDirty = true;
        }
    }
    const char* hd = fe9_setting("mods.hd_folder");
    ImGui::BeginDisabled(fe9_modbuild_choosing() != 0);
    if (ImGui::Button("Load HD Textures...")) fe9_modbuild_choose_hd();
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::TextDisabled("%s", hd && *hd ? hd : "no folder chosen");
    if (std::string e = hdFolderNote(); !e.empty()) ImGui::TextWrapped("%s", e.c_str());
}

/* mods made by an older builder (mod_versions.tsv): entries that build them again */
struct Rebuild {
    const char *folder, *step, *label, *what;
};
constexpr Rebuild kRebuild[] = {
    {"battle-models", "battle", "Rebuild Battle Models", "battle models"},
    {"sharp-font", "font", "Rebuild HD Sharp Font", "sharp fonts"},
    {"button-icons", "icons", "Rebuild HD Button Icons", "button icons"},
};
bool outdated(const std::string& folder, std::string* note) {
    for (const Mod& m : gMods)
        if (m.id == folder) return fe9_modbuild_newer(folder, m.version, note);
    return false;
}

/* mods that have their own rows on the Textures page */
bool texturesMod(const std::string& id) { return id == "sharp-font" || id == "button-icons" || id == kHdFolderMod; }

void dangerMenu() {
    onOff("Danger zone", "map.danger_zone",
          ("Shows every tile any enemy can attack on its next turn. On / off in game: " + fe9_input_binding_text("danger") +
           ".").c_str());
    static const char* kDcV[] = {"yellow", "green", "pink", "white", "original"};
    static const char* kDcN[] = {"Yellow", "Green", "Pink", "White", "Game colour"};
    radioRow("Danger zone colour", "map.danger_color", kDcV, kDcN, 5);
}

void modsMenu() {
    if (gMods.empty()) ImGui::TextDisabled("No mods in %s", gModsRoot.c_str());
    for (Mod& m : gMods) {
        if (texturesMod(m.id)) continue;
        bool on = modOn(m);
        if (ImGui::Checkbox(m.id.c_str(), &on)) {
            fe9_setting_set(("mods." + m.id).c_str(), on ? "on" : "off");
            gDirty = true;
        }
        size_t n = 0;
        for (int c = 0; c < kNumCats; c++) n += m.group[c].registrations.size();
        ImGui::SameLine();
        ImGui::TextDisabled("%zu textures active%s", n, m.hasFiles ? ", game files (restart)" : "");
    }
    dangerMenu();
    ImGui::TextDisabled("Folder: %s", gModsRoot.c_str());
    for (const Rebuild& b : kRebuild)
        if (outdated(b.folder, nullptr) && ImGui::Button(b.label)) fe9_modbuild_build(b.step);
    if (ImGui::Button("Build Mods from Disc...")) fe9_modbuild_show();
}

void textMenu() {
    onOff("Instant text", "text.instant", "Whole pages appear at once (like Text Speed \"Max\").");
    static const char* kAuV[] = {"off", "slow", "normal", "fast"};
    static const char* kAuN[] = {"Off", "Slow", "Normal", "Fast"};
    radioRow("Auto-advance", "text.auto", kAuV, kAuN, 4);
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("Pages turn by themselves after a reading pause.");
}

void tempoMenu() {
    fe9_input_speed_menu();
    ImGui::Separator();
    static const char* kF4V[] = {"1", "1.5", "2", "3"};
    static const char* kF4N[] = {"1x", "1.5x", "2x", "3x"};
    radioRow("Battle scenes", "speed.battle", kF4V, kF4N, 4);
    static const char* kE4V[] = {"1", "2", "3", "5"};
    static const char* kE4N[] = {"1x", "2x", "3x", "5x"};
    radioRow("Enemy phase", "speed.enemy", kE4V, kE4N, 4);
    static const char* kWinV[] = {"1", "1.5", "2", "2.5", "3"};
    static const char* kWinN[] = {"1x", "1.5x", "2x", "2.5x", "3x"};
    radioRow("Exp and Level up animation", "speed.windows", kWinV, kWinN, 5);
    ImGui::Separator();
    textMenu();
}

void rulesMenu() {
    static const char* kLvV[] = {"original", "fixed", "max"};
    static const char* kLvN[] = {"Random (original)", "Average", "Maximum"};
    static const char* kLvT[] = {
        "As in the game: one roll per stat against its growth rate.",
        "No randomness: each stat rises as often as its growth rate gives on average.",
        "Every stat with a growth rate above 0 rises on every level-up."};
    radioRow("Level-ups", "rules.levelups", kLvV, kLvN, 3, kLvT, 160.f);
    ImGui::TextDisabled("Stat caps and the bonus EXP rules still apply");
}

void rewindMenu() {
    onOff("Enable rewind", "rewind.enabled",
          "Step back to the start of a player phase or to the moment after one of your actions.");
    static const char* kPcV[] = {"1", "3", "5", "10", "0"};
    static const char* kPcN[] = {"1", "3", "5", "10", "Unlimited"};
    if (fe9_rewind_enabled()) radioRow("Uses per chapter", "rewind.per_chapter", kPcV, kPcN, 5);
    static const char* kRnV[] = {"same", "new"};
    static const char* kRnN[] = {"Keep", "Reroll"};
    static const char* kRnT[] = {"The random numbers go back too: the same action gives the same result.",
                                 "A repeated attack can turn out differently."};
    if (fe9_rewind_enabled() || fe9_checkpoints_enabled()) radioRow("Random numbers afterwards", "rewind.rng", kRnV, kRnN, 2, kRnT);
    onOff("Enable checkpoints", "checkpoints.enabled",
          "Save at any moment of your own phase and load it again later (map menu, Checkpoints).");
    fe9_checkpoint_menu();
    if (!fe9_rewind_enabled()) return;
    int left = fe9_rewind_uses_left();
    ImGui::TextDisabled("%d points this chapter, %s", fe9_rewind_count(),
                        left >= 99 ? "unlimited uses" : left == 1 ? "1 use left" : (std::to_string(left) + " uses left").c_str());
    ImGui::TextDisabled("On the map (free cursor of your phase): R key or the controller's left stick button");
    ImGui::BeginDisabled(!fe9_rewind_ready() || fe9_rewind_count() < 2 || left <= 0);
    if (ImGui::Button("Rewind now...")) {
        gMenu = false;
        gRewindWant = true;
    }
    ImGui::EndDisabled();
}

/* small window: up / down choose a point, confirm rewinds there, cancel closes */
void rewindOverlay(bool ui) {   /* the logic every frame, the window only with Dear ImGui (ui) */
    static int sel = -1;
    static int waited;   /* from the map menu: the free cursor comes back a few frames later */
    static bool justOpened;
    if (gRewindWant.load() && !gRewindOpen.load()) {
        if (fe9_rewind_ready() && fe9_rewind_count() >= 2 && fe9_rewind_uses_left() > 0) {
            gRewindOpen = true;
            gRewindWant = false;
            fprintf(stderr, "fe9-mods: rewind window open (%d points)\n", fe9_rewind_count());
            waited = 0;
            justOpened = true;
            sel = fe9_rewind_count() - 2;
        } else if (++waited > 90) {
            fe9_sound("SFX_SYS_MISS1");
            gRewindWant = false;
            waited = 0;
        }
    }
    if (!gRewindOpen.load()) return;
    int n = fe9_rewind_count();
    if (!fe9_rewind_ready() || n < 2) {
        gRewindOpen = false;
        return;
    }
    if (sel > n - 2) sel = n - 2;
    if (sel < 0) sel = 0;
    /* input: the GameCube pad as the mod menu reads it (keyboard, any controller, FE9_PAD_CTL):
       Dear ImGui only sees a controller while its gamepad navigation is on. Bits: up, down,
       left, right, confirm, cancel (gamemenu.cpp); the first frame takes nothing (the key that
       opened the window). Directions repeat when held. */
    static uint32_t prev;
    static int held;
    uint32_t now = fe9_gamemenu_pad_actions();
    if (justOpened) prev = now, justOpened = false;
    auto edge = [&](int b) { return (now & (1u << b)) && !(prev & (1u << b)); };
    bool dirHeld = now & 0xF;
    held = dirHeld ? held + 1 : 0;
    bool rep = held > 20 && held % 5 == 0;
    if ((edge(0) || edge(2) || (rep && (now & 5))) && sel > 0) {
        sel--;
        fe9_sound("SFX_SYS_CURSOR_WINDOW_MOVE2");
    }
    if ((edge(1) || edge(3) || (rep && (now & 10))) && sel < n - 2) {
        sel++;
        fe9_sound("SFX_SYS_CURSOR_WINDOW_MOVE2");
    }
    bool ok = edge(4), cancel = edge(5);
    prev = now;
    /* drawn in the mod menu's style (gamemenu.cpp), also offscreen (screenshots) */
    std::vector<std::string> labels(n - 1);
    std::vector<const char*> items(n - 1);
    char b[64];
    for (int i = 0; i < n - 1; i++) {
        fe9_rewind_label(i, b, sizeof b);
        labels[i] = b;
        items[i] = labels[i].c_str();
    }
    fe9_rewind_label(n - 1, b, sizeof b);
    std::string note = std::string("Now: ") + b;
    int left = fe9_rewind_uses_left();
    std::string help = "Go back to the selected point. The turn plays again from there" +
                       std::string(left >= 99 ? " (unlimited uses)." : left == 1 ? " (1 use left this chapter)." : " (" + std::to_string(left) + " uses left this chapter).");
    fe9_gamemenu_picker(ui, "Rewind", items.data(), n - 1, sel, note.c_str(), help.c_str(), "Rewind");
    if (ok) {
        fe9_rewind_request(sel);
        gRewindOpen = false;
        fprintf(stderr, "fe9-mods: rewind window: point %d\n", sel);
    } else if (cancel) {
        gRewindOpen = false;
        fe9_sound("SFX_SYS_CANCEL1");
    }
}

/* "Restart Chapter": the list of restart.cpp's choices, from the mod menu (closes on B) or on the
   Game Over screen (last entry: back to the title) */
std::atomic<int> gRestartWant{0};    /* 1 menu, 2 Game Over */
std::atomic<bool> gRestartOpen{false};
void restartOverlay(bool ui) {
    static int sel, waited, held;
    static bool over;
    static uint32_t prev;
    uint32_t now = fe9_gamemenu_pad_actions();
    if (int w = gRestartWant.load(); w && !gRestartOpen.load()) {
        if (fe9_restart_ready() && fe9_restart_options(nullptr) > 0) {
            over = w == 2;
            gRestartOpen = true;
            gRestartWant = 0;
            sel = waited = held = 0;
            prev = now;
            fe9_sound("SFX_SYS_WINDOW_OPEN1");
            fprintf(stderr, "fe9-mods: restart list open (%s)\n", over ? "Game Over" : "menu");
        } else if (++waited > 90) {
            fe9_sound("SFX_SYS_MISS1");
            gRestartWant = waited = 0;
        }
    }
    if (!gRestartOpen.load()) return;
    int k[4], n = fe9_restart_options(k);
    if (!fe9_restart_ready() || n == 0) {
        gRestartOpen = false;
        return;
    }
    std::vector<const char*> items;
    for (int i = 0; i < n; i++) items.push_back(fe9_restart_label(k[i]));
    if (over) items.push_back("Back to the title screen");
    int count = (int)items.size();
    auto edge = [&](int b) { return (now & (1u << b)) && !(prev & (1u << b)); };
    held = now & 0xF ? held + 1 : 0;
    bool rep = held > 20 && held % 5 == 0;
    int step = edge(0) || (rep && (now & 1)) ? -1 : edge(1) || (rep && (now & 2)) ? 1 : 0;
    if (step && sel + step >= 0 && sel + step < count) {
        sel += step;
        fe9_sound("SFX_SYS_CURSOR_WINDOW_MOVE2");
    }
    bool ok = edge(4), cancel = edge(5);
    prev = now;
    const char* help = sel >= n ? "Leave the chapter, as the game does after a Game Over."
                     : over ? "Play this chapter again from there. Your save files stay as they are."
                            : "Everything since then in this chapter is lost. Your save files stay as they are.";
    fe9_gamemenu_picker(ui, "Restart Chapter", items.data(), count, sel, nullptr, help, sel >= n ? "Confirm" : "Restart");
    if (ok && sel < n) {
        fe9_restart_request(k[sel]);
        gRestartOpen = false;
        fe9_sound("SFX_SYS_SELECT1");
    } else if (ok) {
        gRestartOpen = false;
        fe9_sound("SFX_SYS_SELECT1");
    } else if (cancel && over) {   /* Game Over: B only goes to "Back to the title screen", A confirms it */
        sel = n;
        fe9_sound("SFX_SYS_CURSOR_WINDOW_MOVE2");
    } else if (cancel) {
        gRestartOpen = false;
        fe9_sound("SFX_SYS_CANCEL1");
    }
}
void restartMenu() {   /* Advanced View */
    onOff("Offer it on the Game Over screen", "restart.gameover", "After a Game Over, choose where to start the chapter again.", 1);
    ImGui::BeginDisabled(!fe9_restart_ready() || fe9_restart_options(nullptr) == 0);
    if (ImGui::Button("Restart chapter...")) {
        gMenu = false;
        gRestartWant = 1;
    }
    ImGui::EndDisabled();
}

/* the player's HD texture pack folder (settings.ini mods.hd_folder) as the mod "hd-folder" */
void addHdFolder() {
    const char* p = fe9_setting("mods.hd_folder");
    std::error_code ec;
    if (!p || !*p || !fs::is_directory(p, ec)) return;
    Mod m;
    m.id = kHdFolderMod;
    m.base = p;
    readModIni(m);
    fillDirs(m);
    gMods.push_back(std::move(m));
    fprintf(stderr, "fe9-mods: HD texture folder %s\n", p);
}

bool header(const char* name, bool defaultOpen = true) {
    static const char* only = getenv("FE9_MENU_ONLY");
    if (only && *only) ImGui::SetNextItemOpen(strcmp(only, name) == 0, ImGuiCond_Always);
    return ImGui::CollapsingHeader(name, defaultOpen ? ImGuiTreeNodeFlags_DefaultOpen : 0);
}

/* the Advanced View (Dear ImGui window); the game-styled menu is gamemenu.cpp */
void menu() {
    if (!gMenu.load() || !fe9_gamemenu_classic()) return;
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad;
    ImVec2 ds = io.DisplaySize;
    ImGui::SetNextWindowPos(ImVec2(20, 20), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(ds.x * 0.6f > 640.f ? 640.f : ds.x * 0.6f, ds.y * 0.85f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSizeConstraints(ImVec2(ds.x < 520.f ? ds.x : 520.f, ds.y * 0.5f), ImVec2(FLT_MAX, FLT_MAX));
    bool open = true;
    if (ImGui::Begin("PoR Mods (F1)", &open)) {
        ImGui::TextDisabled("F1 or the controller's Back/Guide button opens and closes this menu");
        if (ImGui::Button("Game-style menu")) fe9_gamemenu_set_classic(0);
        ImGui::SameLine();
        ImGui::TextDisabled("(menu.style = classic in settings.ini opens this window first)");
        if (header("Graphics")) graphicsMenu();
        if (header("Textures")) texturesMenu();
        if (header("Mods", false)) modsMenu();
        if (header("Speed")) tempoMenu();
        if (header("Game rules", false)) rulesMenu();
        if (header("Rewind and Checkpoints", false)) rewindMenu();
        if (header("Restart chapter", false)) restartMenu();
        if (header("Controls", false)) fe9_input_menu();
        if (header("Saves", false)) fe9_saves_menu();
        if (header("Updates", false)) fe9_update_menu();
    }
    ImGui::End();
    if (!open) gMenu = false;
}

/* crashreport.cpp: after the player chose "Continue" past a memory error, a notice for 10 s
   (with the report folder), then a small badge for the rest of the session */
}  // namespace
extern "C" {
int fe9_crash_recovered(void);
int fe9_crash_new_frame(void);
int fe9_crash_frame_now(void);
const char* fe9_crash_last_report(void);
}
namespace {
void crashBadge() {
    int n = fe9_crash_recovered();
    if (!n) return;
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    ImGuiIO& io = ImGui::GetIO();
    float fs = io.DisplaySize.y * 0.026f;
    if (fs < 12.f) fs = 12.f;
    char b[1500];
    bool fresh = fe9_crash_frame_now() - fe9_crash_new_frame() < 600;
    const char* rep = fe9_crash_last_report();
    if (fresh)
        snprintf(b, sizeof b,
                 "Memory error skipped (%d so far) - the game may be unstable.\n"
                 "Save to another file, not over your good one. Report: crash_reports/%s",
                 n, strrchr(rep, '/') ? strrchr(rep, '/') + 1 : rep);
    else
        snprintf(b, sizeof b, "Unstable: %d memory error%s skipped", n, n == 1 ? "" : "s");
    ImVec2 ts = ImGui::GetFont()->CalcTextSizeA(fs, 1e30f, 0.f, b);
    ImVec2 p = fresh ? ImVec2((io.DisplaySize.x - ts.x) * 0.5f, io.DisplaySize.y - ts.y - fs * 1.2f)
                     : ImVec2(fs, io.DisplaySize.y - ts.y - fs * 0.8f);
    dl->AddRectFilled(ImVec2(p.x - fs * 0.5f, p.y - fs * 0.3f), ImVec2(p.x + ts.x + fs * 0.5f, p.y + ts.y + fs * 0.3f),
                      IM_COL32(90, 0, 0, fresh ? 210 : 150), fs * 0.3f);
    dl->AddText(ImGui::GetFont(), fs, p, IM_COL32(255, 210, 160, 255), b);
}

/* top right: turbo as a fast-forward symbol */
void badge() {
    if (!fe9_input_turbo()) return;
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    ImGuiIO& io = ImGui::GetIO();
    float fs = io.DisplaySize.y * 0.03f;
    if (fs < 13.f) fs = 13.f;
    float w = fs * 1.25f;
    ImVec2 p(io.DisplaySize.x - w - fs, fs * 0.6f);
    dl->AddRectFilled(ImVec2(p.x - fs * 0.45f, p.y - fs * 0.2f), ImVec2(p.x + w + fs * 0.45f, p.y + fs * 1.2f),
                      IM_COL32(0, 0, 0, 140), fs * 0.3f);
    float h = fs * 0.62f, top = p.y + (fs - h) * 0.5f, tw = w * 0.5f;
    for (int i = 0; i < 2; i++) {
        float x = p.x + i * tw;
        dl->AddTriangleFilled(ImVec2(x, top), ImVec2(x + tw, top + h * 0.5f), ImVec2(x, top + h), IM_COL32(255, 230, 120, 255));
    }
}
} // namespace

extern "C" {

/* game thread, inside a frame (gx_aurora.cpp, after aurora_initialize) */
void fe9_mods_init(void) {
    if (gInit) return;
    gInit = true;
    if (const char* e = getenv("FE9_MODS"); e && (!strcmp(e, "off") || !strcmp(e, "0"))) {
        gModsRoot = "(none: FE9_MODS=off)";
        fprintf(stderr, "fe9-mods: off (FE9_MODS)\n");
        return;
    }
    if (getenv("FE9_MENU") && atoi(getenv("FE9_MENU")) > 0) gMenu = true;   /* open at start (tests) */
    /* FE9_PRINT_WINID=1: the macOS window number, for `screencapture -l N` (captures the window
       with the ImGui overlay, which FE9_SHOT's EFB read-back does not contain) */
    if (getenv("FE9_PRINT_WINID"))
        if (SDL_Window* w = aurora_get_window())
            if (void* nsw = SDL_GetPointerProperty(SDL_GetWindowProperties(w), SDL_PROP_WINDOW_COCOA_WINDOW_POINTER, nullptr)) {
                auto reg = (void* (*)(const char*))dlsym(RTLD_DEFAULT, "sel_registerName");
                auto send = (long (*)(void*, void*))dlsym(RTLD_DEFAULT, "objc_msgSend");
                if (reg && send) fprintf(stderr, "fe9-mods: window number %ld\n", send(nsw, reg("windowNumber")));
            }
    fs::path root = getenv("FE9_MODS_DIR") ? fs::path(getenv("FE9_MODS_DIR")) : fs::path(fe9_user_dir()) / "mods";
    gModsRoot = root.string();
    std::error_code ec;
    addHdFolder();
    if (!fs::is_directory(root, ec)) {
        apply();
        return;
    }
    for (auto& e : fs::directory_iterator(root, ec)) {
        if (!fs::is_directory(e.path(), ec) || e.path().filename().string()[0] == '.') continue;   /* follows symlinks */
        Mod m;
        m.id = e.path().filename().string();
        m.base = e.path();
        readModIni(m);
        fillDirs(m);
        gMods.push_back(std::move(m));
    }
    apply();
}

/* main thread (gx_aurora.cpp fe9_gfx_pump): F2 edge -> request a flip on the game thread */
void fe9_mods_main_tick(void) {
    static bool was;
    const bool* ks = SDL_GetKeyboardState(nullptr);
    bool now = ks && ks[SDL_SCANCODE_F2];
    if (now && !was) gFlipRequests++;
    was = now;
}

/* game thread, at the start of every frame (gx_aurora.cpp fe9_gfx_frame, inside Aurora's frame) */
void fe9_mods_frame(int frame) {
    static std::vector<int> flipAt = [] {
        std::vector<int> v;
        if (const char* s = getenv("FE9_TEX_FLIP"))
            for (const char* p = s; *p;) {
                v.push_back(atoi(p));
                p = strchr(p, ',');
                if (!p) break;
                p++;
            }
        return v;
    }();
    setAt(frame);
    fe9_input_save_fullscreen();
    float scene = fe9_gameplay_frame();   /* gameplay.cpp: tempo of the current scene */
    fe9_input_set_scene_speed(scene);
    gSceneFactor = scene;
    applyGraphics();
    /* Aurora opens an ImGui frame only when it presents; never call ImGui outside it */
    bool ui = ImGui::GetCurrentContext() && GImGui->WithinFrameScope;
    if (static bool rep; getenv("FE9_MENU") && !rep && frame > 300) {
        fprintf(stderr, "fe9-mods: imgui %s\n", ui ? "frame active" : ImGui::GetCurrentContext() ? "no frame" : "no context");
        rep = true;
    }
    fe9_update_frame(frame);  /* update.cpp: confirms a new version, installs a downloaded one */
    fe9_saves_frame(frame);   /* savetransfer.cpp: export / import between frames */
    fe9_checkpoint_files_frame(frame);
    fe9_gamemenu_frame(ui);   /* the game-styled menu: also without a window (screenshots) */
    if (ui) menu();
    restartOverlay(ui);
    fe9_checkpoint_overlay(ui);
    rewindOverlay(ui);   /* drawn after the Advanced View, as before; its logic also offscreen */
    if (ui) {
        badge();
        crashBadge();
        fe9_modbuild_frame(frame);
    }
    if (!gInit) return;
    int n = gFlipRequests.exchange(0);
    for (int f : flipAt) n += f == frame;
    if (n & 1 && !gMods.empty()) {
        /* any category on HD -> all original; else all HD */
        bool anyHd = false;
        for (int c = 0; c < kNumCats; c++) anyHd |= catHd(c);
        for (int c = 0; c < kNumCats; c++) {
            std::string k = std::string("textures.") + kCats[c];
            fe9_setting_set(k.c_str(), anyHd ? "original" : "hd");
        }
        fprintf(stderr, "fe9-mods: textures %s (frame %d)\n", anyHd ? "original" : "HD", frame);
        gDirty = true;
    }
    if (int n = gDangerToggles.exchange(0); n & 1) {
        bool on = !fe9_setting_bool("map.danger_zone", 0);
        fe9_setting_set("map.danger_zone", on ? "on" : "off");
        fe9_sound(on ? "SFX_SYS_SELECT1" : "SFX_SYS_CANCEL1");
        fprintf(stderr, "fe9-mods: danger zone %s (key)\n", on ? "on" : "off");
    }
    if (gDirty.exchange(false)) apply();
}

/* modbuild.cpp: mods.hd_folder changed (game thread): drop the old "hd-folder" mod, load the new */
void fe9_mods_hd_folder_changed_c(void) {
    if (!gInit) return;   /* the setup page before the game: fe9_mods_init reads the setting */
    for (auto it = gMods.begin(); it != gMods.end(); ++it)
        if (it->id == kHdFolderMod) {
            for (int c = 0; c < kNumCats; c++)
                if (it->loaded[c]) aurora::texture::unregister_replacements(it->group[c]);
            gMods.erase(it);
            break;
        }
    addHdFolder();
    gDirty = true;
}

/* FE9_PAD_CTL "set KEY=VALUE" (pad_dol.cpp) */
void fe9_mods_set_live(const char* key, const char* value) {
    fe9_setting_set(key, value);
    gDirty = true;
}

int fe9_side_pattern_on(void) { return fe9_setting_bool("graphics.side_pattern", 1); }
const char* fe9_aspect(void) { return fe9_setting_str("graphics.aspect", "16:9"); }
int fe9_mods_menu_open(void) { return gMenu.load() || gRewindOpen.load() || gRestartOpen.load() || fe9_mods_checkpoint_list_open() || fe9_modbuild_open(); }
/* the menu itself (gamemenu.cpp draws it): not the mod builder's window, which only blocks input */
/* the game-styled menu (gamemenu.cpp) opens on this alone: with the rewind window in it too, that
   window opened the mod menu's main page under it, which took its A / B (B "closed" the menu by
   toggling it, i.e. opened it) */
int fe9_mods_settings_open(void) { return gMenu.load(); }
/* the game-styled menu is up (not the rewind window, not the Advanced View): the mouse goes to it
   (mouse.cpp fe9_mouse_take_menu, gamemenu.cpp) */
int fe9_mods_gamemenu_mouse(void) { return gMenu.load() && !gRewindOpen.load() && !gRestartOpen.load() && !fe9_mods_checkpoint_list_open() && !fe9_gamemenu_classic(); }
/* game thread: the map menu's "Mod Settings" entry (rewind.cpp) */
void fe9_mods_menu_from_game(void) {
    if (gMenu.load()) return;
    fe9_gamemenu_opened(1);
    gMenu = true;
    fprintf(stderr, "fe9-mods: menu open (map menu)\n");
}
void fe9_mods_settings_changed(void) {
    gDirty = true;
    fe9_input_reload_settings();
}
/* input thread: the rewind action (opens the overlay on the next frame, if a point is there) */
void fe9_mods_rewind_key(void) {
    if (gRewindOpen.exchange(false)) return;   /* the key again: close */
    if (fe9_rewind_enabled() && !gMenu.load() && !gRestartOpen.load() && !fe9_mods_checkpoint_list_open()) gRewindWant = true;
}
/* game thread: open the "Restart Chapter" list (restart.cpp on the Game Over screen) */
void fe9_mods_restart_list(int gameOver) {
    gMenu = false;
    gRestartWant = gameOver ? 2 : 1;
}
int fe9_mods_restart_list_open(void) { return gRestartOpen.load() || gRestartWant.load() != 0; }
void fe9_mods_menu_close(void) { gMenu = false; }
void fe9_mods_menu_toggle(void) {
    gMenu = !gMenu.load();
    fprintf(stderr, "fe9-mods: menu %s\n", gMenu.load() ? "open" : "closed");
}
void fe9_mods_flip_textures(void) { gFlipRequests++; }
/* input thread: the danger-zone key (input.ini "danger"); not while a menu is up */
void fe9_mods_danger_key(void) {
    if (!fe9_mods_menu_open()) gDangerToggles++;
}

/* gx_aurora.cpp, before aurora_initialize */
void fe9_mods_gfx_config(void* c) {
    AuroraConfig* cfg = (AuroraConfig*)c;
    gStartMsaa = fe9_setting_int("graphics.msaa", 1) >= 4 ? 4 : 1;
    gStartAniso = fe9_setting_int("graphics.anisotropy", 16);
    if (gStartAniso < 1) gStartAniso = 1;
    if (gStartAniso > 16) gStartAniso = 16;
    if (const char* m = getenv("FE9_MSAA")) gStartMsaa = atoi(m) >= 4 ? 4 : 1;
    cfg->msaa = (uint32_t)gStartMsaa;
    cfg->maxTextureAnisotropy = (uint16_t)gStartAniso;
    cfg->vsync = cfg->vsync && fe9_setting_bool("graphics.vsync", 1);
}

} /* extern "C" */

/* ---- the game-styled menu's pages (gamemenu.cpp, docs/port/MOD_MENU.md) ---- */

/* replacement PNG for a texture key in the enabled mods, highest priority first; only categories
   set to HD count (mods with "categories = ignore" always count) */
std::string fe9_mods_find_texture(const std::string& key) {
    std::vector<const Mod*> order;
    for (const Mod& m : gMods)
        if (modOn(m)) order.push_back(&m);
    std::stable_sort(order.begin(), order.end(), [](const Mod* a, const Mod* b) { return a->priority > b->priority; });
    std::error_code ec;
    for (const Mod* m : order)
        for (int c = 0; c < kNumCats; c++) {
            if (!m->ignoreCats && !catHd(c)) continue;
            std::vector<fs::path> dirs;
            if (!m->catDir[c].empty()) dirs.push_back(m->catDir[c]);
            if (c == kNumCats - 1) dirs.insert(dirs.end(), m->otherDirs.begin(), m->otherDirs.end());
            for (const fs::path& d : dirs) {
                fs::path f = d / (key + ".png");
                if (fs::exists(f, ec)) return f.string();
            }
        }
    return "";
}

void fe9_rows_graphics(GRows& r) {
    r.push_back(grow_choice("Internal resolution", "graphics.resolution", {"window", "1", "2", "3", "4"},
                            {"Window", "1x", "2x", "3x", "4x"},
                            "Window: the window's own pixels (Retina). 1x is the GameCube's 608x448.", "window"));
    r.push_back(grow_choice("Aspect ratio", "graphics.aspect", {"16:9", "4:3", "stretch"}, {"16:9", "4:3", "Fill window"},
                            "16:9 with more of the scene at the sides, 4:3 as on the GameCube, or the picture stretched to the window.", "16:9"));
    r.push_back(grow_toggle("Side pattern", "graphics.side_pattern",
                            "16:9 only: an ornament beside painted pictures (talks, maps, places). Off: black.", 1));
    r.back().enabled = !strcmp(fe9_aspect(), "16:9");
    r.push_back(grow_choice("Anti-aliasing", "graphics.msaa", {"1", "4"}, {"Off", "4x MSAA"},
                            "Smooths the edges of 3D models. After a restart.", "1"));
    r.push_back(grow_choice("Texture filter", "graphics.anisotropy", {"16", "4", "1"}, {"16x aniso.", "4x aniso.", "Bilinear"},
                            "Sharpness of textures seen at an angle (the map). After a restart.", "16"));
    r.push_back(grow_toggle("VSync", "graphics.vsync", "Prevents tearing. Off while turbo or a fast scene runs.", 1));
    if ((fe9_setting_int("graphics.msaa", 1) >= 4 ? 4 : 1) != gStartMsaa || fe9_setting_int("graphics.anisotropy", 16) != gStartAniso)
        r.push_back(grow_info("Anti-aliasing and the texture filter change after a restart.", true));
}

void fe9_rows_textures(GRows& r) {
    static const char* kHelp[kNumCats] = {
        "Character portraits in talks and windows.", "Illustrations (chapter title pictures, endings ...).",
        "Item, weapon and skill icons, button glyphs.", "Text drawn as pictures: HP, Turn, menu titles ...",
        "Font sheets of the sharp-font mod.", "Everything else: the map, menus, windows, 3D models."};
    for (int c = 0; c < kNumCats; c++) {
        GRow t;
        t.kind = GRow::Choice;
        t.label = kCatNames[c];
        t.names = {"Original", "HD"};
        t.cur = catHd(c) ? 1 : 0;
        std::string k = std::string("textures.") + kCats[c];
        t.set = [k](int v) {
            fe9_setting_set(k.c_str(), v ? "hd" : "original");
            fe9_mods_settings_changed();
        };
        t.help = kHelp[c];
        r.push_back(t);
    }
    r.push_back(grow_action("Switch all (F2)", [] { gFlipRequests++; },
                            "Every category between Original and HD at once, as the F2 key does."));
    for (Mod& m : gMods) {
        if (m.id != "button-icons" || m.variants.empty()) continue;
        GRow b;
        b.kind = GRow::Choice;
        b.label = "Button icons";
        b.names = {"GameCube"};
        for (auto& v : m.variants) b.names.push_back(v);
        std::string cur = modOn(m) ? fe9_setting_str("mods.button-icons.variant", m.variants[0].c_str()) : "";
        b.cur = 0;
        for (size_t i = 0; i < m.variants.size(); i++)
            if (m.variants[i] == cur) b.cur = (int)i + 1;
        std::vector<std::string> vars = m.variants;
        b.set = [vars](int i) {
            if (i == 0) fe9_setting_set("mods.button-icons", "off");
            else {
                fe9_setting_set("mods.button-icons", "on");
                fe9_setting_set("mods.button-icons.variant", vars[i - 1].c_str());
            }
            fe9_mods_settings_changed();
        };
        b.help = "The button glyphs of the help bars: the GameCube's or your controller's.";
        r.push_back(b);
    }
    for (Mod& m : gMods) {
        if (m.id != "sharp-font") continue;
        r.push_back(grow_toggle("Sharp font", "mods.sharp-font", "The game's fonts redrawn sharp. Takes effect after a restart.", 1));
    }
}

bool fe9_mods_outdated(void) {
    for (const Rebuild& b : kRebuild)
        if (outdated(b.folder, nullptr)) return true;
    return false;
}

/* Mods page: the mods of the mods folder, the battle models with what belongs to them (indented
   below their switch), a build entry only for what is missing, the folder itself */
void fe9_rows_mods(GRows& r) {
    std::error_code ec;
    auto have = [&](const char* id) { return fs::is_directory(fs::path(gModsRoot) / id, ec); };
    bool battle = false;
    for (const Mod& m : gMods) battle |= m.id == "battle-models";
    for (const Rebuild& b : kRebuild) {   /* built by an older version of the game that made it differently */
        std::string note;
        if (!outdated(b.folder, &note)) continue;
        if (!note.empty()) note = " New: " + note;
        r.push_back(grow_action(b.label, [&b] {
            gMenu = false;
            fe9_modbuild_build(b.step);
        }, std::string("Your ") + b.what + " were made by an older version of the game. Builds them again from your disc, "
           "then a restart." + note));
    }
    std::vector<Mod*> order;   /* the battle models last, with their rows below them */
    for (Mod& m : gMods)
        if (m.id != "battle-models") order.push_back(&m);
    for (Mod& m : gMods)
        if (m.id == "battle-models") order.push_back(&m);
    for (Mod* mp : order) {
        Mod& m = *mp;
        if (texturesMod(m.id) || m.id == "hd-textures") continue;   /* switched on the Textures page */
        GRow t;
        t.kind = GRow::Toggle;
        t.label = m.id == "hd-textures" ? "HD textures" : m.id == "hd-folder" ? "HD texture folder" : m.id == "battle-models" ? "Battle models on the map"
                : m.id;
        t.names = {"Off", "On"};
        t.cur = modOn(m) ? 1 : 0;
        std::string id = m.id;
        t.set = [id](int v) {
            fe9_setting_set(("mods." + id).c_str(), v ? "on" : "off");
            fe9_mods_settings_changed();
        };
        size_t n = 0;
        for (int c = 0; c < kNumCats; c++) n += m.group[c].registrations.size();
        t.help = m.id == "hd-textures" ? "The upscaled texture pack (4x)."
               : m.id == "battle-models" ? "Units on the map shown with their battle models. Takes effect after a restart."
               : std::string("Mod folder ") + m.id + (m.hasFiles ? " (game files: after a restart)." : ".");
        if (n) t.help += " " + std::to_string(n) + " textures active.";
        r.push_back(t);
    }
    if (battle) {
        GRow s = grow_section("Battle Model Settings", "Battle Models Settings",
                              "Size, weapons and motions of the battle models on the map.");
        s.indent = 1;
        r.push_back(s);
        GRow g = grow_action("Regenerate Battle Models", [] {
            gMenu = false;
            fe9_modbuild_build("battle");
        }, "Builds the battle models on the map again from your disc (a few minutes, then a restart).");
        g.indent = 1;
        r.push_back(g);
    } else {   /* the switch greyed out until the models are there */
        GRow t;
        t.kind = GRow::Toggle;
        t.label = "Battle models on the map";
        t.names = {"Off", "On"};
        t.cur = 0;
        t.enabled = false;
        t.help = "Units on the map shown with their battle models. Generate them first (below).";
        r.push_back(t);
        GRow g = grow_action("Generate Battle Models", [] {
            gMenu = false;
            fe9_modbuild_build("battle");
        }, "Builds the battle models on the map from your disc (a few minutes, then a restart).");
        g.indent = 1;
        r.push_back(g);
    }
    r.push_back(grow_toggle("Danger zone", "map.danger_zone",
                            "Where enemies can attack next turn. On / off in game: " + fe9_input_binding_text("danger") + "."));
    r.push_back(grow_choice("Danger zone colour", "map.danger_color", {"yellow", "green", "pink", "white", "original"},
                            {"Yellow", "Green", "Pink", "White", "Game colour"}, "Colour of the danger zone tiles.", "yellow"));
    r.back().indent = 1;
    /* the other mods made from the disc, one package: only while a part of it is not there */
    if (!have("sharp-font") || !have("button-icons"))
        r.push_back(grow_action("Build HD Sharp Font and HD Button Icons", [] {
            gMenu = false;
            fe9_modbuild_build("font,icons");
        }, "The game's fonts redrawn sharp, and the Xbox, PlayStation and Switch button icons. Built from your disc, "
           "then a restart."));
    /* a folder of the player's own: an HD texture pack, used in place (the mod "hd-folder") */
    const char* hd = fe9_setting("mods.hd_folder");
    const bool haveHd = hd && *hd;
    GRow set = grow_action("Set Mod Folder...", [] { fe9_modbuild_choose_hd(); },
                           std::string("A folder with your HD texture pack (Dolphin format, tex1_ files), used right from "
                                       "there. ") +
                               (haveHd ? std::string("Now: ") + hd : std::string("No folder chosen yet.")));
    set.enabled = !fe9_modbuild_choosing();
    bool bad = false;
    const std::string note = hdFolderNote(&bad);
    if (!note.empty()) set.help = note + (haveHd ? std::string(" Now: ") + hd : "");
    r.push_back(set);
    if (bad) r.push_back(grow_info("The chosen folder is no HD texture pack for this game.", true));
    r.push_back(grow_action("Show Mod Folder in " FE9_FILE_MANAGER, [] { fe9_reveal_folder(gModsRoot); },
                            "Put your own mods here, one folder each. " + gModsRoot));
}

void fe9_rows_battle_models(GRows& r) {
    r.push_back(grow_choice("Size", "map.battle_models_scale", {"1.4", "1.6", "1.8", "2", "2.2"},
                            {"1.4", "1.6", "1.8", "2.0", "2.2"}, "Size of the battle models on the map (1.8 by default).", "1.8"));
    r.push_back(grow_choice("Mounted units", "map.battle_models_mount_scale", {"1", "1.1", "1.2", "1.3"},
                            {"1.0", "1.1", "1.2", "1.3"}, "Horses, pegasi and wyverns with their riders, on top of the size.", "1.1"));
    r.push_back(grow_choice("Riders", "map.battle_models_rider_scale", {"1", "1.15", "1.3", "1.5"},
                            {"1.0", "1.15", "1.3", "1.5"}, "The rider on a mount.", "1.3"));
    r.push_back(grow_toggle("Weapons", "map.battle_models_weapons", "The equipped weapon in the hand. After a restart.", 1));
    r.push_back(grow_toggle("Map motions", "map.battle_models_map_motions", "The map's walk and idle motions where the mod has them.", 1));
    r.push_back(grow_toggle("Wyvern saddle", "map.battle_models_wyvern_saddle", "The rider of a wyvern sits in the saddle.", 1));
    r.push_back(grow_info("Sizes apply when a unit's model is drawn again (next map or after a move)."));
}

void fe9_rows_tempo(GRows& r) {
    r.push_back(grow_choice("Battle scenes", "speed.battle", {"1", "1.5", "2", "3"}, {"1x", "1.5x", "2x", "3x"},
                            "Speed of the battle scenes.", "1"));
    r.push_back(grow_choice("Enemy phase", "speed.enemy", {"1", "2", "3", "5"}, {"1x", "2x", "3x", "5x"},
                            "Speed of the enemy (and other) phases.", "1"));
    r.push_back(grow_choice("Exp and Level up animation", "speed.windows", {"1", "1.5", "2", "2.5", "3"},
                            {"1x", "1.5x", "2x", "2.5x", "3x"},
                            "Speed of the EXP bar and the level-up window.", "1"));
}

void fe9_rows_text(GRows& r) {
    r.push_back(grow_toggle("Instant text", "text.instant", "Whole pages appear at once (like Text Speed Max)."));
    r.push_back(grow_choice("Auto-advance", "text.auto", {"off", "slow", "normal", "fast"}, {"Off", "Slow", "Normal", "Fast"},
                            "Pages turn by themselves after a reading pause.", "off"));
}

void fe9_rows_rules(GRows& r) {
    r.push_back(grow_choice("Level-ups", "rules.levelups", {"original", "fixed", "max"}, {"Random (original)", "Average", "Maximum"},
                            "Random (original): as in the game. Average: each stat rises as often as its growth rate gives. Maximum: every stat with a growth rate rises.",
                            "original"));
    r.push_back(grow_info("Stat caps and the bonus EXP rules still apply."));
}

static void rewindNowRows(GRows& r) {
    int left = fe9_rewind_uses_left();
    GRow a = grow_action("Rewind now", [] {
        gMenu = false;
        gRewindWant = true;
    }, "Closes this menu and opens the list of rewind points (map, your phase).");
    a.enabled = fe9_rewind_ready() && fe9_rewind_count() >= 2 && left > 0;
    r.push_back(a);
    r.push_back(grow_info(std::to_string(fe9_rewind_count()) + " points this chapter, " +
                          (left >= 99 ? std::string("unlimited uses") : left == 1 ? std::string("1 use left") : std::to_string(left) + " uses left") +
                          ". Also in the map menu, or the " + fe9_input_binding_text("rewind") + "."));
}
void fe9_rows_rewind(GRows& r) {
    r.push_back(grow_toggle("Rewind", "rewind.enabled",
                            "Step back to the start of a player phase or to the moment after one of your actions. In game: " +
                                fe9_input_binding_text("rewind") + " or the map menu."));
    /* the settings only for what is on (Enzo, 2026-12-24) */
    if (fe9_rewind_enabled()) r.push_back(grow_choice("Uses per chapter", "rewind.per_chapter", {"1", "3", "5", "10", "0"}, {"1", "3", "5", "10", "Unlimited"},
                            "How often you can rewind in one chapter.", "3"));
    auto random = [&](const char* help) {
        r.push_back(grow_choice("Random numbers", "rewind.rng", {"same", "new"}, {"Keep", "Reroll"},
                                help, "same"));
    };
    if (fe9_rewind_enabled()) {
        random(fe9_checkpoints_enabled() ? "Keep: the same action gives the same result. Reroll: a repeated attack can turn out differently. Also for checkpoints."
                                         : "Keep: the same action gives the same result. Reroll: a repeated attack can turn out differently.");
        rewindNowRows(r);
    }
    fe9_rows_checkpoints(r);
    if (fe9_checkpoints_enabled() && !fe9_rewind_enabled())
        random("After loading a checkpoint. Keep: the same action gives the same result. Reroll: a repeated attack can turn out differently.");
}

void fe9_rows_restart(GRows& r) {
    GRow a = grow_action("Restart now", [] { fe9_mods_restart_list(0); },
                         "Closes this menu and asks where to start: battle preparations, base or chapter start.");
    int n = fe9_restart_options(nullptr);
    a.enabled = fe9_restart_ready() && n > 0;
    r.push_back(a);
    r.push_back(grow_toggle("Offer on Game Over", "restart.gameover",
                            "After a Game Over, choose where to start the chapter again instead of going to the title.", 1));
    if (!fe9_restart_ready()) r.push_back(grow_info("Only on the map, in your own phase."));
    else if (n == 0) r.push_back(grow_info("Not possible for this save: it was made before this option existed."));
}

void fe9_mods_hd_folder_changed(void) { fe9_mods_hd_folder_changed_c(); }
