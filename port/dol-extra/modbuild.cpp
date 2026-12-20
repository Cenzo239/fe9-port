/* modbuild.cpp: "Mods from your disc" (docs/port/RELEASE.md). A release holds no mods made from
 * the game; this window builds them from the player's own disc with the bundled Python and
 * tools/mods/build_all.py, and lets the player point the game at an HD texture pack folder.
 *
 * Shown once on the first start of the app (settings.ini mods.setup = done afterwards) and from
 * the mod menu ("Build Mods from Disc…"). While it is open the game waits (fe9_mods_menu_open).
 *
 * Where the builder is:
 *   FE9_MODBUILDER     build_all.py      default: app bundle Contents/Resources/modbuilder/,
 *   FE9_MODBUILDER_PY  its Python                 AppImage $APPDIR/usr/share/fe9/modbuilder/,
 *                                                 else tools/mods/build_all.py of the checkout
 *   The package also carries the button glyphs (modbuilder/glyphs, Kenney Input Prompts, CC0)
 *   and, outside macOS, the vector fonts for the sharp font (modbuilder/fonts).
 * HD texture folder: settings.ini mods.hd_folder (any Dolphin-format pack, used in place;
 * mods.cpp loads it as the mod "hd-folder").
 */
#include <imgui.h>

#include "fe9/mods.h"

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#ifndef _WIN32
#include <signal.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
extern char** environ;
#endif
#if defined(__APPLE__)
#include <mach-o/dyld.h>
#endif

namespace fs = std::filesystem;

const char* fe9_disc_path(void);                                 /* dol_data.cpp */
extern "C" const char* fe9_user_dir(void);                       /* app_mac.cpp */
extern "C" int fe9_app_mode(void);
extern "C" int fe9_choose_folder(const char* prompt, char* out, int n);
void fe9_mods_hd_folder_changed(void);                           /* mods.cpp */

namespace {

struct Step {
    const char* id;
    const char* title;
    const char* about;
    bool want = true;
    int done = 0, total = 0;
    int state = 0;      /* 0 waiting, 1 running, 2 ok, 3 failed, 4 skipped */
    std::string msg;
};
Step gSteps[] = {
    {"font", "Sharp font", "Game fonts redrawn with a vector font, crisp at high resolution"},
    {"icons", "Controller button icons", "Xbox, PlayStation and Switch glyphs in the button prompts"},
    {"battle", "Battle models on the map", "Units stand and walk on the map with their battle models"},
};
constexpr int kSteps = 3;

std::atomic<bool> gOpen{false};
std::atomic<int> gPhase{0};          /* 0 ask, 1 running, 2 finished */
std::mutex gLock;                    /* gSteps progress, gDiscStep, gLog */
int gDiscDone, gDiscTotal;
std::string gLast;                   /* the builder's last line (log) */
#ifndef _WIN32
std::atomic<pid_t> gPid{0};
#endif
std::atomic<bool> gChoosing{false};
std::string gChosen;                 /* folder from the chooser thread (gLock) */
std::atomic<bool> gChosenReady{false};

std::string exeDir() {
#if defined(__APPLE__)
    char p[4096];
    uint32_t n = sizeof p;
    if (_NSGetExecutablePath(p, &n) == 0) return fs::path(p).parent_path().string();
#elif !defined(_WIN32)
    std::error_code ec;
    auto p = fs::read_symlink("/proc/self/exe", ec);
    if (!ec) return p.parent_path().string();
#endif
    return ".";
}

/* the builder: script, Python, package folder (glyphs, fonts) */
struct Builder {
    std::string script, py, dir;
};
Builder findBuilder() {
    Builder b;
    std::error_code ec;
    if (const char* s = getenv("FE9_MODBUILDER"); s && *s) b.script = s;
    if (const char* s = getenv("FE9_MODBUILDER_PY"); s && *s) b.py = s;
    std::vector<fs::path> dirs;
#if defined(__APPLE__)
    dirs.push_back(fs::path(exeDir()) / ".." / "Resources" / "modbuilder");
#else
    if (const char* a = getenv("APPDIR"); a && *a) dirs.push_back(fs::path(a) / "usr" / "share" / "fe9" / "modbuilder");
    dirs.push_back(fs::path(exeDir()) / "modbuilder");
#endif
    for (auto& d : dirs)
        if (fs::is_regular_file(d / "tools" / "mods" / "build_all.py", ec)) {
            b.dir = fs::weakly_canonical(d, ec).string();
            if (b.script.empty()) b.script = (fs::path(b.dir) / "tools" / "mods" / "build_all.py").string();
            if (b.py.empty())
                for (const char* rel : {"python/bin/python3", "../python/bin/python3"})
                    if (fs::exists(fs::path(b.dir) / rel, ec)) {
                        b.py = (fs::path(b.dir) / rel).string();
                        break;
                    }
            break;
        }
    if (b.script.empty() && fs::is_regular_file("tools/mods/build_all.py", ec))
        b.script = fs::absolute("tools/mods/build_all.py", ec).string();   /* a checkout (development) */
    if (b.py.empty()) b.py = "python3";
    return b;
}

void handleLine(const std::string& l) {
    std::lock_guard<std::mutex> g(gLock);
    gLast = l;
    char id[32] = "";
    int a = 0, b = 0;
    auto step = [&](const char* s) -> Step* {
        for (auto& x : gSteps)
            if (!strcmp(x.id, s)) return &x;
        return nullptr;
    };
    if (sscanf(l.c_str(), "PROGRESS %31s %d %d", id, &a, &b) == 3) {
        if (!strcmp(id, "disc")) gDiscDone = a, gDiscTotal = b;
        else if (Step* s = step(id)) s->done = a, s->total = b;
    } else if (sscanf(l.c_str(), "STEP %31s", id) == 1) {
        if (Step* s = step(id)) s->state = 1;
    } else if (sscanf(l.c_str(), "OK %31s", id) == 1) {
        if (!strcmp(id, "disc")) gDiscDone = gDiscTotal = 1;
        else if (Step* s = step(id)) s->state = 2, s->done = s->total = 1;
    } else if (sscanf(l.c_str(), "FAIL %31s", id) == 1) {
        if (Step* s = step(id)) {
            s->state = 3;
            size_t p = l.find(' ', 5 + strlen(id));
            s->msg = p == std::string::npos ? "" : l.substr(p + 1);
        }
    }
}

#ifndef _WIN32
void runBuilder(std::vector<std::string> args) {
    std::vector<char*> av;
    for (auto& s : args) av.push_back(const_cast<char*>(s.c_str()));
    av.push_back(nullptr);
    int pfd[2];
    if (pipe(pfd) != 0) {
        handleLine("FAIL disc cannot start the builder");
        gPhase = 2;
        return;
    }
    posix_spawn_file_actions_t fa;
    posix_spawn_file_actions_init(&fa);
    posix_spawn_file_actions_adddup2(&fa, pfd[1], 1);
    posix_spawn_file_actions_addclose(&fa, pfd[0]);
    pid_t pid = 0;
    int rc = posix_spawnp(&pid, av[0], &fa, nullptr, av.data(), environ);
    posix_spawn_file_actions_destroy(&fa);
    close(pfd[1]);
    if (rc != 0) {
        close(pfd[0]);
        for (auto& s : gSteps)
            if (s.want) s.state = 3, s.msg = "the mod builder could not be started (" + args[0] + ")";
        gPhase = 2;
        return;
    }
    gPid = pid;
    std::string buf;
    char tmp[4096];
    ssize_t n;
    while ((n = read(pfd[0], tmp, sizeof tmp)) > 0) {
        buf.append(tmp, (size_t)n);
        size_t nl;
        while ((nl = buf.find('\n')) != std::string::npos) {
            std::string l = buf.substr(0, nl);
            buf.erase(0, nl + 1);
            fprintf(stderr, "fe9-modbuild: %s\n", l.c_str());
            handleLine(l);
        }
    }
    close(pfd[0]);
    int st = 0;
    waitpid(pid, &st, 0);
    gPid = 0;
    {
        std::lock_guard<std::mutex> g(gLock);
        for (auto& s : gSteps)
            if (s.want && s.state < 2) s.state = 3, s.msg = s.msg.empty() ? "stopped" : s.msg;
    }
    gPhase = 2;
}
#endif

void start() {
    Builder b = findBuilder();
    std::string only;
    for (auto& s : gSteps) {
        s.state = s.want ? 0 : 4;
        s.done = s.total = 0;
        s.msg.clear();
        if (s.want) only += (only.empty() ? "" : ",") + std::string(s.id);
    }
    if (only.empty()) {
        gOpen = false;
        return;
    }
    gDiscDone = gDiscTotal = 0;
    /* -B: no .pyc files written into the (signed, maybe read-only) app package */
    std::vector<std::string> a = {b.py, "-B", "-I", b.script, "--disc", fe9_disc_path(), "--mods",
                                  (fs::path(fe9_user_dir()) / "mods").string(), "--only", only};
    if (!b.dir.empty()) {
        std::error_code ec;
        fs::path g = fs::path(b.dir) / "glyphs";
        if (fs::is_directory(g, ec)) a.insert(a.end(), {"--glyphs", g.string()});
        fs::path f = fs::path(b.dir) / "fonts";
        if (fs::is_regular_file(f / "latin.otf", ec)) a.insert(a.end(), {"--latin", (f / "latin.otf").string()});
        if (fs::is_regular_file(f / "jp.otf", ec)) a.insert(a.end(), {"--jp", (f / "jp.otf").string()});
    }
    if (const char* hd = fe9_setting("mods.hd_folder"); hd && *hd) a.insert(a.end(), {"--hd", hd});
    if (const char* g = getenv("FE9_MODBUILDER_GLYPHS"); g && *g) a.insert(a.end(), {"--glyphs", g});
    gPhase = 1;
#ifndef _WIN32
    std::thread(runBuilder, a).detach();
#else
    for (auto& s : gSteps)
        if (s.want) s.state = 3, s.msg = "not available on Windows yet";
    gPhase = 2;
#endif
}

void restart() {
#ifndef _WIN32
#if defined(__APPLE__)
    char p[4096];
    uint32_t n = sizeof p;
    if (_NSGetExecutablePath(p, &n) != 0) return;
#else
    char p[4096];
    ssize_t n = readlink("/proc/self/exe", p, sizeof p - 1);
    if (n <= 0) return;
    p[n] = 0;
    if (const char* ai = getenv("APPIMAGE"); ai && *ai) snprintf(p, sizeof p, "%s", ai);   /* the AppImage again */
#endif
    fflush(nullptr);
    char* av[] = {p, nullptr};
    execv(p, av);
    perror("fe9-modbuild: restart");
#endif
}

void chooseHd() {
    if (gChoosing.exchange(true)) return;
    std::thread([] {
        char buf[4096];
        if (fe9_choose_folder("Choose the folder of your HD texture pack (Dolphin format, tex1_ files)", buf, sizeof buf)) {
            std::lock_guard<std::mutex> g(gLock);
            gChosen = buf;
            gChosenReady = true;
        }
        gChoosing = false;
    }).detach();
}

void hdRow() {
    if (gChosenReady.exchange(false)) {
        std::string c;
        {
            std::lock_guard<std::mutex> g(gLock);
            c = gChosen;
        }
        fe9_setting_set("mods.hd_folder", c.c_str());
        fe9_mods_hd_folder_changed();
    }
    const char* hd = fe9_setting("mods.hd_folder");
    ImGui::TextUnformatted("HD textures (your own pack)");
    ImGui::TextDisabled("A folder with Dolphin-style tex1_... files, e.g. Dolphin's Load/Textures/GFEE01");
    ImGui::TextDisabled("or one you upscaled yourself. Used in place, not copied.");
    ImGui::TextWrapped("%s", hd && *hd ? hd : "No folder chosen.");
    ImGui::BeginDisabled(gChoosing.load());
    if (ImGui::Button("Choose Folder...")) chooseHd();
    ImGui::EndDisabled();
    if (hd && *hd) {
        ImGui::SameLine();
        if (ImGui::Button("Remove")) {
            fe9_setting_set("mods.hd_folder", "");
            fe9_mods_hd_folder_changed();
        }
    }
}

/* test hook (no mouse needed): FE9_MODBUILD_AUTO=build[,restart] presses "Build Mods" and,
   when the build is done, "Restart Now", each after FE9_MODBUILD_AUTO_DELAY frames (default
   300) in that state, so a screenshot can be taken first */
bool autoPress(const char* what) {
    static int last = -1, frames = 0;
    const char* e = getenv("FE9_MODBUILD_AUTO");
    if (!e || !strstr(e, what)) return false;
    int phase = gPhase.load();
    if (phase != last) last = phase, frames = 0;
    const char* d = getenv("FE9_MODBUILD_AUTO_DELAY");
    if (++frames < (d && *d ? atoi(d) : 300)) return false;
    fprintf(stderr, "fe9-modbuild: FE9_MODBUILD_AUTO presses %s\n", what);
    frames = 0;
    return true;
}

void window() {
    ImGuiIO& io = ImGui::GetIO();
    ImVec2 ds = io.DisplaySize;
    float w = ds.x * 0.7f > 620.f ? 620.f : ds.x * 0.7f;
    ImGui::SetNextWindowPos(ImVec2(ds.x * 0.5f, ds.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(w, 0), ImGuiCond_Always);
    ImGuiWindowFlags fl = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_AlwaysAutoResize |
                          ImGuiWindowFlags_NoSavedSettings;
    if (!ImGui::Begin("Mods from your disc", nullptr, fl)) {
        ImGui::End();
        return;
    }
    int phase = gPhase.load();
    if (phase == 0) {
        ImGui::TextWrapped("These extras are made from your own copy of the game and saved only in your user folder. "
                           "You can switch each one on or off in the mod menu later.");
        ImGui::Spacing();
        for (auto& s : gSteps) {
            ImGui::Checkbox(s.title, &s.want);
            ImGui::Indent();
            ImGui::TextDisabled("%s", s.about);
            ImGui::Unindent();
        }
        ImGui::Separator();
        hdRow();
        ImGui::Separator();
        if (ImGui::Button("Later")) {
            fe9_setting_set("mods.setup", "done");
            gOpen = false;
        }
        ImGui::SameLine();
        if (ImGui::Button("Build Mods") || autoPress("build")) {
            fe9_setting_set("mods.setup", "done");
            start();
        }
    } else {
        std::lock_guard<std::mutex> g(gLock);
        ImGui::TextUnformatted(phase == 1 ? "Building mods..." : "Finished");
        ImGui::Spacing();
        float disc = gDiscTotal ? (float)gDiscDone / (float)gDiscTotal : 0.f;
        ImGui::TextUnformatted("Reading your disc");
        ImGui::ProgressBar(disc, ImVec2(-1, 0), disc >= 1.f ? "Done" : "");
        bool anyOk = false;
        for (auto& s : gSteps) {
            if (s.state == 4) continue;
            ImGui::TextUnformatted(s.title);
            float f = s.state == 2 ? 1.f : s.total ? (float)s.done / (float)s.total : 0.f;
            const char* lab = s.state == 2 ? "Done" : s.state == 3 ? "Failed" : s.state == 1 ? "" : "Waiting";
            ImGui::ProgressBar(f, ImVec2(-1, 0), lab);
            if (s.state == 3 && !s.msg.empty()) ImGui::TextColored(ImVec4(1.f, 0.6f, 0.4f, 1.f), "%s", s.msg.c_str());
            anyOk |= s.state == 2;
        }
        ImGui::TextDisabled("Saved to %s", (fs::path(fe9_user_dir()) / "mods").string().c_str());
        ImGui::Separator();
        if (phase == 1) {
#ifndef _WIN32
            if (ImGui::Button("Cancel") && gPid.load() > 0) kill(gPid.load(), SIGTERM);
#endif
        } else {
            if (anyOk) {
                ImGui::TextWrapped("The new mods are used after a restart of the game.");
                if (ImGui::Button("Restart Now") || autoPress("restart")) restart();
                ImGui::SameLine();
            }
            if (ImGui::Button(anyOk ? "Later" : "Close")) {
                gOpen = false;
                gPhase = 0;
            }
        }
    }
    ImGui::End();
}

}  // namespace

/* game thread, inside an ImGui frame (mods.cpp fe9_mods_frame) */
void fe9_modbuild_frame(int frame) {
    static bool asked;
    if (!asked && frame > 60) {   /* first start of the app: ask once */
        asked = true;
        const char* s = fe9_setting("mods.setup");
        if (fe9_app_mode() && !(s && *s) && !getenv("FE9_NO_MODS_SETUP")) gOpen = true;
    }
    if (gOpen.load()) window();
}
int fe9_modbuild_open(void) { return gOpen.load(); }
void fe9_modbuild_show(void) {
    if (gPhase.load() == 2) gPhase = 0;
    gOpen = true;
}
