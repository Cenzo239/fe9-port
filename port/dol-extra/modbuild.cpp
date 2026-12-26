/* modbuild.cpp: "Mods from your disc" (docs/port/RELEASE.md). A release holds no mods made from
 * the game; this window builds them from the player's own disc with the bundled Python and
 * tools/mods/build_all.py, and lets the player point the game at an HD texture pack folder.
 *
 * On the first start of the app everything is built before the game, without a question (setup.cpp;
 * settings.ini mods.setup = done afterwards; the game then starts with the new mods). Also a window from the
 * mod menu ("Build Mods from Disc…"), where the game waits (fe9_mods_menu_open) and new mods are
 * used after a restart.
 *
 * Where the builder is:
 *   FE9_MODBUILDER     build_all.py      default: app bundle Contents/Resources/modbuilder/,
 *   FE9_MODBUILDER_PY  its Python                 AppImage $APPDIR/usr/share/fe9/modbuilder/,
 *                                                 Windows modbuilder\ next to fe9_host.exe,
 *                                                 else tools/mods/build_all.py of the checkout
 *   The package also carries the button glyphs (modbuilder/glyphs, Kenney Input Prompts, CC0)
 *   and, outside macOS, the vector fonts for the sharp font (modbuilder/fonts).
 * HD texture folder: settings.ini mods.hd_folder (any Dolphin-format pack, used in place;
 * mods.cpp loads it as the mod "hd-folder"); only a folder with textures of this game is taken
 * (hdpack.cpp).
 */
#include <imgui.h>

#include "fe9/discimage.h"
#include "fe9/hdpack.h"
#include "fe9/mods.h"
#include "fe9/setup.h"
#include "fe9/update.h"

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <io.h>
#else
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
    int state = 0;      /* 0 waiting, 1 running, 2 ok, 3 failed, 4 skipped, 5 cancelled */
    std::string msg;
};
Step gSteps[] = {
    {"font", "HD fonts", "Game fonts redrawn with a vector font, crisp at high resolution"},
    {"icons", "HD button icons", "Xbox, PlayStation and Switch glyphs in the button prompts"},
    {"battle", "Battle models on the map", "Units stand and walk on the map with their battle models"},
};
constexpr int kSteps = 3;
/* all three, measured 2026-12-26: 3 s on an M3 Max Mac, 9 s on a Windows PC, 12 s on a Linux
   laptop; 140 MB (battle models 121 MB, sharp font 18 MB, button icons 1 MB) */
const char kBuildCost[] = "Usually takes only seconds, once, and about 150 MB of disk space.";

std::atomic<bool> gOpen{false};
std::atomic<int> gPhase{0};          /* 0 ask, 1 running, 2 finished */
std::atomic<bool> gCancelled{false}; /* the player pressed Cancel in this build */
std::mutex gLock;                    /* gSteps progress, gDiscStep, gLog */
int gDiscDone, gDiscTotal;
std::string gLast;                   /* the builder's last line (log) */
#ifdef _WIN32
std::mutex gJobLock;
HANDLE gJob;                         /* the running builder and its children (gJobLock) */
#else
std::atomic<pid_t> gPid{0};
#endif
std::atomic<bool> gChoosing{false};
std::string gChosen;                 /* folder from the chooser thread (gLock) */
std::atomic<bool> gChosenReady{false};

#ifdef _WIN32
std::wstring wide(const std::string& s) {
    int k = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, nullptr, 0);
    if (k <= 0) return L"";
    std::wstring w((size_t)k, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, &w[0], k);
    w.resize((size_t)k - 1);
    return w;
}
std::wstring exePathW() {
    wchar_t w[4096];
    DWORD n = GetModuleFileNameW(nullptr, w, 4096);
    return n && n < 4096 ? std::wstring(w, n) : L"";
}
#endif

std::string exeDir() {
#if defined(_WIN32)
    if (std::wstring w = exePathW(); !w.empty()) return fs::path(w).parent_path().string();
#elif defined(__APPLE__)
    char p[4096];
    uint32_t n = sizeof p;
    if (_NSGetExecutablePath(p, &n) == 0) return fs::path(p).parent_path().string();
#else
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
                for (const char* rel : {"python/bin/python3", "../python/bin/python3", "python/python.exe"})
                    if (fs::exists(fs::path(b.dir) / rel, ec)) {
                        b.py = (fs::path(b.dir) / rel).string();
                        break;
                    }
            break;
        }
    if (b.script.empty() && fs::is_regular_file("tools/mods/build_all.py", ec))
        b.script = fs::absolute("tools/mods/build_all.py", ec).string();   /* a checkout (development) */
#ifdef _WIN32
    if (b.py.empty()) b.py = "python.exe";
#else
    if (b.py.empty()) b.py = "python3";
#endif
    return b;
}

/* tools/mods/mod_versions.tsv: what today's builder makes. A mod whose mod.ini has a lower version
   (none: 1, built by 0.2.0 or older) should be built again */
struct Made {
    std::string step, folder, note;
    int version;
};
const std::vector<Made>& madeMods() {
    static const std::vector<Made> v = [] {
        std::vector<Made> r;
        std::ifstream f(fs::path(findBuilder().script).parent_path() / "mod_versions.tsv");
        for (std::string l; std::getline(f, l);) {
            if (!l.empty() && l.back() == '\r') l.pop_back();
            if (l.empty() || l[0] == '#') continue;
            std::vector<std::string> c(1);
            for (char ch : l)
                if (ch == '\t') c.emplace_back();
                else c.back() += ch;
            if (c.size() == 5) r.push_back({c[0], c[1], c[4] == "-" ? "" : c[4], atoi(c[2].c_str())});
        }
        return r;
    }();
    return v;
}
int builtVersion(const fs::path& mod) {   /* 0 = not built */
    std::error_code ec;
    if (!fs::is_directory(mod, ec)) return 0;
    std::ifstream f(mod / "mod.ini");
    int n = 1;
    for (std::string l; std::getline(f, l);)
        if (sscanf(l.c_str(), " version = %d", &n) == 1) break;
    return n;
}
/* the mods the page before the game suggests to rebuild: built, switched on, made by an older
   builder, and not put off before for this version */
std::vector<const Made*> outdatedMods() {
    std::vector<const Made*> r;
    if (getenv("FE9_MODS_DIR") || getenv("FE9_MODS")) return r;   /* tests with mods of their own */
    for (const Made& m : madeMods()) {
        const int have = builtVersion(fs::path(fe9_user_dir()) / "mods" / m.folder);
        if (have && have < m.version && fe9_setting_bool(("mods." + m.folder).c_str(), 1) &&
            fe9_setting_int(("mods." + m.folder + ".later").c_str(), 0) < m.version)
            r.push_back(&m);
    }
    return r;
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

/* the builder's output so far: whole lines to the log and the window */
void takeLines(std::string& buf) {
    size_t nl;
    while ((nl = buf.find('\n')) != std::string::npos) {
        std::string l = buf.substr(0, nl);
        buf.erase(0, nl + 1);
        if (!l.empty() && l.back() == '\r') l.pop_back();
        fprintf(stderr, "fe9-modbuild: %s\n", l.c_str());
        handleLine(l);
    }
}
/* the builder has ended: steps it did not finish have failed, or were cancelled by the player */
void builderEnded() {
    {
        std::lock_guard<std::mutex> g(gLock);
        for (auto& s : gSteps)
            if (s.want && s.state < 2) {
                s.state = gCancelled ? 5 : 3;
                if (s.state == 3 && s.msg.empty()) s.msg = "stopped";
            }
    }
    gPhase = 2;
}
void builderNotStarted(const std::string& py) {
    {
        std::lock_guard<std::mutex> g(gLock);
        for (auto& s : gSteps)
            if (s.want) s.state = 3, s.msg = "the mod builder could not be started (" + py + ")";
    }
    gPhase = 2;
}

#ifdef _WIN32
/* one argument quoted for CommandLineToArgvW / the C runtime */
std::wstring quoted(const std::wstring& a) {
    std::wstring o = L"\"";
    size_t bs = 0;
    for (wchar_t c : a) {
        if (c == L'\\') {
            bs++;
            continue;
        }
        o.append(c == L'"' ? 2 * bs + 1 : bs, L'\\');
        bs = 0;
        o += c;
    }
    o.append(2 * bs, L'\\');
    return o + L"\"";
}

/* a folder this build wrote to; the processes of a cancelled build may need a moment to let go */
void removeTree(const fs::path& p) {
    std::error_code ec;
    for (int k = 0; k < 50; k++) {
        fs::remove_all(p, ec);
        if (!ec) return;
        Sleep(100);
    }
    fprintf(stderr, "fe9-modbuild: %s not removed\n", p.string().c_str());
}

/* starts the builder without a console window, stdout into a pipe, stderr into the log. It runs
   in a job with the scripts it starts: Cancel and the end of the game stop all of them. */
bool spawnBuilder(const std::vector<std::string>& args, HANDLE& out, HANDLE& process) {
    std::wstring cmd;
    for (auto& a : args) cmd += (cmd.empty() ? L"" : L" ") + quoted(wide(a));
    SECURITY_ATTRIBUTES sa = {sizeof sa, nullptr, TRUE};
    HANDLE rd = nullptr, wr = nullptr, err = nullptr;
    if (!CreatePipe(&rd, &wr, &sa, 0)) return false;
    SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
    HANDLE nul = CreateFileW(L"NUL", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa,
                             OPEN_EXISTING, 0, nullptr);
    int fd = _fileno(stderr);
    HANDLE log = fd >= 0 ? (HANDLE)_get_osfhandle(fd) : INVALID_HANDLE_VALUE;
    if (log == INVALID_HANDLE_VALUE || log == (HANDLE)-2 ||
        !DuplicateHandle(GetCurrentProcess(), log, GetCurrentProcess(), &err, 0, TRUE, DUPLICATE_SAME_ACCESS))
        err = nullptr;
    HANDLE job = CreateJobObjectW(nullptr, nullptr);
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION li = {};
    li.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
    if (job) SetInformationJobObject(job, JobObjectExtendedLimitInformation, &li, sizeof li);

    /* only these handles go to the child (not the game's files) */
    HANDLE inherit[3] = {wr, nul, err};
    SIZE_T n = 0;
    InitializeProcThreadAttributeList(nullptr, 1, 0, &n);
    std::vector<char> mem(n);
    auto* al = (LPPROC_THREAD_ATTRIBUTE_LIST)mem.data();
    STARTUPINFOEXW si = {};
    si.StartupInfo.cb = sizeof si;
    si.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
    si.StartupInfo.hStdInput = nul;
    si.StartupInfo.hStdOutput = wr;
    si.StartupInfo.hStdError = err ? err : nul;
    PROCESS_INFORMATION pi = {};
    bool ok = false;
    if (job && nul != INVALID_HANDLE_VALUE && InitializeProcThreadAttributeList(al, 1, 0, &n)) {
        si.lpAttributeList = al;
        ok = UpdateProcThreadAttribute(al, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, inherit,
                                       (err ? 3 : 2) * sizeof(HANDLE), nullptr, nullptr) &&
             CreateProcessW(nullptr, &cmd[0], nullptr, nullptr, TRUE,
                            CREATE_NO_WINDOW | CREATE_SUSPENDED | EXTENDED_STARTUPINFO_PRESENT, nullptr, nullptr,
                            &si.StartupInfo, &pi);
        DeleteProcThreadAttributeList(al);
    }
    if (ok && !AssignProcessToJobObject(job, pi.hProcess)) {
        TerminateProcess(pi.hProcess, 1);
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        ok = false;
    }
    if (!ok) fprintf(stderr, "fe9-modbuild: cannot start %s (error %lu)\n", args[0].c_str(), GetLastError());
    CloseHandle(wr);
    if (nul != INVALID_HANDLE_VALUE) CloseHandle(nul);
    if (err) CloseHandle(err);
    if (!ok) {
        CloseHandle(rd);
        if (job) CloseHandle(job);
        return false;
    }
    {
        std::lock_guard<std::mutex> g(gJobLock);
        gJob = job;
    }
    ResumeThread(pi.hThread);
    CloseHandle(pi.hThread);
    out = rd;
    process = pi.hProcess;
    return true;
}

void cancelBuilder() {
    std::lock_guard<std::mutex> g(gJobLock);
    if (gJob) TerminateJobObject(gJob, 1);
}

void runBuilder(std::vector<std::string> args) {
    /* the disc files of a build (1.3 GB): a fixed folder, so that a stopped build (Cancel, the
       game closed) leaves nothing behind for good */
    fs::path user = fe9_user_dir(), work = user / "modbuild-work";
    removeTree(work);
    args.insert(args.end(), {"--work", work.string()});
    HANDLE out, process;
    if (!spawnBuilder(args, out, process)) {
        builderNotStarted(args[0]);
        return;
    }
    std::string buf;
    char tmp[4096];
    DWORD n;
    while (ReadFile(out, tmp, sizeof tmp, &n, nullptr) && n) {
        buf.append(tmp, n);
        takeLines(buf);
    }
    CloseHandle(out);
    WaitForSingleObject(process, INFINITE);
    CloseHandle(process);
    {
        std::lock_guard<std::mutex> g(gJobLock);
        CloseHandle(gJob);
        gJob = nullptr;
    }
    removeTree(work);
    removeTree(user / "mods" / ".building");
    builderEnded();
}
#else
void cancelBuilder() {
    if (gPid.load() > 0) kill(gPid.load(), SIGTERM);
}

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
        builderNotStarted(args[0]);
        return;
    }
    gPid = pid;
    std::string buf;
    char tmp[4096];
    ssize_t n;
    while ((n = read(pfd[0], tmp, sizeof tmp)) > 0) {
        buf.append(tmp, (size_t)n);
        takeLines(buf);
    }
    close(pfd[0]);
    int st = 0;
    waitpid(pid, &st, 0);
    gPid = 0;
    builderEnded();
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
    if (only.empty()) return;
    gDiscDone = gDiscTotal = 0;
    /* -B: no .pyc files written into the (signed, maybe read-only) app package */
    std::vector<std::string> a = {b.py, "-B", "-I", "-X", "utf8", b.script, "--disc", fe9_disc_path(), "--mods",
                                  (fs::path(fe9_user_dir()) / "mods").string(), "--only", only};
    if (std::string nod = fe9_nod_library(); !nod.empty()) a.insert(a.end(), {"--nod", nod});   /* compressed images */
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
    gCancelled = false;
    gPhase = 1;
    std::thread(runBuilder, a).detach();
}

void restart() {
    fe9_update_clean_exit();
#ifdef _WIN32
    /* the same command line and environment again, then this process ends */
    std::wstring exe = exePathW(), cmd = GetCommandLineW();
    if (exe.empty()) return;
    fflush(nullptr);
    STARTUPINFOW si = {};
    si.cb = sizeof si;
    PROCESS_INFORMATION pi = {};
    if (!CreateProcessW(exe.c_str(), &cmd[0], nullptr, nullptr, FALSE, fe9_app_mode() ? CREATE_NO_WINDOW : 0, nullptr,
                        nullptr, &si, &pi)) {
        fprintf(stderr, "fe9-modbuild: restart: error %lu\n", GetLastError());
        return;
    }
    AllowSetForegroundWindow(pi.dwProcessId);
    _exit(0);
#else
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
    /* the timer thread preempts the game with SIGUSR2 (os_dol.cpp preemptIfSpinning). execv resets the
       handler, so one that arrives meanwhile would end the new program before its main(). Ignored
       signals stay ignored until the new program sets its handler. */
    struct sigaction ign = {}, old = {};
    ign.sa_handler = SIG_IGN;
    sigaction(SIGUSR2, &ign, &old);
    char* av[] = {p, nullptr};
    execv(p, av);
    perror("fe9-modbuild: restart");
    sigaction(SIGUSR2, &old, nullptr);
#endif
}

std::string gHdError;   /* why the folder chosen last was not taken; under gLock */

void chooseHd() {
    if (gChoosing.exchange(true)) return;
    std::thread([] {
        char buf[4096];
        if (fe9_choose_folder("Choose the folder of your HD texture pack (Dolphin format, tex1_ files)", buf, sizeof buf)) {
            const HdPack p = fe9_hdpack_scan(buf);
            fprintf(stderr, "fe9-modbuild: %s: %d textures, %d of this game\n", buf, p.files, p.game);
            if (p.ok()) fe9_hdpack_known(buf, p);
            std::lock_guard<std::mutex> g(gLock);
            gHdError = p.ok() ? "" : fe9_hdpack_text(p);
            if (p.ok()) {
                gChosen = buf;
                gChosenReady = true;
            }
        }
        gChoosing = false;
    }).detach();
}

/* game thread: a folder the chooser returned becomes mods.hd_folder */
void takeChosen() {
    if (!gChosenReady.exchange(false)) return;
    std::string c;
    {
        std::lock_guard<std::mutex> g(gLock);
        c = gChosen;
    }
    fe9_setting_set("mods.hd_folder", c.c_str());
    fe9_mods_hd_folder_changed();
    fprintf(stderr, "fe9-modbuild: HD texture folder %s\n", c.c_str());
}

void hdRow() {
    takeChosen();
    const char* hd = fe9_setting("mods.hd_folder");
    const bool have = hd && *hd;
    fe9ui::heading("Mod folder (optional)");
    fe9ui::hint("Put your mods in it, for example an HD texture pack (Dolphin format, tex1_ files): read right from "
                "this folder, nothing is copied, no extra disk space.");
    if (have) {
        fe9ui::text(hd);
        HdPack p;   /* the stored folder can have changed since, or be from a version that did not check */
        if (!fe9_hdpack_status(hd, p)) fe9ui::hint("Checking the textures...");
        else if (p.ok()) fe9ui::hint(fe9_hdpack_text(p).c_str());
        else fe9ui::error(fe9_hdpack_text(p).c_str());
    }
    ImGui::BeginDisabled(gChoosing.load());
    if (fe9ui::button(have ? "Change Folder..." : "Choose Folder...", fe9ui::Secondary) || fe9ui::autoPress("hd")) chooseHd();
    ImGui::EndDisabled();
    if (have) {
        ImGui::SameLine();
        if (fe9ui::button("Remove", fe9ui::Secondary)) {
            fe9_setting_set("mods.hd_folder", "");
            fe9_mods_hd_folder_changed();
            std::lock_guard<std::mutex> g(gLock);
            gHdError.clear();
        }
    }
    std::string e = fe9_choose_error();
    if (e.empty()) {
        std::lock_guard<std::mutex> g(gLock);
        e = gHdError;
    }
    if (!e.empty()) fe9ui::error(e.c_str());
}

/* the page / window; setup = before the game starts (setup.cpp): no restart needed afterwards.
   first = the first start, where the build began by itself: Skip goes on with the game at once.
   true = leave it */
bool draw(bool setup, bool first = false) {
    const int phase = gPhase.load();
    bool leave = false, again = false;
    if (phase == 0) {
        fe9ui::beginPanel("Mods from your disc", setup);
        fe9ui::text("These extras are made from your own copy of the game and saved only on this computer.");
        fe9ui::hint(kBuildCost);
        fe9ui::gap(4);
        bool any = false;
        /* the sharp font and the button icons are one choice (one package) */
        auto box = [&](Step& s, const char* title, const char* about) {
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(4 * fe9ui::scale(), 3 * fe9ui::scale()));
            ImGui::Checkbox(title, &s.want);
            ImGui::PopStyleVar();
            ImGui::Indent();
            fe9ui::hint(about);
            ImGui::Unindent();
        };
        box(gSteps[2], "Battle models on the map",
            "See every unit in full battle detail on the map: the quality-enhanced battle models, with their "
            "weapons, stand and walk on the map in place of the small map figures.");
        box(gSteps[0], "HD sharp font and HD button icons",
            "Crisp text at any resolution, and Xbox, PlayStation or Switch buttons in the prompts.");
        gSteps[1].want = gSteps[0].want;
        for (auto& s : gSteps) any |= s.want;
        fe9ui::gap(6);
        hdRow();
        fe9ui::beginFooter();
        if (any) {
            if (fe9ui::footerButton("Build Mods", fe9ui::Primary) || fe9ui::autoPress("build")) start();
            if (fe9ui::footerButton("Later", fe9ui::Secondary)) leave = true;
        } else if (fe9ui::footerButton("Close", fe9ui::Primary)) {
            leave = true;
        }
        fe9ui::endPanel();
        return leave;
    }

    std::lock_guard<std::mutex> g(gLock);
    bool anyOk = false, allOk = true, failed = false;
    for (auto& s : gSteps)
        if (s.state != 4) anyOk |= s.state == 2, allOk &= s.state == 2, failed |= s.state == 3;
    fe9ui::beginPanel(phase == 1 ? (first ? "Preparing your game" : "Building your mods") : allOk ? "Your mods are ready"
                      : failed ? "Some mods were not built" : "Building cancelled", setup);
    if (phase == 1)
        fe9ui::text(first ? "HD fonts, HD button icons and battle models are made from your disc. This takes only seconds, "
                            "then the game starts."
                    : setup ? "This takes only seconds. The game starts as soon as they are ready."
                            : "This takes only seconds. The game waits.");
    else if (setup)
        fe9ui::text(allOk ? "Starting the game..." : failed ? "You can start the game anyway and try again later from the mod menu (F1)."
                          : "You can start the game without the mods and build them later from the mod menu (F1).");
    else
        fe9ui::text(anyOk ? "The new mods are used after a restart of the game." : failed ? "You can try again from the mod menu (F1)."
                          : "You can build them later from the mod menu (F1).");
    fe9ui::gap(8);
    const float disc = gDiscTotal ? (float)gDiscDone / (float)gDiscTotal : 0.f;
    fe9ui::progress("Reading your disc", disc, disc >= 1.f ? "Done" : phase == 1 ? "Working..." : failed ? "Stopped" : "Cancelled", false);
    for (auto& s : gSteps) {
        if (s.state == 4) continue;
        const float f = s.state == 2 ? 1.f : s.total ? (float)s.done / (float)s.total : 0.f;
        fe9ui::progress(s.title, f, s.state == 2 ? "Done" : s.state == 3 ? "Failed" : s.state == 5 ? "Cancelled" : s.state == 1 ? "Working..." : "Waiting",
                        s.state == 3);
        if (s.state == 3 && !s.msg.empty()) {
            ImGui::PushID(s.id);
            fe9ui::error(s.msg.c_str());
            ImGui::PopID();
        }
    }
    fe9ui::gap(4);
    if (first && phase == 1)
        fe9ui::hint("Prefer the original look? Each of these can be turned off in the mod menu: press F1, or Select on "
                    "your controller. An HD texture pack can be added there too.");
    if (phase == 1 || anyOk) fe9ui::hint(("Saved to " + (fs::path(fe9_user_dir()) / "mods").make_preferred().string()).c_str());
    fe9ui::beginFooter();
    static int readyFrames;
    if (phase == 1) {
        readyFrames = 0;
        ImGui::BeginDisabled(gCancelled.load());
        if (fe9ui::footerButton(first ? "Skip" : "Cancel", fe9ui::Secondary) || fe9ui::autoPress(first ? "skip" : "cancel")) {
            gCancelled = true;
            cancelBuilder();
        }
        ImGui::EndDisabled();
    } else if (setup) {
        if (allOk) {
            leave = ++readyFrames > 90;   /* long enough to read it */
        } else if (first && gCancelled.load()) {
            leave = true;   /* Skip */
        } else {
            if (fe9ui::footerButton("Start Game", fe9ui::Primary) || fe9ui::autoPress("go")) leave = true;
            if (first ? fe9ui::footerButton("Try Again", fe9ui::Secondary) || fe9ui::autoPress("retry") : fe9ui::footerButton("Back", fe9ui::Secondary))
                again = true;
        }
    } else {
        if (anyOk && (fe9ui::footerButton("Restart Now", fe9ui::Primary) || fe9ui::autoPress("again"))) restart();
        if (fe9ui::footerButton(anyOk ? "Later" : "Close", fe9ui::Secondary)) leave = true;
    }
    fe9ui::endPanel();
    if (leave || again) gPhase = 0;
    return leave;
}

}  // namespace

/* setup.cpp: before the game starts */
bool fe9_modbuild_setup_page(void) {
    if (gPhase.load() == 0) start();   /* everything (gSteps[].want), at once and after Try Again */
    if (!draw(true, true)) return false;
    fe9_setting_set("mods.setup", "done");   /* only now: a start broken off here builds again */
    std::lock_guard<std::mutex> g(gLock);
    gHdError.clear();   /* seen here; the mod menu does not bring it up again */
    return true;
}
/* the page after an update that changed what the builder makes (setup.cpp) */
bool fe9_modbuild_outdated(void) { return !outdatedMods().empty(); }
bool fe9_modbuild_outdated_page(void) {
    static const std::vector<const Made*> old = outdatedMods();
    bool leave = false;
    if (gPhase.load() != 0) {
        leave = draw(true);
    } else {
        fe9ui::beginPanel(old.size() == 1 ? "A mod should be rebuilt" : "Some mods should be rebuilt", true);
        fe9ui::text("This version of the game makes a better version of:");
        fe9ui::gap(6);
        for (const Made* m : old) {
            for (Step& s : gSteps)
                if (m->step == s.id) fe9ui::heading(s.title);
            if (!m->note.empty()) fe9ui::hint(m->note.c_str());
            fe9ui::gap(4);
        }
        fe9ui::text("The rebuild uses your own disc. What you have now keeps working until then.");
        fe9ui::hint("Usually takes only seconds. You can also do it later on the page Mods of the mod menu (F1).");
        fe9ui::beginFooter();
        if (fe9ui::footerButton("Rebuild Now", fe9ui::Primary) || fe9ui::autoPress("outdated")) {
            for (Step& s : gSteps) {
                s.want = false;
                for (const Made* m : old) s.want |= m->step == s.id;
            }
            start();
        }
        if (fe9ui::footerButton("Later", fe9ui::Secondary) || fe9ui::autoPress("later")) leave = true;
        fe9ui::endPanel();
    }
    if (leave)   /* not at every start: the mod menu keeps the entry */
        for (const Made* m : old)
            if (builtVersion(fs::path(fe9_user_dir()) / "mods" / m->folder) < m->version)
                fe9_setting_set(("mods." + m->folder + ".later").c_str(), std::to_string(m->version).c_str());
    return leave;
}
/* mods.cpp: is the installed `version` of this mod older than what the builder makes? note: what is new */
bool fe9_modbuild_newer(const std::string& folder, int version, std::string* note) {
    for (const Made& m : madeMods())
        if (m.folder == folder && version < m.version) {
            if (note) *note = m.note;
            return true;
        }
    return false;
}
bool fe9_modbuild_tools(std::string& py, std::string& scripts) {
    Builder b = findBuilder();
    py = b.py;
    scripts = fs::path(b.script).parent_path().string();
    return !b.dir.empty();
}
void fe9_modbuild_stop(void) {
    if (gPhase.load() != 1) return;
    cancelBuilder();
    for (int k = 0; k < 100 && gPhase.load() == 1; k++) std::this_thread::sleep_for(std::chrono::milliseconds(50));
}
/* a font of the package for the setup pages, when the system has none */
std::string fe9_modbuild_font(void) {
    std::error_code ec;
    Builder b = findBuilder();
    fs::path f = fs::path(b.dir) / "fonts" / "jp.otf";
    return !b.dir.empty() && fs::is_regular_file(f, ec) ? f.string() : "";
}

/* game thread, inside an ImGui frame (mods.cpp fe9_mods_frame) */
void fe9_modbuild_frame(int frame) {
    static const char* test = getenv("FE9_MODBUILD_AUTO");   /* "open": the window without the menu */
    if (test && frame == 600 && strstr(test, "open")) gOpen = true;
    takeChosen();   /* the mod menu's "Set Mod Folder" (fe9_modbuild_choose_hd) */
    if (!gOpen.load()) return;
    fe9ui::Look look;
    if (draw(false)) gOpen = false;
}
int fe9_modbuild_open(void) { return gOpen.load(); }
void fe9_modbuild_show(void) {
    if (gPhase.load() == 2) gPhase = 0;
    if (gPhase.load() == 0)
        for (auto& s : gSteps) s.want = true;
    gOpen = true;
}
/* the mod menu's "Generate / Regenerate Battle Models": the window, building only these steps
   (comma-separated ids of gSteps) at once */
void fe9_modbuild_build(const char* only) {
    if (gPhase.load() == 1) {   /* a build is running: just show it */
        gOpen = true;
        return;
    }
    std::string o = std::string(",") + only + ",";
    for (auto& s : gSteps) s.want = o.find(std::string(",") + s.id + ",") != std::string::npos;
    gPhase = 0;
    gOpen = true;
    start();
}
/* the mod menu's "Set Mod Folder" (Mods page): the folder chooser alone (the result is taken by
   fe9_modbuild_frame) */
void fe9_modbuild_choose_hd(void) { chooseHd(); }
std::string fe9_modbuild_hd_error(void) {
    std::lock_guard<std::mutex> g(gLock);
    return gHdError;
}
int fe9_modbuild_choosing(void) { return gChoosing.load() ? 1 : 0;
}
/* the game started again with the same command line (savetransfer.cpp after an import);
   returns only when that failed */
void fe9_restart_game(void) { restart(); }
