/* app_mac.cpp: the Mac app shell (P7, docs/port/P7_APP.md): user directory, settings.ini, and
 * where the game's disc comes from. Model: the RD port's gamesetup.cpp / settings.cpp.
 *
 * User directory: ~/Library/Application Support/FE9Port (FE9_USER_DIR overrides): settings.ini,
 * input.ini (input.cpp), card_a/ (memory card, card_dol.cpp), fe9.log (app only).
 *
 * The app ships without game data. fe9_app_setup() decides the files root:
 *   fe9_host DISC                  command line: DISC as given (an extracted disc's files/
 *                                  folder, or a disc image)
 *   app bundle, no argument        FE9_DISC, else settings.ini `disc`, else it asks: the
 *                                  player's own GameCube disc image (.iso / .gcm, NKit .iso
 *                                  too, or CISO / GCZ / RVZ / WIA; read in place, dvd_dol.cpp) or an extracted disc (the
 *                                  folder with files/ and sys/, e.g. Dolphin's "Extract Entire
 *                                  Disc"). The choice is checked (game ID GFEE01, main.dol
 *                                  SHA-1 of the US release this port is built from) and stored.
 *   neither                        orig/GFEE01/files (the decomp checkout)
 * In the app the defaults are FE9_GFX=metal (window) and CoreAudio output, and stderr goes to
 * <user dir>/fe9.log. Without a usable disc the page "Your game disc" asks (setup.cpp); file
 * dialogs: the standard open panel through osascript (no Objective-C needed).
 *
 * Linux (docs/port/LINUX.md, as the RD Linux port): user directory $XDG_DATA_HOME/Path of Radiance
 * (default ~/.local/share/Path of Radiance); portable mode: a folder "Path of Radiance Data" next
 * to the AppImage / the executable is used instead. App mode = started through the AppImage /
 * AppRun (FE9_APP=1): window and sound on, log to <user dir>/fe9.log, the disc from a dialog
 * (zenity, else kdialog).
 */
#if defined(__APPLE__)
#include <CommonCrypto/CommonDigest.h>
#include <mach-o/dyld.h>
#else
#include "fe9/sha1.h"
#endif
#include <fcntl.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shobjidl.h>
#include <direct.h>
#else
#include <spawn.h>
#include <sys/wait.h>
#endif
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <filesystem>
#include <map>
#include <mutex>
#include <sstream>
#include <string>
#include <vector>

#include "fe9/discimage.h"
#include "fe9/setup.h"

#ifndef _WIN32
extern char** environ;
#else
extern "C" void* fe9_gfx_hwnd(void);   /* gx_aurora.cpp / weak default in os_dol.cpp */
#endif

namespace {
const char kGameId[] = "GFEE01";
const char kDolSha1[] = "9d00d7d407750b82cb1cfccc56f8aa8a89cc8851";   /* US main.dol (config/GFEE01) */

std::string gUser;
std::map<std::string, std::string> gSettings;
bool gSettingsLoaded;
int gApp = -1;
std::string gDiscError;     /* why the stored disc is not usable */
std::mutex gChooseLock;
std::string gChooseError;   /* why no file dialog could be opened (gChooseLock) */

bool isDir(const std::string& p) {
    struct stat st;
    return stat(p.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}
bool isFile(const std::string& p) {
    struct stat st;
    return stat(p.c_str(), &st) == 0 && S_ISREG(st.st_mode);
}
void mkdirs(const std::string& p) {
    for (size_t i = 1; i <= p.size(); i++)
#ifdef _WIN32
        if (i == p.size() || p[i] == '/' || p[i] == '\\') _mkdir(p.substr(0, i).c_str());
#else
        if (i == p.size() || p[i] == '/') mkdir(p.substr(0, i).c_str(), 0755);
#endif
}
std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n"), b = s.find_last_not_of(" \t\r\n");
    return a == std::string::npos ? "" : s.substr(a, b - a + 1);
}
uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }

#ifdef _WIN32
std::string slashes(std::string s) {
    for (char& c : s) if (c == '\\') c = '/';
    return s;
}
std::string utf8(const wchar_t* w) {
    int k = WideCharToMultiByte(CP_UTF8, 0, w, -1, NULL, 0, NULL, NULL);
    if (k <= 0) return "";
    std::string s((size_t)k, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w, -1, &s[0], k, NULL, NULL);
    s.resize((size_t)k - 1);
    return s;
}
/* the executable's path, UTF-8 with forward slashes (the process code page is UTF-8: fe9.manifest) */
std::string exePath() {
    wchar_t w[4096];
    DWORD n = GetModuleFileNameW(NULL, w, 4096);
    if (!n || n >= 4096) return "";
    return slashes(utf8(w));
}
#endif
#if !defined(__APPLE__)
/* can the game write into this folder? (an unpacked release may lie in a read-only place) */
bool writable(const std::string& dir) {
    const std::string t = dir + "/.write-test";
    FILE* f = fopen(t.c_str(), "wb");
    if (!f) return false;
    bool ok = fputc('x', f) != EOF;
    ok = fclose(f) == 0 && ok;
    remove(t.c_str());
    return ok;
}
/* the folder in the user's profile: %APPDATA% / XDG; "" when there is none */
std::string profileDir() {
#if defined(_WIN32)
    const char* a = getenv("APPDATA");
    return a && *a ? slashes(a) + "/Path of Radiance" : "";
#else
    if (const char* x = getenv("XDG_DATA_HOME"); x && *x == '/') return std::string(x) + "/Path of Radiance";
    return std::string(getenv("HOME") ? getenv("HOME") : ".") + "/.local/share/Path of Radiance";
#endif
}
#endif
const std::string& userDir() {
    if (gUser.empty()) {
        if (const char* e = getenv("FE9_USER_DIR"); e && *e) gUser = e;
#if defined(__APPLE__)
        else gUser = std::string(getenv("HOME") ? getenv("HOME") : ".") + "/Library/Application Support/FE9Port";
#elif defined(_WIN32)
        else {
            /* portable (the release ships the folder): "Path of Radiance Data" next to the
               executable, if it can be written to; else %APPDATA% */
            std::string base = exePath();
            size_t sl = base.rfind('/');
            std::string port = sl == std::string::npos ? "" : base.substr(0, sl) + "/Path of Radiance Data";
            if (!port.empty() && isDir(port) && writable(port)) gUser = port;
            else if (gUser = profileDir(); gUser.empty()) gUser = "Path of Radiance Data";
        }
#else
        else {
            /* portable: "Path of Radiance Data" next to the AppImage (or the executable), if it can
               be written to; else XDG. An AppImage is a single file that cannot ship the folder:
               the first start makes it, unless an earlier version's settings are in XDG */
            std::string base;
            if (const char* ai = getenv("APPIMAGE"); ai && *ai) base = ai;
            else {
                char self[4096];
                ssize_t n = readlink("/proc/self/exe", self, sizeof self - 1);
                if (n > 0) self[n] = 0, base = self;
            }
            size_t sl = base.rfind('/');
            std::string port = sl == std::string::npos ? "" : base.substr(0, sl) + "/Path of Radiance Data";
            const char* ai = getenv("APPIMAGE");
            if (ai && *ai && !port.empty() && !isDir(port) &&
                access((profileDir() + "/settings.ini").c_str(), F_OK) != 0)
                mkdir(port.c_str(), 0755);   /* fails in a read-only place: XDG then */
            if (!port.empty() && isDir(port) && writable(port)) gUser = port;
            else gUser = profileDir();
        }
#endif
        mkdirs(gUser);
    }
    return gUser;
}

void loadSettings() {
    if (gSettingsLoaded) return;
    gSettingsLoaded = true;
    FILE* f = fopen((userDir() + "/settings.ini").c_str(), "r");
    if (!f) return;
    char line[4096];
    while (fgets(line, sizeof line, f)) {
        std::string l = line;
        if (l.empty() || l[0] == '#' || l[0] == '[') continue;
        size_t eq = l.find('=');
        if (eq != std::string::npos) gSettings[trim(l.substr(0, eq))] = trim(l.substr(eq + 1));
    }
    fclose(f);
}
void saveSettings() {
    std::string path = userDir() + "/settings.ini", tmp = path + ".tmp";
    FILE* f = fopen(tmp.c_str(), "w");
    if (!f) return;
    fprintf(f, "# Fire Emblem: Path of Radiance (native port) settings\n"
               "# disc       = your disc image or extracted disc (files/ folder)\n"
               "# fullscreen = 0: start in a window (default 1; F11 switches and is remembered)\n");
    for (auto& [k, v] : gSettings) fprintf(f, "%s = %s\n", k.c_str(), v.c_str());
    fclose(f);
#ifdef _WIN32
    MoveFileExA(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING);
#else
    rename(tmp.c_str(), path.c_str());
#endif
}

ssize_t readSome(int fd, void* dst, size_t n, uint64_t off) { return pread(fd, dst, n, (off_t)off); }
ssize_t readSome(DiscImage& d, void* dst, size_t n, uint64_t off) { return d.read(dst, n, off) ? (ssize_t)n : -1; }

/* SHA-1 of n bytes of a file (descriptor) or disc image at off */
template <class Src>
std::string sha1Range(Src& fd, uint64_t off, uint64_t n) {
#if !defined(__APPLE__)
    fe9_sha1 c;
    fe9_sha1_init(&c);
    std::vector<uint8_t> buf(1 << 20);
    while (n) {
        size_t want = n < buf.size() ? (size_t)n : buf.size();
        ssize_t got = readSome(fd, buf.data(), want, off);
        if (got <= 0) return "";
        fe9_sha1_update(&c, buf.data(), (size_t)got);
        off += (uint64_t)got, n -= (uint64_t)got;
    }
    uint8_t md[20];
    fe9_sha1_final(&c, md);
    char hex[41];
    for (int i = 0; i < 20; i++) snprintf(hex + 2 * i, 3, "%02x", md[i]);
    return hex;
#else
    CC_SHA1_CTX c;
    CC_SHA1_Init(&c);
    std::vector<uint8_t> buf(1 << 20);
    while (n) {
        size_t want = n < buf.size() ? (size_t)n : buf.size();
        ssize_t got = readSome(fd, buf.data(), want, off);
        if (got <= 0) return "";
        CC_SHA1_Update(&c, buf.data(), (CC_LONG)got);
        off += (uint64_t)got, n -= (uint64_t)got;
    }
    uint8_t md[CC_SHA1_DIGEST_LENGTH];
    CC_SHA1_Final(md, &c);
    char hex[41];
    for (int i = 0; i < 20; i++) snprintf(hex + 2 * i, 3, "%02x", md[i]);
    return hex;
#endif
}
/* size of a DOL from its header (7 text + 11 data sections) */
uint64_t dolSize(const uint8_t* h) {
    uint64_t end = 0x100;
    for (int i = 0; i < 18; i++) {
        uint64_t o = be32(h + 4 * i), s = be32(h + 0x90 + 4 * i);
        if (o && s && o + s > end) end = o + s;
    }
    return end;
}
std::string idText(const uint8_t* id) {
    std::string s((const char*)id, 6);
    if (s.compare(0, 4, "GFEE") == 0) return s;
    if (s.compare(0, 3, "GFE") == 0)
        return s + " (" + (s[3] == 'J' ? "Japanese" : s[3] == 'P' ? "European" : "another region's") + " release)";
    for (char& c : s) if (c < 0x20 || c > 0x7E) c = '?';
    return s + " (not Path of Radiance)";
}

/* Checks a disc image or an extracted disc. Returns "" (root = the files root or the image) or
   an error text for the player. */
std::string checkDisc(const std::string& in, std::string& root) {
    std::string p = in;
#ifdef _WIN32
    p = slashes(p);
    const bool abs = p.size() > 2 && p[1] == ':' && p[2] == '/';
    if (!p.empty() && p[0] != '/' && !abs) {
#else
    if (!p.empty() && p[0] != '/') {
#endif   /* stored absolute (no realpath: libc's $-suffixed variant
                                          is not in the host link's system symbol list) */
        char cwd[4096];
        if (getcwd(cwd, sizeof cwd)) p = std::string(cwd) + "/" + p;
    }
    while (p.size() > 1 && p.back() == '/') p.pop_back();
    if (isFile(p)) {
        DiscImage disc;
        uint8_t boot[0x440], dh[0x100];
        DiscImage::Result r = disc.open(p);
        if (r == DiscImage::NotADisc)
            return "This is not a GameCube disc image the game can read. It takes .iso, .gcm, .ciso, .gcz, .rvz and "
                   ".wia files, or an extracted disc.";
        const char* cut = "This disc image is incomplete: the end of the file is missing. Please copy it again.";
        if (r == DiscImage::Incomplete) return cut;
        if (r != DiscImage::Ok || !disc.read(boot, sizeof boot, 0)) return "This file could not be read.";
        if (memcmp(boot, kGameId, 6) != 0)
            return "This disc is " + idText(boot) + ". Only the US release of Fire Emblem: Path of Radiance (GFEE01) is supported.";
        if (!disc.complete()) return cut;
        uint32_t dol = be32(boot + 0x420);
        std::string sha = disc.read(dh, sizeof dh, dol) ? sha1Range(disc, dol, dolSize(dh)) : "";
        if (sha != kDolSha1)
            return "This GFEE01 disc has a different main.dol (another revision, or a modified disc). "
                   "The port is built for the original US release.";
        root = p;
        return "";
    }
    std::string files, sys;
    if (isDir(p + "/files") && isDir(p + "/sys")) files = p + "/files", sys = p + "/sys";
    else if (isDir(p) && isDir(p + "/../sys")) files = p, sys = p + "/../sys";
    else if (isDir(p + "/DATA/files")) files = p + "/DATA/files", sys = p + "/DATA/sys";
    else return "This folder is not an extracted disc: it needs the folders files and sys (Dolphin: right click > "
                "Properties > Filesystem > right click on the disc > Extract Entire Disc).";
    uint8_t id[6] = {};
    FILE* f = fopen((sys + "/boot.bin").c_str(), "rb");
    bool ok = f && fread(id, 1, 6, f) == 6;
    if (f) fclose(f);
    if (!ok || !isFile(sys + "/fst.bin")) return "The sys folder has no boot.bin / fst.bin.";
    if (memcmp(id, kGameId, 6) != 0)
        return "This disc is " + idText(id) + ". Only the US release of Fire Emblem: Path of Radiance (GFEE01) is supported.";
    int fd = open((sys + "/main.dol").c_str(), O_RDONLY);
    struct stat st;
    std::string sha = fd >= 0 && fstat(fd, &st) == 0 ? sha1Range(fd, 0, (uint64_t)st.st_size) : "";
    if (fd >= 0) close(fd);
    if (sha != kDolSha1)
        return "sys/main.dol is not the one of the original US release (another revision, or modified).";
    root = files;
    return "";
}

#ifdef _WIN32
/* file / folder chooser (the shell's open dialog); "" = cancelled */
std::string choose(bool folder, const char* prompt = nullptr) {
    std::string res;
    HRESULT co = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    IFileOpenDialog* dlg = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_FileOpenDialog, NULL, CLSCTX_INPROC_SERVER, IID_IFileOpenDialog, (void**)&dlg))) {
        DWORD fl = 0;
        dlg->GetOptions(&fl);
        dlg->SetOptions(fl | FOS_FORCEFILESYSTEM | FOS_PATHMUSTEXIST | (folder ? FOS_PICKFOLDERS : FOS_FILEMUSTEXIST));
        if (folder) {
            wchar_t title[512];
            if (!prompt || !MultiByteToWideChar(CP_UTF8, 0, prompt, -1, title, 512))
                wcscpy(title, L"Choose the extracted Path of Radiance disc (the folder with files and sys)");
            dlg->SetTitle(title);
        } else {
            dlg->SetTitle(L"Choose your Fire Emblem: Path of Radiance disc image (US, GFEE01)");
            COMDLG_FILTERSPEC spec[] = {{L"GameCube disc images (*.iso, *.gcm, *.ciso, *.gcz, *.rvz, *.wia)", L"*.iso;*.gcm;*.ciso;*.gcz;*.rvz;*.wia"}, {L"All files", L"*.*"}};
            dlg->SetFileTypes(2, spec);
        }
        if (SUCCEEDED(dlg->Show((HWND)fe9_gfx_hwnd()))) {
            IShellItem* it = nullptr;
            if (SUCCEEDED(dlg->GetResult(&it))) {
                PWSTR path = nullptr;
                if (SUCCEEDED(it->GetDisplayName(SIGDN_FILESYSPATH, &path))) {
                    res = slashes(utf8(path));
                    CoTaskMemFree(path);
                }
                it->Release();
            }
        }
        dlg->Release();
    }
    if (SUCCEEDED(co)) CoUninitialize();
    return res;
}
#else
int run(const std::vector<std::string>& args, std::string* out) {
    std::vector<char*> av;
    for (auto& a : args) av.push_back(const_cast<char*>(a.c_str()));
    av.push_back(nullptr);
    int pfd[2];
    if (pipe(pfd) != 0) return -1;
    posix_spawn_file_actions_t fa;
    posix_spawn_file_actions_init(&fa);
    posix_spawn_file_actions_adddup2(&fa, pfd[1], 1);
    posix_spawn_file_actions_addclose(&fa, pfd[0]);
    pid_t pid;
    int rc = posix_spawnp(&pid, av[0], &fa, nullptr, av.data(), environ);
    posix_spawn_file_actions_destroy(&fa);
    close(pfd[1]);
    if (rc != 0) {
        close(pfd[0]);
        return -1;
    }
    char buf[4096];
    ssize_t n;
    while ((n = read(pfd[0], buf, sizeof buf)) > 0)
        if (out) out->append(buf, (size_t)n);
    close(pfd[0]);
    int status = 0;
    waitpid(pid, &status, 0);
    return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
}

#if !defined(__APPLE__)
bool have(const char* tool) {
    std::string out;
    return run({"/bin/sh", "-c", std::string("command -v ") + tool}, &out) == 0 && !out.empty();
}
/* file / folder chooser (zenity, else kdialog); "" = cancelled */
std::string choose(bool folder, const char* prompt = nullptr) {
    std::string out;
    int rc = -1;
    if (have("zenity")) {
        std::vector<std::string> a = {"zenity", "--file-selection"};
        if (folder) {
            a.push_back("--directory");
            a.push_back(std::string("--title=") + (prompt ? prompt : "Choose the extracted Path of Radiance disc (the folder with files and sys)"));
        } else {
            a.push_back("--title=Choose your Fire Emblem: Path of Radiance disc image (US, GFEE01)");
            a.push_back("--file-filter=GameCube disc images | *.iso *.gcm *.ciso *.gcz *.rvz *.wia *.ISO *.GCM *.CISO *.GCZ *.RVZ *.WIA");
            a.push_back("--file-filter=All files | *");
        }
        rc = run(a, &out);
    } else if (have("kdialog")) {
        const char* home = getenv("HOME");
        if (folder)
            rc = run({"kdialog", "--title", prompt ? prompt : "Choose the extracted Path of Radiance disc (the folder with files and sys)",
                      "--getexistingdirectory", home ? home : "."}, &out);
        else
            rc = run({"kdialog", "--title", "Choose your Fire Emblem: Path of Radiance disc image (US, GFEE01)",
                      "--getopenfilename", home ? home : ".", "*.iso *.gcm *.ciso *.gcz *.rvz *.wia *.ISO *.GCM *.CISO *.GCZ *.RVZ *.WIA|GameCube disc images"}, &out);
    } else {
        std::lock_guard<std::mutex> g(gChooseLock);
        gChooseError = "No file dialog found. Install zenity or kdialog, or start the game once with "
                       "FE9_DISC=/path/to/your/disc.iso set.";
        return "";
    }
    if (rc != 0) return "";
    return trim(out);
}
#else
std::string choose(bool folder, const char* prompt = nullptr) {
    std::string script = folder && prompt
        ? std::string("POSIX path of (choose folder with prompt \"") + prompt + ":\")"
        : folder
        ? "POSIX path of (choose folder with prompt \"Choose your extracted Fire Emblem: Path of Radiance disc (the folder with files and sys):\")"
        : "POSIX path of (choose file with prompt \"Choose your Fire Emblem: Path of Radiance disc image (US, GFEE01; .iso, .ciso, .gcz, .rvz):\")";
    std::string out;
    if (run({"/usr/bin/osascript", "-e", script}, &out) != 0) return "";
    return trim(out);
}
#endif
#endif /* !_WIN32 */

bool automated() {
    for (const char* v : {"FE9_RUN_SECONDS", "FE9_QUIT_FRAME", "FE9_PAD_SCRIPT", "FE9_INPUT_SIM", "FE9_SHOT"})
        if (getenv(v)) return true;
    return false;
}
}  // namespace

extern "C" {

const char* fe9_user_dir(void) { return userDir().c_str(); }

#if !defined(__APPLE__)
/* the memory card folder (card_dol.cpp): always in the user's profile, also when the rest is
   portable, so that deleting or replacing the game's folder never takes the saves with it (Enzo,
   2026-12-20). FE9_USER_DIR keeps everything together (tests). Saves that an earlier portable
   start left next to the game move over once; a file that is there already is never replaced. */
const char* fe9_save_dir(void) {
    static std::string dir;
    if (!dir.empty()) return dir.c_str();
    const char* e = getenv("FE9_USER_DIR");
    const std::string prof = profileDir();
    if ((e && *e) || prof.empty() || prof == userDir()) return (dir = userDir() + "/card_a").c_str();
    dir = prof + "/card_a";
    namespace fs = std::filesystem;
    const fs::path from = fs::path(userDir()) / "card_a";
    std::error_code ec;
    if (!fs::is_directory(from, ec)) return dir.c_str();
    std::vector<fs::path> files;
    for (auto it = fs::directory_iterator(from, ec); !ec && it != fs::directory_iterator(); it.increment(ec))
        if (std::error_code e2; it->is_regular_file(e2)) files.push_back(it->path());
    mkdirs(dir);
    for (const fs::path& f : files) {
        const fs::path to = fs::path(dir) / f.filename(), part = fs::path(to).concat(".part");
        std::error_code e2;
        if (fs::exists(to, e2) || e2) {
            fprintf(stderr, "fe9-app: save %s stays (there is one in %s)\n", f.string().c_str(), dir.c_str());
            continue;
        }
        /* copy, then rename: the two folders may be on different drives */
        if (fs::copy_file(f, part, fs::copy_options::overwrite_existing, e2) && !e2) fs::rename(part, to, e2);
        if (e2) {
            fprintf(stderr, "fe9-app: save %s not moved: %s\n", f.string().c_str(), e2.message().c_str());
            fs::remove(part, e2);
            continue;
        }
        fs::remove(f, e2);
        fprintf(stderr, "fe9-app: save %s moved to %s\n", f.string().c_str(), dir.c_str());
    }
    fs::remove(from, ec);   /* only when empty */
    return dir.c_str();
}
#endif

/* a folder chooser for the mod builder's HD texture folder (modbuild.cpp; blocks, call it off
   the game thread). Returns 1 and the path in out, 0 when cancelled. */
int fe9_choose_folder(const char* prompt, char* out, int n) {
    const char* t = getenv("FE9_CHOOSE_FOLDER");   /* tests: no dialog */
    std::string p = t && *t ? t : choose(true, prompt);
    if (p.empty() || n <= 0) return 0;
    snprintf(out, (size_t)n, "%s", p.c_str());
    return 1;
}

/* a chooser for files of one kind. what: "GameCube saves"; exts: "gci raw gcp"; multi: several
   files, one path per line. Returns 1 and the path(s) in out, 0 when cancelled. */
static int chooseFiles(const char* prompt, const char* what, const char* exts, bool multi, char* out, int n) {
    std::string res, pat;   /* pat: "*.gci *.raw", for zenity / kdialog also in capitals */
    auto patterns = [&](const char* sep, bool upper) {
        std::string r;
        std::istringstream in(exts);
        for (std::string e; in >> e;) r += (r.empty() ? "*." : std::string(sep) + "*.") + e;
        if (upper) {
            std::string u = r;
            for (char& c : u) c = (char)toupper((unsigned char)c);
            r += sep + u;
        }
        return r;
    };
#if defined(_WIN32)
    HRESULT co = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    IFileOpenDialog* dlg = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_FileOpenDialog, NULL, CLSCTX_INPROC_SERVER, IID_IFileOpenDialog, (void**)&dlg))) {
        DWORD fl = 0;
        dlg->GetOptions(&fl);
        dlg->SetOptions(fl | FOS_FORCEFILESYSTEM | FOS_PATHMUSTEXIST | FOS_FILEMUSTEXIST | (multi ? FOS_ALLOWMULTISELECT : 0));
        wchar_t title[512], name[256], spec1[256];
        if (prompt && MultiByteToWideChar(CP_UTF8, 0, prompt, -1, title, 512)) dlg->SetTitle(title);
        pat = patterns(";", false);
        MultiByteToWideChar(CP_UTF8, 0, (std::string(what) + " (" + patterns(", ", false) + ")").c_str(), -1, name, 256);
        MultiByteToWideChar(CP_UTF8, 0, pat.c_str(), -1, spec1, 256);
        COMDLG_FILTERSPEC spec[] = {{name, spec1}, {L"All files", L"*.*"}};
        dlg->SetFileTypes(2, spec);
        if (SUCCEEDED(dlg->Show((HWND)fe9_gfx_hwnd()))) {
            IShellItemArray* arr = nullptr;
            DWORD count = 0;
            if (SUCCEEDED(dlg->GetResults(&arr))) {
                arr->GetCount(&count);
                for (DWORD i = 0; i < count; i++) {
                    IShellItem* it = nullptr;
                    if (FAILED(arr->GetItemAt(i, &it))) continue;
                    PWSTR path = nullptr;
                    if (SUCCEEDED(it->GetDisplayName(SIGDN_FILESYSPATH, &path))) {
                        res += (res.empty() ? "" : "\n") + slashes(utf8(path));
                        CoTaskMemFree(path);
                    }
                    it->Release();
                }
                arr->Release();
            }
        }
        dlg->Release();
    }
    if (SUCCEEDED(co)) CoUninitialize();
#elif defined(__APPLE__)
    (void)what;
    std::string out1, q = std::string("choose file with prompt \"") + prompt + ":\"";
    if (multi)
        q = "set r to \"\"\nrepeat with f in (" + q + " with multiple selections allowed)\nset r to r & POSIX path of f & linefeed\nend repeat\nr";
    else q = "POSIX path of (" + q + ")";
    if (run({"/usr/bin/osascript", "-e", q}, &out1) == 0) res = trim(out1);
#else
    std::string out1;
    int rc = -1;
    pat = patterns(" ", true);
    if (have("zenity")) {
        std::vector<std::string> a = {"zenity", "--file-selection", std::string("--title=") + prompt,
                                      std::string("--file-filter=") + what + " | " + pat, "--file-filter=All files | *"};
        if (multi) a.push_back("--multiple"), a.push_back("--separator=\n");
        rc = run(a, &out1);
    } else if (have("kdialog")) {
        const char* home = getenv("HOME");
        std::vector<std::string> a = {"kdialog", "--title", prompt};
        if (multi) a.push_back("--multiple"), a.push_back("--separate-output");
        for (std::string s : {std::string("--getopenfilename"), std::string(home ? home : "."), pat + "|" + what}) a.push_back(s);
        rc = run(a, &out1);
    }
    if (rc == 0) res = trim(out1);
#endif
    if (res.empty() || n <= 0) return 0;
    snprintf(out, (size_t)n, "%s", res.c_str());
    return 1;
}
/* the Saves page (savetransfer.cpp: .gci or a memory card image) and the checkpoints
   (checkpointmenu.cpp: several files, one path per line); they block, call them off the game thread */
int fe9_choose_save_file(const char* prompt, char* out, int n) {
    return chooseFiles(prompt ? prompt : "Choose a save", "GameCube saves", "gci raw gcp", false, out, n);
}
int fe9_choose_checkpoint_files(const char* prompt, char* out, int n) {
    return chooseFiles(prompt ? prompt : "Choose checkpoints", "Checkpoints", "checkpoint", true, out, n);
}

/* scripted test runs: no setup pages, always a window */
int fe9_app_automated(void) { return automated(); }

/* 1 when running from inside an .app bundle (Contents/MacOS) */
int fe9_app_mode(void) {
    if (gApp < 0) {
#if defined(__APPLE__)
        char path[4096];
        uint32_t n = sizeof path;
        gApp = _NSGetExecutablePath(path, &n) == 0 && strstr(path, ".app/Contents/MacOS/") ? 1 : 0;
#elif defined(_WIN32)
        /* FE9_APP=1/0 decides; otherwise app mode when the console was made for this process
           alone (started from Explorer, not from a terminal): that console is then left. A shared
           console alone does not mean a developer's terminal: Steam clients that show a console
           (Millennium) hand it to every game they start, and 0.3.0 then ended without a disc or
           ran without a window. So command line mode also needs the decomp checkout as the
           current folder, or a scripted run. */
        const char* e = getenv("FE9_APP");
        if (e && *e) gApp = strcmp(e, "0") ? 1 : 0;
        else {
            DWORD pids[2];
            gApp = GetConsoleWindow() == NULL || GetConsoleProcessList(pids, 2) == 1 ||
                           !(isDir("orig/GFEE01") || automated()) ? 1 : 0;
        }
        if (gApp && GetConsoleWindow() && (!e || !*e)) FreeConsole();
#else
        const char* e = getenv("FE9_APP");   /* set by AppRun (AppImage / package folder) */
        gApp = e && *e && strcmp(e, "0") ? 1 : 0;
#endif
    }
    return gApp;
}

const char* fe9_setting(const char* key) {
    loadSettings();
    auto it = gSettings.find(key);
    return it == gSettings.end() ? nullptr : it->second.c_str();
}
void fe9_setting_set(const char* key, const char* value) {
    loadSettings();
    gSettings[key] = value;
    saveSettings();
}
/* ---- typed settings ---- */
const char* fe9_setting_str(const char* key, const char* def) {
    const char* v = fe9_setting(key);
    return v && *v ? v : def;
}
int fe9_setting_int(const char* key, int def) {
    const char* v = fe9_setting(key);
    return v && *v ? atoi(v) : def;
}
float fe9_setting_float(const char* key, float def) {
    const char* v = fe9_setting(key);
    return v && *v ? (float)atof(v) : def;
}
int fe9_setting_bool(const char* key, int def) {
    const char* v = fe9_setting(key);
    if (!v || !*v) return def;
    if (!strcmp(v, "on") || !strcmp(v, "1") || !strcmp(v, "yes") || !strcmp(v, "true")) return 1;
    if (!strcmp(v, "off") || !strcmp(v, "0") || !strcmp(v, "no") || !strcmp(v, "false")) return 0;
    return def;
}


/* the files root for fe9_set_files_root (see the header); NULL = none yet, the setup page asks */
const char* fe9_app_setup(int argc, char** argv) {
    static std::string root;
    const char* arg = argc > 1 && strncmp(argv[1], "-psn_", 5) != 0 ? argv[1] : nullptr;
    if (!fe9_app_mode()) return arg ? arg : "orig/GFEE01/files";
    if (!getenv("FE9_LOG")) {   /* FE9_LOG=stderr keeps the console output */
        std::string log = userDir() + "/fe9.log";
        if (freopen(log.c_str(), "w", stderr)) setvbuf(stderr, nullptr, _IONBF, 0);
    }
    setenv("FE9_GFX", "metal", 0);   /* "metal" = window mode (Vulkan on Linux, gx_aurora.cpp) */
    fprintf(stderr, "fe9-app: user directory %s\n", userDir().c_str());
#if !defined(__APPLE__) && !defined(_WIN32)
    /* AppImage: mods shipped in the package (FE9_BUNDLED_MODS, AppRun) are linked into the user's
       mods folder, unless a real folder of that name is there (it replaces the bundled one) */
    if (const char* b = getenv("FE9_BUNDLED_MODS"); b && *b && isDir(b)) {
        std::string mods = userDir() + "/mods";
        mkdirs(mods);
        std::string out;
        if (run({"/bin/sh", "-c", "ls -1 \"$0\"", b}, &out) == 0) {
            size_t pos = 0;
            while (pos < out.size()) {
                size_t nl = out.find('\n', pos);
                std::string n = out.substr(pos, nl == std::string::npos ? std::string::npos : nl - pos);
                pos = nl == std::string::npos ? out.size() : nl + 1;
                if (n.empty() || !isFile(std::string(b) + "/" + n + "/mod.ini")) continue;
                std::string dst = mods + "/" + n, src = std::string(b) + "/" + n;
                struct stat st;
                if (lstat(dst.c_str(), &st) == 0) {
                    if (!S_ISLNK(st.st_mode)) continue;   /* the player's own copy wins */
                    unlink(dst.c_str());                  /* a link from an older AppImage mount */
                }
                if (symlink(src.c_str(), dst.c_str()) == 0) fprintf(stderr, "fe9-app: bundled mod %s\n", n.c_str());
            }
        }
    }
#endif
    if (arg) return arg;
    std::string err;
    for (const char* cand : {(const char*)getenv("FE9_DISC"), fe9_setting("disc")}) {
        if (!cand || !*cand) continue;
        err = checkDisc(cand, root);
        if (err.empty()) {
            fprintf(stderr, "fe9-app: disc %s\n", root.c_str());
            return root.c_str();
        }
        fprintf(stderr, "fe9-app: %s: %s\n", cand, err.c_str());
    }
    if (automated()) {
        fprintf(stderr, "fe9-app: no usable disc (set FE9_DISC)\n");
        exit(2);
    }
    gDiscError = err;
    return nullptr;   /* the setup page asks (setup.cpp) */
}
}

int fe9_app_pick_disc(bool folder, std::string& root, std::string& err) {
    const char* t = getenv("FE9_CHOOSE_DISC");   /* tests: no dialog */
    std::string p = t && *t ? t : choose(folder);
    if (p.empty()) {
        err = fe9_choose_error();
        return err.empty() ? 0 : -1;
    }
    err = checkDisc(p, root);
    if (err.empty()) return 1;
    fprintf(stderr, "fe9-app: %s: %s\n", p.c_str(), err.c_str());
    return -1;
}
const char* fe9_app_use_disc(const std::string& r) {
    static std::string root;
    root = r;
    fe9_setting_set("disc", root.c_str());
    fprintf(stderr, "fe9-app: disc %s (stored)\n", root.c_str());
    return root.c_str();
}
const char* fe9_app_disc_error(void) { return gDiscError.c_str(); }
std::string fe9_choose_error(void) {
    std::lock_guard<std::mutex> g(gChooseLock);
    return gChooseError;
}
