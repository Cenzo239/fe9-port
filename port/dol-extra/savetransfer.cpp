/* Save export / import (mod menu page "Saves", docs/port/SAVE_TRANSFER.md). Model: the FE10
   port's port/rvl-extra/savetransfer.cpp, for the GameCube memory card.

   The game keeps all its saves in one memory card file, FIREEMBLEM8J of game GFEE / maker 01
   (19 blocks, docs/port/P6_CARD.md), which the port stores as a Dolphin-compatible .gci in the
   card folder (card_dol.cpp, fe9_card_dir()). Here the player can

     Export Saves         a new folder with that .gci (Dolphin: Memory Card Manager -> Import,
                          or copy it into a GCI folder such as Dolphin's GC/USA/Card A/)
     Import Saves         from a .gci (exported here, by Dolphin's Memory Card Manager, or from
                          a GCI folder) or a memory card image (.raw / .gcp: Dolphin's
                          MemoryCardA.USA.raw, a dump of a real card): the game's file is taken
                          out of it
     Import from Dolphin  the same from Dolphin's own memory card / GCI folder on this computer
                          (shown when one with a save of this game is found)

   Saves are never lost: before an import every .gci of the card folder is copied to
   <card folder>_backups/<date-time>-import/ (the folder of card_dol.cpp's own backups; the
   import stops if that copy fails), the old files of the game are moved there, the new file is
   written through a temporary name + rename, and the file is checked (game, size, at least one
   save slot with the right magic) before anything is written. An import restarts the game
   (the card layer keeps the card in memory, and the game reads the saves at its start).

   Dialogs: the system's file / folder choosers (app_mac.cpp) from a helper thread; the
   confirmation is part of the page. The file work runs on the game thread
   (fe9_saves_frame, between frames: never inside a CARD call).

   Tests (no dialogs):
     FE9_SAVES_AT=F:cmd[;F:cmd]   at frame F run "export:DIR", "import:PATH" (asks on the page)
                                  or "confirm" (the page's "Import and Restart")
     FE9_SAVES_NO_RESTART=1       after an import print "fe9-saves: restart" and _exit(0) */
#include "fe9/gamemenu.h"

#include <imgui.h>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <mutex>
#include <string>
#include <system_error>
#include <thread>
#include <vector>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <shellapi.h>
#else
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

#ifdef _WIN32
#define FE9_FILE_MANAGER "Explorer"
#elif defined(__linux__)
#define FE9_FILE_MANAGER "the file manager"
#else
#define FE9_FILE_MANAGER "Finder"
#endif

extern "C" const char* fe9_card_dir(void);                                      /* card_dol.cpp */
extern "C" int fe9_choose_folder(const char* prompt, char* out, int n);        /* app_mac.cpp */
extern "C" int fe9_choose_save_file(const char* prompt, char* out, int n);
void fe9_restart_game(void);                                                    /* modbuild.cpp */
#ifndef _WIN32
extern char** environ;
#endif

namespace fs = std::filesystem;

namespace {
constexpr size_t kSector = 0x2000, kDirSize = 0x40;
const char kName[] = "FIREEMBLEM8J";
const char kGciName[] = "01-GFEE-FIREEMBLEM8J.gci";

uint16_t be16(const uint8_t* p) { return (uint16_t)(p[0] << 8 | p[1]); }
uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }

/* not time(): the game has a data object named `time` (0x80368760) that the link binds */
time_t nowSec() {
    struct timespec rt;
    clock_gettime(CLOCK_REALTIME, &rt);
    return rt.tv_sec;
}
std::string stamp(const char* fmt) {
    time_t t = nowSec();
    struct tm lt;
#ifdef _WIN32
    localtime_s(&lt, &t);
#else
    localtime_r(&t, &lt);
#endif
    char b[64];
    strftime(b, sizeof b, fmt, &lt);
    return b;
}

bool readFile(const fs::path& p, std::vector<uint8_t>& out, size_t limit = 64u << 20) {
    std::error_code ec;
    uintmax_t n = fs::file_size(p, ec);
    if (ec || n > limit) return false;
    FILE* f = fopen(p.string().c_str(), "rb");
    if (!f) return false;
    out.resize((size_t)n);
    bool ok = fread(out.data(), 1, out.size(), f) == out.size();
    fclose(f);
    return ok;
}
bool writeFileAtomic(const fs::path& p, const std::vector<uint8_t>& d) {
    std::string tmp = p.string() + ".tmp";
    FILE* f = fopen(tmp.c_str(), "wb");
    if (!f) return false;
    bool ok = fwrite(d.data(), 1, d.size(), f) == d.size();
    ok = fflush(f) == 0 && ok;
    ok = fclose(f) == 0 && ok;
#ifdef _WIN32
    if (!ok || !MoveFileExA(tmp.c_str(), p.string().c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
#else
    if (!ok || rename(tmp.c_str(), p.string().c_str()) != 0) {
#endif
        remove(tmp.c_str());
        return false;
    }
    return true;
}

/* ------------------------------------------------------------------ the game's file */

/* a 64-byte directory entry of this game's save file */
bool isOurEntry(const uint8_t* d) {
    return !memcmp(d, "GFEE", 4) && !memcmp(d + 4, "01", 2) && !strncmp((const char*)d + 8, kName, 32);
}

struct SaveInfo {
    int slots = 0;           /* slots with the save magic */
    std::string newest;      /* date text of the newest slot ("12/17/26 13:32") */
};
/* the slots in the file data (card byte order: big-endian headers), docs/port/P6_CARD.md */
SaveInfo inspect(const std::vector<uint8_t>& gci) {
    SaveInfo si;
    uint32_t best = 0;
    for (size_t off = kDirSize; off + 0x70 <= gci.size(); off += kSector) {
        const uint8_t* s = gci.data() + off;
        if (be32(s + 0x40) != 0x4645384Au || be32(s + 0x44) != 0x20050201u) continue;
        si.slots++;
        uint32_t cnt = be32(s + 0x48);
        if (si.newest.empty() || cnt >= best) {
            best = cnt;
            std::string t((const char*)s + 0x20, 0x20);
            t.erase(std::find(t.begin(), t.end(), '\0'), t.end());
            while (!t.empty() && t.back() == ' ') t.pop_back();
            while (!t.empty() && t.front() == ' ') t.erase(t.begin());
            si.newest = t;
        }
    }
    return si;
}

/* a whole .gci of this game: header + length * 8 KiB, at least one save slot */
std::string checkGci(const std::vector<uint8_t>& g) {
    if (g.size() < kDirSize) return "The file is too small to be a GameCube save.";
    if (!isOurEntry(g.data())) {
        if (!memcmp(g.data(), "GFE", 3) || !memcmp(g.data(), "GFP", 3))
            return "This save is of another version of the game (" + std::string((const char*)g.data(), 4) +
                   "); this port runs the US release (GFEE).";
        return "This is not a save of Fire Emblem: Path of Radiance (US).";
    }
    size_t len = be16(g.data() + 56);
    if (len == 0 || g.size() != kDirSize + len * kSector) return "The save file is damaged (its size does not match its header).";
    if (inspect(g).slots == 0) return "The save file holds no save of the game.";
    return "";
}

/* the game's file out of a memory card image (.raw / .gcp: 8 KiB blocks; 0 header, 1/2
   directory, 3/4 block allocation map, the newer of each pair counts) */
std::string fromCardImage(const std::vector<uint8_t>& img, std::vector<uint8_t>& gci) {
    if (img.size() < 5 * kSector || img.size() % kSector) return "This is not a GameCube memory card image.";
    const size_t nBlocks = img.size() / kSector;
    auto blk = [&](size_t b) { return img.data() + b * kSector; };
    const uint8_t* dir = (int16_t)be16(blk(2) + 0x1FFA) > (int16_t)be16(blk(1) + 0x1FFA) ? blk(2) : blk(1);
    const uint8_t* bat = (int16_t)be16(blk(4) + 4) > (int16_t)be16(blk(3) + 4) ? blk(4) : blk(3);
    for (int i = 0; i < 127; i++) {
        const uint8_t* e = dir + i * kDirSize;
        if (e[0] == 0xFF || !isOurEntry(e)) continue;
        size_t len = be16(e + 56);
        uint16_t b = be16(e + 54);
        gci.assign(e, e + kDirSize);
        for (size_t k = 0; k < len; k++) {
            if (b < 5 || b >= nBlocks) return "The memory card image is damaged (the save's blocks are out of range).";
            gci.insert(gci.end(), blk(b), blk(b) + kSector);
            uint16_t next = be16(bat + 0x0A + (b - 5) * 2);
            if (k + 1 < len && (next == 0xFFFF || next == 0)) return "The memory card image is damaged (the save's block chain ends early).";
            b = next;
        }
        /* card position fields mean nothing outside that card (as Dolphin's export) */
        gci[54] = gci[55] = 0xFF;
        return checkGci(gci);
    }
    return "There is no save of Fire Emblem: Path of Radiance (US) on this memory card.";
}

/* a source file: .gci, or a memory card image */
std::string loadSource(const std::string& path, std::vector<uint8_t>& gci) {
    std::vector<uint8_t> d;
    if (!readFile(path, d)) return "The file could not be read.";
    if (d.size() >= kDirSize && isOurEntry(d.data())) {
        gci = std::move(d);
        return checkGci(gci);
    }
    std::string ext = fs::path(path).extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
    if (ext == ".gcs" || ext == ".sav")
        return "Saves in .gcs / .sav format are not supported: import them into Dolphin's Memory Card Manager and "
               "export them as .gci.";
    if (d.size() >= 5 * kSector && d.size() % kSector == 0) return fromCardImage(d, gci);
    if (d.size() >= kDirSize) return checkGci(d);
    return "This is not a GameCube save.";
}

/* the .gci files of this game in the card folder */
std::vector<fs::path> ourFiles(const fs::path& dir) {
    std::vector<fs::path> v;
    std::error_code ec;
    for (auto it = fs::directory_iterator(dir, ec); !ec && it != fs::directory_iterator(); it.increment(ec)) {
        std::string ext = it->path().extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
        std::error_code e2;
        if (ext != ".gci" || !it->is_regular_file(e2)) continue;
        FILE* f = fopen(it->path().string().c_str(), "rb");
        if (!f) continue;
        uint8_t h[kDirSize];
        bool ok = fread(h, 1, sizeof h, f) == sizeof h;
        fclose(f);
        if (ok && isOurEntry(h)) v.push_back(it->path());
    }
    std::sort(v.begin(), v.end());
    return v;
}
fs::path cardDir() { return fs::path(fe9_card_dir()); }
fs::path backupsDir() { return fs::path(std::string(fe9_card_dir()) + "_backups"); }

/* Dolphin's memory card A on this computer: a GCI folder or a .raw image, with a save of this
   game ("" = none) */
std::string dolphinSave() {
    std::vector<fs::path> roots;
    const char* home = getenv("HOME");
#if defined(__APPLE__)
    if (home) roots.push_back(fs::path(home) / "Library/Application Support/Dolphin/GC");
#elif defined(_WIN32)
    if (const char* a = getenv("APPDATA")) roots.push_back(fs::path(a) / "Dolphin Emulator/GC");
    if (const char* u = getenv("USERPROFILE")) roots.push_back(fs::path(u) / "Documents/Dolphin Emulator/GC");
#else
    if (const char* x = getenv("XDG_DATA_HOME"); x && *x) roots.push_back(fs::path(x) / "dolphin-emu/GC");
    if (home) {
        roots.push_back(fs::path(home) / ".local/share/dolphin-emu/GC");
        roots.push_back(fs::path(home) / ".dolphin-emu/GC");
        roots.push_back(fs::path(home) / ".var/app/org.DolphinEmu.dolphin-emu/data/dolphin-emu/GC");   /* Flatpak */
    }
#endif
    std::error_code ec;
    for (const fs::path& r : roots) {
        for (const char* d : {"USA/Card A", "Card A"}) {
            fs::path p = r / d / kGciName;
            if (fs::is_regular_file(p, ec)) return p.string();
        }
        for (const char* f : {"MemoryCardA.USA.raw", "MemoryCardA.raw"}) {
            fs::path p = r / f;
            std::vector<uint8_t> img, gci;
            if (fs::is_regular_file(p, ec) && readFile(p, img) && fromCardImage(img, gci).empty()) return p.string();
        }
    }
    return "";
}

void reveal(const fs::path& p) {
    std::error_code ec;
    fs::create_directories(p, ec);
#if defined(_WIN32)
    ShellExecuteW(nullptr, L"open", p.wstring().c_str(), nullptr, nullptr, SW_SHOWNORMAL);
#else
    std::string s = p.string();
#if defined(__APPLE__)
    const char* av[] = {"/usr/bin/open", s.c_str(), nullptr};
#else
    const char* av[] = {"xdg-open", s.c_str(), nullptr};
#endif
    pid_t pid;
    if (posix_spawnp(&pid, av[0], nullptr, nullptr, (char* const*)av, environ) == 0) {
        std::thread([pid] {
            int st;
            waitpid(pid, &st, 0);
        }).detach();
    }
#endif
}

/* ------------------------------------------------------------------ state */

std::mutex gLock;
std::atomic<bool> gBusy{false};     /* a dialog is open */
std::string gStatus;                /* last result (gLock) */
bool gStatusWarn = false;
/* dialog results for the game thread (gLock) */
std::string gPickExport, gPickImport;
/* a checked import waiting for "Import and Restart" (game thread only) */
std::vector<uint8_t> gPending;
std::string gPendingFrom;
SaveInfo gPendingInfo;
bool gConfirm = false;

void setStatus(const std::string& s, bool warn) {
    std::lock_guard<std::mutex> g(gLock);
    gStatus = s;
    gStatusWarn = warn;
    if (!s.empty()) fprintf(stderr, "fe9-saves: %s\n", s.c_str());
}

void askExport() {
    if (gBusy.exchange(true)) return;
    std::thread([] {
        char buf[4096];
        if (fe9_choose_folder("Choose where to put the exported saves", buf, sizeof buf)) {
            std::lock_guard<std::mutex> g(gLock);
            gPickExport = buf;
        }
        gBusy = false;
    }).detach();
}
void askImport() {
    if (gBusy.exchange(true)) return;
    std::thread([] {
        char buf[4096];
        if (fe9_choose_save_file("Choose a Path of Radiance save (.gci) or a memory card (.raw)", buf, sizeof buf)) {
            std::lock_guard<std::mutex> g(gLock);
            gPickImport = buf;
        }
        gBusy = false;
    }).detach();
}

/* game thread */
void doExport(const std::string& where) {
    auto files = ourFiles(cardDir());
    if (files.empty()) {
        setStatus("There is no save to export yet.", true);
        return;
    }
    std::error_code ec;
    fs::path dir = fs::path(where) / ("Path of Radiance Saves " + stamp("%Y-%m-%d %H-%M"));
    for (int i = 2; fs::exists(dir, ec); i++) dir = fs::path(where) / ("Path of Radiance Saves " + stamp("%Y-%m-%d %H-%M") + " " + std::to_string(i));
    fs::create_directories(dir, ec);
    std::vector<uint8_t> d;
    if (ec || !readFile(files[0], d) || !checkGci(d).empty() || !writeFileAtomic(dir / kGciName, d)) {
        setStatus("The export failed: " + dir.string() + " could not be written.", true);
        return;
    }
    setStatus("Exported to " + dir.make_preferred().string() + ".", false);   /* Windows: one kind of slash */
}
const char* gAsker = "Import Saves...";   /* the entry that asked the import question: selected again after it */
void doPick(const std::string& path, const char* asker = "Import Saves...") {
    gAsker = asker;
    std::vector<uint8_t> gci;
    std::string err = loadSource(path, gci);
    if (!err.empty()) {
        setStatus(fs::path(path).filename().string() + ": " + err, true);
        return;
    }
    gPending = std::move(gci);
    fe9_gamemenu_select("Cancel");   /* a second A by mistake must not replace the saves */
    gPendingFrom = path;
    gPendingInfo = inspect(gPending);
    setStatus("", false);
}
void doImport() {
    if (gPending.empty()) return;
    const fs::path dir = cardDir();
    std::error_code ec;
    fs::create_directories(dir, ec);
    /* every .gci of the card folder into a new backup folder first */
    fs::path bdir = backupsDir() / (stamp("%Y%m%d-%H%M%S") + "-import");
    for (int i = 2; fs::exists(bdir, ec); i++) bdir = backupsDir() / (stamp("%Y%m%d-%H%M%S") + "-import-" + std::to_string(i));
    fs::create_directories(bdir, ec);
    bool ok = !ec;
    for (auto it = fs::directory_iterator(dir, ec); ok && !ec && it != fs::directory_iterator(); it.increment(ec)) {
        std::string ext = it->path().extension().string();
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
        std::error_code e2;
        if (ext != ".gci" || !it->is_regular_file(e2)) continue;
        fs::copy_file(it->path(), bdir / it->path().filename(), fs::copy_options::overwrite_existing, e2);
        if (e2) ok = false;
    }
    if (!ok) {
        setStatus("Nothing was imported: your saves could not be backed up to " + bdir.string() + ".", true);
        gPending.clear();
        return;
    }
    /* the game's old files go (they are in the backup); a second file of the same name would be
       skipped by the card layer */
    for (const fs::path& p : ourFiles(dir)) fs::remove(p, ec);
    if (!writeFileAtomic(dir / kGciName, gPending)) {
        setStatus("The import failed: the save could not be written. Your saves are in " + bdir.string() + ".", true);
        gPending.clear();
        return;
    }
    fprintf(stderr, "fe9-saves: imported %s (%d slots), backup %s\n", gPendingFrom.c_str(), gPendingInfo.slots, bdir.string().c_str());
    gPending.clear();
    if (getenv("FE9_SAVES_NO_RESTART")) {
        fprintf(stderr, "fe9-saves: restart\n");
        fflush(nullptr);
        _exit(0);   /* not exit(): the graphics device would be torn down under the running frame */
    }
    fe9_restart_game();
    setStatus("The save was imported. Restart the game to use it.", true);
}

std::string localLine() {
    auto files = ourFiles(cardDir());
    if (files.empty()) return "No save yet.";
    std::vector<uint8_t> d;
    if (!readFile(files[0], d) || !checkGci(d).empty()) return "Your save file could not be read.";
    SaveInfo si = inspect(d);
    return "Your saves: " + std::to_string(si.slots) + " slot" + (si.slots == 1 ? "" : "s") + " in use, last saved " + si.newest + ".";
}

/* FE9_SAVES_AT=F:cmd[;F:cmd] (tests) */
void scripted(int frame) {
    static const char* e = getenv("FE9_SAVES_AT");
    if (!e) return;
    for (const char* p = e; *p;) {
        const char* end = strchr(p, ';');
        std::string item(p, end ? (size_t)(end - p) : strlen(p));
        size_t c = item.find(':');
        if (c != std::string::npos && atoi(item.c_str()) == frame) {
            std::string cmd = item.substr(c + 1);
            if (cmd.rfind("export:", 0) == 0) doExport(cmd.substr(7));
            else if (cmd.rfind("import:", 0) == 0) doPick(cmd.substr(7));
            else if (cmd == "confirm") doImport();
        }
        if (!end) break;
        p = end + 1;
    }
}
}  // namespace

/* the mod menu page "Saves" (gamemenu.cpp) */
void fe9_rows_saves(GRows& r) {
    if (!gPending.empty()) {
        r.push_back(grow_info("Import " + fs::path(gPendingFrom).filename().string() + ": " + std::to_string(gPendingInfo.slots) +
                              " slot" + (gPendingInfo.slots == 1 ? "" : "s") + ", last saved " + gPendingInfo.newest + "."));
        r.push_back(grow_info("It replaces all your saves here. They are backed up first. The game restarts.", true));
        r.push_back(grow_action("Import and Restart", [] { gConfirm = true; }, "Replaces your saves with this one and restarts the game."));
        r.push_back(grow_action("Cancel", [] { gPending.clear(); fe9_gamemenu_select(gAsker); }, "Keeps your saves as they are."));
        return;
    }
    static std::string sLocal;
    static int sAge = 0;
    if (sAge-- <= 0) {   /* the page is built every frame: read the file twice a second */
        sLocal = localLine();
        sAge = 30;
    }
    r.push_back(grow_info(sLocal));
    GRow a = grow_action("Export Saves...", askExport,
                         "Copies your save file (all slots) into a new folder. Dolphin: Memory Card Manager, Import.");
    a.enabled = !gBusy;
    r.push_back(a);
    GRow im = grow_action("Import Saves...", askImport,
                          "From a .gci file (exported here or from Dolphin) or a memory card image (.raw). "
                          "Your saves are backed up first; the game restarts.");
    im.enabled = !gBusy;
    r.push_back(im);
    static std::string sDolphin = dolphinSave();   /* once: the page is built every frame */
    if (!sDolphin.empty()) {
        GRow d = grow_action("Import from Dolphin", [] { doPick(sDolphin, "Import from Dolphin"); },
                             "Your save of this game on Dolphin's memory card A. Your saves here are backed up first; "
                             "the game restarts.");
        d.enabled = !gBusy;
        r.push_back(d);
    }
    r.push_back(grow_action("Show Backups in " FE9_FILE_MANAGER, [] { reveal(backupsDir()); },
                            "Copies of your saves: made at every start, before the game replaces a save and before every import."));
    r.push_back(grow_action("Show Save Folder in " FE9_FILE_MANAGER, [] { reveal(cardDir()); },
                            "The folder of the memory card (" + std::string(kGciName) + ")."));
    /* the dialog's result goes last: a line appearing above the entries would move the
       selection to the next entry (the menu keeps the row number) */
    std::lock_guard<std::mutex> g(gLock);
    if (gBusy) r.push_back(grow_info("A dialog is open (it may be behind the game window).", true));
    else if (!gStatus.empty()) r.push_back(grow_info(gStatus, gStatusWarn));
}

/* Advanced View (mods.cpp) */
void fe9_saves_menu(void) {
    {
        std::lock_guard<std::mutex> g(gLock);
        if (gBusy) ImGui::TextColored(ImVec4(1, 0.77f, 0.43f, 1), "A dialog is open (it may be behind the game window).");
        else if (!gStatus.empty()) {
            if (gStatusWarn) ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1, 0.77f, 0.43f, 1));
            ImGui::TextWrapped("%s", gStatus.c_str());
            if (gStatusWarn) ImGui::PopStyleColor();
        }
    }
    if (!gPending.empty()) {
        ImGui::TextWrapped("Import %s: %d slots, last saved %s. It replaces all your saves here (backed up first); the game restarts.",
                           fs::path(gPendingFrom).filename().string().c_str(), gPendingInfo.slots, gPendingInfo.newest.c_str());
        if (ImGui::Button("Import and restart")) gConfirm = true;
        ImGui::SameLine();
        if (ImGui::Button("Cancel")) gPending.clear();
        return;
    }
    ImGui::BeginDisabled(gBusy);
    if (ImGui::Button("Export saves...")) askExport();
    ImGui::SameLine();
    if (ImGui::Button("Import saves...")) askImport();
    static std::string sDolphin = dolphinSave();
    if (!sDolphin.empty()) {
        ImGui::SameLine();
        if (ImGui::Button("Import from Dolphin")) doPick(sDolphin);
    }
    ImGui::EndDisabled();
    if (ImGui::Button("Show backups")) reveal(backupsDir());
    ImGui::SameLine();
    if (ImGui::Button("Show save folder")) reveal(cardDir());
}

/* game thread, every frame (mods.cpp fe9_mods_frame) */
void fe9_saves_frame(int frame) {
    std::string ex, im;
    {
        std::lock_guard<std::mutex> g(gLock);
        ex.swap(gPickExport);
        im.swap(gPickImport);
    }
    if (!ex.empty()) doExport(ex);
    if (!im.empty()) doPick(im);
    if (gConfirm) {
        gConfirm = false;
        doImport();
    }
    scripted(frame);
}
