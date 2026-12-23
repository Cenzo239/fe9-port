/* update.cpp: "Updates" in the mod menu (docs/port/UPDATE.md). The game goes online only when the
 * player presses "Check for Updates" or "Install", or has switched on "Check at Start".
 *
 * tools/mods/app_update.py (run with the package's Python) asks GitHub, downloads and checks the
 * package and lays the new files out in <game folder>/.fepor-update/new. The rest is done here:
 *
 *   install   the entries of new/ take the place of those in the game folder, which go to old/
 *             (AppImage: one file; Mac: the .app; Windows: what lies next to fe9_host.exe). A
 *             running program can be renamed on all three systems. Never touched: "Path of
 *             Radiance Data" and anything the package does not hold. Then the game restarts.
 *   confirm   the new version ran kConfirmFrames game frames: old/ is deleted.
 *   roll back the new version was started once and neither got that far nor was closed by the
 *             player: at its next start it puts the old files back and starts them.
 *
 * <user dir>/update-state.ini remembers this between the starts:
 *   state = pending | failed, from, to = versions, dir = game folder, starts = 0 | 1
 *
 * Tests: FE9_UPDATE_API=http://127.0.0.1:PORT (app_update.py), FE9_UPDATE_AUTO=check,install
 * (presses the entries), FE9_UPDATE_CRASH=1 (a new version dies during its first start).
 */
#include <imgui.h>

#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_process.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_misc.h>

#include "fe9/gamemenu.h"
#include "fe9/mods.h"
#include "fe9/update.h"

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#if defined(__APPLE__)
#include <mach-o/dyld.h>
#elif defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

namespace fs = std::filesystem;

extern "C" const char* fe9_user_dir(void);   /* app_mac.cpp */
extern "C" int fe9_app_mode(void);
extern "C" int fe9_app_automated(void);
void fe9_restart_game(void);                 /* modbuild.cpp */

namespace {

constexpr const char* kWork = ".fepor-update";            /* app_update.py WORK */
constexpr const char* kData = "Path of Radiance Data";    /* app_update.py DATA */
constexpr const char* kProgram = "fe9_host.exe";
constexpr const char* kPage = "https://github.com/Cenzo239/fe9-port/releases/latest";
constexpr int kConfirmFrames = 600;                       /* about 10 s of the game */

/* ---- the installed game ---- */

struct App {
    fs::path dir;       /* the folder it lies in; empty: not a package (a checkout) */
    std::string name;   /* its entry there: AppImage / .app; "" on Windows (several) */
};
App findApp() {
    App a;
#if defined(__APPLE__)
    char p[4096];
    uint32_t n = sizeof p;
    if (_NSGetExecutablePath(p, &n) != 0) return a;
    std::error_code ec;
    fs::path exe = fs::weakly_canonical(p, ec), app = exe.parent_path().parent_path().parent_path();
    if (ec || app.extension() != ".app") return a;
    a.dir = app.parent_path();
    a.name = app.filename().string();
#elif defined(_WIN32)
    wchar_t w[4096];
    DWORD n = GetModuleFileNameW(nullptr, w, 4096);
    std::error_code ec;
    if (!n || n >= 4096) return a;
    fs::path exe(w);
    if (exe.filename() == kProgram && fs::is_directory(exe.parent_path() / "modbuilder", ec)) a.dir = exe.parent_path();
#else
    /* the variables may come from another AppImage that started this program */
    const char *ai = getenv("APPIMAGE"), *mnt = getenv("APPDIR");
    std::error_code ec;
    fs::path exe = fs::read_symlink("/proc/self/exe", ec);
    if (ec || !ai || !*ai || !mnt || !*mnt) return a;
    if (exe.string().rfind(std::string(mnt) + "/", 0) != 0 || !fs::is_regular_file(ai, ec)) return a;
    a.dir = fs::path(ai).parent_path();
    a.name = fs::path(ai).filename().string();
#endif
    return a;
}
const App& app() {
    static const App a = findApp();
    return a;
}
fs::path workDir() { return app().dir / kWork; }

/* can the game replace itself where it lies? (a read-only folder, the mounted .dmg, a Mac app
   that was not moved out of Downloads yet) */
bool replaceable() {
    if (app().dir.empty()) return false;
    std::error_code ec;
    const fs::path t = app().dir / ".fepor-write-test";
    fs::remove(t, ec);
    if (!fs::create_directory(t, ec) || ec) return false;
    fs::remove(t, ec);
    return !ec;
}

/* ---- update-state.ini ---- */

using State = std::map<std::string, std::string>;
fs::path statePath() { return fs::path(fe9_user_dir()) / "update-state.ini"; }
State readState() {
    State s;
    std::ifstream f(statePath());
    for (std::string l; std::getline(f, l);) {
        if (!l.empty() && l.back() == '\r') l.pop_back();
        if (size_t e = l.find(" = "); e != std::string::npos) s[l.substr(0, e)] = l.substr(e + 3);
    }
    return s;
}
bool writeState(const State& s) {
    std::error_code ec;
    fs::path p = statePath(), t = p;
    t += ".tmp";
    {
        std::ofstream f(t, std::ios::binary | std::ios::trunc);
        for (auto& [k, v] : s) f << k << " = " << v << "\n";
        if (!f.flush()) return false;
    }
    fs::rename(t, p, ec);   /* replaces, on Windows too */
    return !ec;
}
void clearState() {
    std::error_code ec;
    fs::remove(statePath(), ec);
}
std::atomic<bool> gPending{false};   /* this is the first start of a new version */

/* ---- swapping ---- */

/* a virus scanner may hold a fresh file for a moment (Windows) */
bool moveEntry(const fs::path& from, const fs::path& to, std::string& err) {
    std::error_code ec;
#ifdef _WIN32
    for (int k = 0; k < 40; k++) {
        fs::rename(from, to, ec);
        if (!ec) return true;
        Sleep(100);
    }
#else
    fs::rename(from, to, ec);
    if (!ec) return true;
#endif
    err = from.filename().string() + ": " + ec.message();
    fprintf(stderr, "fe9-update: cannot move %s\n", err.c_str());
    return false;
}
/* the program last: until then the old one is there and can put everything back */
std::vector<std::string> entries(const fs::path& d) {
    std::vector<std::string> v;
    std::error_code ec;
    for (auto& e : fs::directory_iterator(d, ec))
        if (std::string n = e.path().filename().string(); n != kData && n != kWork) v.push_back(n);
    std::sort(v.begin(), v.end(), [](const std::string& a, const std::string& b) {
        return std::make_pair(a == kProgram, a) < std::make_pair(b == kProgram, b);
    });
    return v;
}
/* old/ back into the game folder (what is there now goes to new/) */
bool putBack() {
    std::error_code ec;
    std::string err;
    const fs::path w = workDir();
    fs::create_directories(w / "new", ec);
    bool ok = true;
    for (const std::string& n : entries(w / "old")) {
        if (fs::exists(fs::symlink_status(app().dir / n, ec))) {
            fs::remove_all(w / "new" / n, ec);
            if (!moveEntry(app().dir / n, w / "new" / n, err)) {
                ok = false;
                continue;
            }
        }
        ok &= moveEntry(w / "old" / n, app().dir / n, err);
    }
    return ok;
}
bool swapIn(std::string& err) {
    std::error_code ec;
    const fs::path w = workDir();
    const std::vector<std::string> names = entries(w / "new");
    if (names.empty()) {
        err = "the new files are gone";
        return false;
    }
    fs::remove_all(w / "old", ec);
    fs::create_directories(w / "old", ec);
    if (!fs::is_empty(w / "old", ec) || ec) {
        err = "old files are in the way";
        return false;
    }
    for (const std::string& n : names) {
        const bool had = fs::exists(fs::symlink_status(app().dir / n, ec));
        if ((had && !moveEntry(app().dir / n, w / "old" / n, err)) || !moveEntry(w / "new" / n, app().dir / n, err)) {
            putBack();
            return false;
        }
    }
    return true;
}

/* ---- asking and downloading: app_update.py in a thread ---- */

enum Phase { Idle, Checking, Newest, Available, Loading, Ready, Failed };
struct Status {
    Phase phase = Idle;
    std::string version, url, error;
    std::vector<std::string> notes;
    long long size = 0, done = 0;
    bool verifying = false;
};
std::mutex gLock;
Status gStatus;                      /* gLock */
std::atomic<bool> gBusy{false}, gCancel{false};
std::string gRolledBack;             /* boot: the version that did not start (game thread) */
int gFrame, gPageFrame = -100;       /* game thread */

Status status() {
    std::lock_guard<std::mutex> g(gLock);
    return gStatus;
}

void handleLine(const std::string& l, std::vector<std::string>& notes, std::string& url) {
    std::lock_guard<std::mutex> g(gLock);
    char v[32] = "";
    long long a = 0, b = 0;
    if (l.rfind("NOTE ", 0) == 0) {
        notes.push_back(l.substr(5));
    } else if (l.rfind("URL ", 0) == 0) {
        url = l.substr(4);
    } else if (sscanf(l.c_str(), "FOUND %31s %lld", v, &a) == 2) {
        gStatus = {};
        gStatus.phase = Available;
        gStatus.version = v;
        gStatus.size = a;
        gStatus.notes = notes;
        gStatus.url = url;
    } else if (l == "NONE") {
        gStatus = {};
        gStatus.phase = Newest;
    } else if (l.rfind("FAIL ", 0) == 0) {
        gStatus.phase = Failed;
        gStatus.error = l.substr(5);
    } else if (sscanf(l.c_str(), "PROGRESS %lld %lld", &a, &b) == 2) {
        gStatus.done = a;
    } else if (l == "CHECKING") {
        gStatus.verifying = true;
    } else if (l == "READY") {
        gStatus.phase = Ready;
    }
}

void runScript(std::vector<std::string> args) {
    std::vector<const char*> av;
    for (auto& s : args) av.push_back(s.c_str());
    av.push_back(nullptr);
    SDL_PropertiesID p = SDL_CreateProperties();
    SDL_SetPointerProperty(p, SDL_PROP_PROCESS_CREATE_ARGS_POINTER, (void*)av.data());
    SDL_SetNumberProperty(p, SDL_PROP_PROCESS_CREATE_STDIN_NUMBER, SDL_PROCESS_STDIO_NULL);
    SDL_SetNumberProperty(p, SDL_PROP_PROCESS_CREATE_STDOUT_NUMBER, SDL_PROCESS_STDIO_APP);
    SDL_SetBooleanProperty(p, SDL_PROP_PROCESS_CREATE_STDERR_TO_STDOUT_BOOLEAN, true);
    SDL_SetBooleanProperty(p, SDL_PROP_PROCESS_CREATE_BACKGROUND_BOOLEAN, true);   /* Windows: no console window */
    SDL_Process* proc = SDL_CreateProcessWithProperties(p);
    SDL_DestroyProperties(p);
    if (!proc) fprintf(stderr, "fe9-update: cannot start %s: %s\n", args[0].c_str(), SDL_GetError());
    std::vector<std::string> notes;
    std::string buf, url;
    bool ended = false;
    for (SDL_IOStream* io = proc ? SDL_GetProcessOutput(proc) : nullptr; io && !gCancel;) {
        char tmp[4096];
        size_t n = SDL_ReadIO(io, tmp, sizeof tmp);
        if (!n) {
            if (ended || SDL_GetIOStatus(io) == SDL_IO_STATUS_EOF) break;
            int code;
            ended = SDL_WaitProcess(proc, false, &code);   /* one more read: its last lines */
            if (!ended) SDL_Delay(30);
            continue;
        }
        buf.append(tmp, n);
        for (size_t nl; (nl = buf.find('\n')) != std::string::npos; buf.erase(0, nl + 1)) {
            std::string l = buf.substr(0, nl);
            if (!l.empty() && l.back() == '\r') l.pop_back();
            if (l.rfind("PROGRESS ", 0) != 0 && l.rfind("NOTE ", 0) != 0) fprintf(stderr, "fe9-update: %s\n", l.c_str());
            handleLine(l, notes, url);
        }
    }
    if (proc) SDL_DestroyProcess(proc);   /* cancelled: the script's next line fails, it cleans up and ends */
    {
        std::lock_guard<std::mutex> g(gLock);
        if (gCancel) {
            gStatus.phase = Available;
        } else if (gStatus.phase == Checking || gStatus.phase == Loading) {
            gStatus.phase = Failed;
            gStatus.error = "The updater could not be started.";
        }
    }
    gBusy = false;
}

bool start(const char* what, const std::string& want = {}) {
    if (gBusy.exchange(true)) return false;
    std::string py, dir;
    fe9_modbuild_tools(py, dir);
#if defined(__APPLE__)
    const char* platform = "macos";
#elif defined(_WIN32)
    const char* platform = "windows";
#else
    const char* platform = "linux";
#endif
    std::vector<std::string> a = {py, "-B", "-I", "-X", "utf8", (fs::path(dir) / "app_update.py").string(), what,
                                  "--version", fe9_version(), "--platform", platform, "--tmp", fe9_user_dir()};
    if (!want.empty()) {
        a.insert(a.end(), {"--want", want, "--dir", app().dir.string()});
        if (!app().name.empty()) a.insert(a.end(), {"--name", app().name});
    }
    gCancel = false;
    std::thread(runScript, a).detach();
    return true;
}
void check() {
    if (gBusy) return;
    {
        std::lock_guard<std::mutex> g(gLock);
        gStatus = {};
        gStatus.phase = Checking;
    }
    gRolledBack.clear();
    if (readState()["state"] == "failed") clearState();
    start("check");
}
void install() {
    if (gBusy || gPending) return;
    std::string want;
    {
        std::lock_guard<std::mutex> g(gLock);
        if (gStatus.version.empty()) return;
        want = gStatus.version;
        gStatus.phase = Loading;
        gStatus.done = 0;
        gStatus.verifying = false;
    }
    start("fetch", want);
}
void swapAndRestart() {
    Status s = status();
    if (s.phase != Ready || gBusy) return;
    std::string err;
    State st = {{"state", "pending"}, {"from", fe9_version()}, {"to", s.version}, {"dir", app().dir.string()}, {"starts", "0"}};
    if (!writeState(st)) err = "the settings folder cannot be written";
    else if (swapIn(err)) {
        fprintf(stderr, "fe9-update: version %s in place, restart\n", s.version.c_str());
        fe9_restart_game();   /* returns only when that failed: the new version starts next time */
        std::lock_guard<std::mutex> g(gLock);
        gStatus.phase = Newest;
        gStatus.error = "Version " + s.version + " is installed. Close the game and start it again.";
        return;
    }
    clearState();
    std::error_code ec;
    fs::remove_all(workDir(), ec);
    std::lock_guard<std::mutex> g(gLock);
    gStatus.phase = Failed;
    gStatus.error = "The game could not replace its files (" + err + "). Your version stays as it is.";
}

void openPage() {
    std::string url = status().url;
    if (url.empty()) url = kPage;
#if defined(__linux__)
    /* the browser must not use the package's libraries (AppRun LD_LIBRARY_PATH) */
    SDL_Environment* env = SDL_CreateEnvironment(true);
    SDL_UnsetEnvironmentVariable(env, "LD_LIBRARY_PATH");
    const char* av[] = {"xdg-open", url.c_str(), nullptr};
    SDL_PropertiesID p = SDL_CreateProperties();
    SDL_SetPointerProperty(p, SDL_PROP_PROCESS_CREATE_ARGS_POINTER, (void*)av);
    SDL_SetPointerProperty(p, SDL_PROP_PROCESS_CREATE_ENVIRONMENT_POINTER, env);
    SDL_SetBooleanProperty(p, SDL_PROP_PROCESS_CREATE_BACKGROUND_BOOLEAN, true);
    SDL_Process* proc = SDL_CreateProcessWithProperties(p);
    SDL_DestroyProperties(p);
    SDL_DestroyEnvironment(env);
    if (!proc) fprintf(stderr, "fe9-update: xdg-open: %s\n", SDL_GetError());
    else SDL_DestroyProcess(proc);
#else
    if (!SDL_OpenURL(url.c_str())) fprintf(stderr, "fe9-update: %s: %s\n", url.c_str(), SDL_GetError());
#endif
}

std::string rolledBackText() {
    return "Version " + gRolledBack + " did not start properly. Version " + fe9_version() + " is back.";
}
std::string loadingText(const Status& s) {
    if (s.verifying) return "Checking version " + s.version + "...";
    const int pc = s.size > 0 ? (int)std::min(100LL, s.done * 100 / s.size) : 0;
    return "Downloading version " + s.version + ": " + std::to_string(pc) + " %";
}
const char kOnline[] = "Asks GitHub whether there is a newer version. Without this the game never goes online.";
const char kAuto[] = "Asks GitHub once at every start of the game and shows a note when there is a newer version. "
                     "Nothing is downloaded by itself.";
}  // namespace

/* the mod menu page "Updates" (gamemenu.cpp) */
void fe9_rows_updates(GRows& r) {
    gPageFrame = gFrame;
    const Status s = status();
    r.push_back(grow_info(std::string("Installed: version ") + fe9_version()));
    if (!gRolledBack.empty()) r.push_back(grow_info(rolledBackText(), true));
    static bool sCan;
    static int sAge;
    if (sAge-- <= 0) sCan = replaceable(), sAge = 300;   /* the page is built every frame */
    GRow page = grow_action("Open the Download Page", openPage, "Opens the game's release page on GitHub in your browser.");
    switch (s.phase) {
    case Checking: {   /* where "Check for Updates" was: a second press must not reach the row below */
        GRow w = grow_action("Asking GitHub...", nullptr, "Looks for a newer version.");
        w.enabled = false;
        r.push_back(w);
        break;
    }
    case Newest:
        r.push_back(grow_info(s.error.empty() ? "This is the newest version." : s.error));
        break;
    case Failed:
        r.push_back(grow_info(s.error, true));
        break;
    case Loading: {
        r.push_back(grow_info(loadingText(s)));
        r.push_back(grow_action("Cancel", [] { gCancel = true; }, "Stops the download. Your version stays as it is."));
        break;
    }
    case Ready:
        r.push_back(grow_info("Version " + s.version + " is ready."));
        r.push_back(grow_action("Restart Now", swapAndRestart, "Installs version " + s.version + " and restarts the game. "
                                "Save first: what you did since your last save is lost."));
        break;
    case Available:
        r.push_back(grow_info("Version " + s.version + " is available.", true));
        if (sCan) {
            GRow a = grow_action("Install Version " + s.version, install,
                                 "Save first: the game restarts by itself after the download (" +
                                     std::to_string((s.size + (1 << 19)) >> 20) +
                                     " MB), and what you did since your last save is lost. Saves, settings and mods stay.");
            a.enabled = !gPending && !gBusy;
            r.push_back(a);
        } else {
            r.push_back(grow_info(app().dir.empty() ? "This copy of the game cannot replace itself."
#ifdef __APPLE__
                                  : "The game cannot replace itself where it is now. Move it to Applications, or download "
                                    "the new version.",
#else
                                  : "The game cannot write to its own folder. Please download the new version.",
#endif
                                  true));
            r.push_back(page);
        }
        break;
    default:
        break;
    }
    if (s.phase == Idle || s.phase == Newest || s.phase == Failed) {
        GRow c = grow_action("Check for Updates", check, kOnline);
        c.enabled = !gBusy;
        r.push_back(c);
    }
    if (s.phase == Failed) r.push_back(page);
    r.push_back(grow_toggle("Check at Start", "updates.auto", kAuto));
    if (!s.notes.empty()) {
        for (const std::string& n : s.notes) {
            GRow i = grow_info(n);
            i.scroll = true;
            i.warn = n.rfind("Version ", 0) == 0;
            i.help = "What is new in version " + s.version + ".";
            r.push_back(i);
        }
    }
}

void fe9_update_menu(void) {
    const Status s = status();
    ImGui::Text("Installed: version %s", fe9_version());
    if (s.phase == Available) ImGui::Text("Version %s is available.", s.version.c_str());
    else if (s.phase == Checking) ImGui::TextUnformatted("Asking GitHub...");
    else if (s.phase == Loading) ImGui::TextUnformatted(loadingText(s).c_str());
    else if (s.phase == Newest && s.error.empty()) ImGui::TextUnformatted("This is the newest version.");
    else if (!s.error.empty()) ImGui::TextWrapped("%s", s.error.c_str());
    if (ImGui::Button("Check for Updates")) check();
    ImGui::SameLine();
    ImGui::TextDisabled("Installing: Game-style menu, page Updates");
    bool on = fe9_setting_bool("updates.auto", 0) != 0;
    if (ImGui::Checkbox("Check at start", &on)) fe9_setting_set("updates.auto", on ? "on" : "off");
}

std::string fe9_update_value(void) {
    const Status s = status();
    return s.phase == Available || s.phase == Ready || s.phase == Loading ? s.version + " available" : "";
}
std::string fe9_update_note(void) {
    if (!gRolledBack.empty()) return rolledBackText();
    const Status s = status();
    return s.phase == Available ? "Version " + s.version + " is available: Mod Settings, Updates"
         : s.phase == Ready     ? "Version " + s.version + " is ready to install: Mod Settings, Updates"
                                : "";
}

extern "C" {

void fe9_update_boot(void) {
    State s = readState();
    if (s.empty()) return;
    if (app().dir.empty() || s["dir"] != app().dir.string()) return;   /* another copy with the same user folder */
    if (s["state"] == "failed") {
        gRolledBack = s["to"];
        return;
    }
    const std::string me = fe9_version();
    std::error_code ec;
    if (me == s["to"] && s["starts"] == "0") {
        s["starts"] = "1";
        gPending = writeState(s);
        if (getenv("FE9_UPDATE_CRASH")) abort();
        return;
    }
    if (me == s["to"]) {   /* its last start did not get through */
        const bool ok = putBack();
        s["state"] = "failed";
        writeState(s);
        fprintf(stderr, "fe9-update: version %s did not start properly, back to %s: %s\n", me.c_str(), s["from"].c_str(),
                ok ? "ok" : "failed");
        if (ok) fe9_restart_game();
        gRolledBack = ok ? me : "";
        return;
    }
    /* broken off while the files were swapped, or another version was put here by hand */
    if (me == s["from"]) putBack();
    clearState();
    fs::remove_all(workDir(), ec);
}

void fe9_update_clean_exit(void) {
    if (!gPending) return;
    State s = readState();
    s["starts"] = "0";
    writeState(s);
}

void fe9_update_frame(int frame) {
    gFrame = frame;
    static bool sTidy;
    if (!sTidy && frame >= kConfirmFrames) {
        sTidy = true;
        if (gPending.exchange(false)) {
            clearState();
            fprintf(stderr, "fe9-update: version %s started properly\n", fe9_version());
        }
        /* the old version, or what a broken-off download left */
        if (!app().dir.empty() && !gBusy)
            std::thread([d = workDir()] {
                std::error_code ec;
                if (fs::is_directory(d, ec) && !gBusy) fs::remove_all(d, ec);
            }).detach();
    }
    static bool sAuto;
    if (!sAuto && frame >= 120) {
        sAuto = true;
        if (fe9_setting_bool("updates.auto", 0) && fe9_app_mode() && !fe9_app_automated() && gRolledBack.empty()) check();
    }
    static const char* test = getenv("FE9_UPDATE_AUTO");
    if (test && frame > kConfirmFrames + 60) {
        const Phase p = status().phase;
        if (p == Idle && strstr(test, "check")) check();
        if (p == Available && strstr(test, "install")) install();
        if (p == Ready && strstr(test, "install")) swapAndRestart();
    }
    /* the player waited on the page: install at once; else the page and the title screen offer it */
    if (fe9_mods_settings_open() && gFrame - gPageFrame <= 2 && status().phase == Ready && !gBusy) swapAndRestart();
}

}  // extern "C"
