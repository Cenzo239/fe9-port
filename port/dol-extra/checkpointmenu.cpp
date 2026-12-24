/* checkpointmenu.cpp: the windows of the checkpoints (checkpoints.cpp, docs/port/MODS.md
   "Checkpoints"): the list the map menu's entry opens (save, load, overwrite, delete) and the
   part of the mod menu page "Rewind and Checkpoints" (switch, save, load, export, import). On the
   title screen, in the base or in another army's phase the list only loads and deletes.

   Tests (no dialogs): FE9_CHECKPOINTS_AT=F:cmd[;F:cmd], at frame F "export:DIR" or "import:FILE". */
#include "fe9/checkpoints.h"
#include "fe9/gamemenu.h"
#include "fe9/mods.h"

#include <imgui.h>

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <mutex>
#include <thread>

extern "C" {
int fe9_choose_folder(const char* prompt, char* out, int n);             /* app_mac.cpp */
int fe9_choose_checkpoint_files(const char* prompt, char* out, int n);   /* one path per line */
void fn_801475FC(const char* name, int volume);
}

namespace fs = std::filesystem;

namespace {
void sound(const char* name) { fn_801475FC(name, 100); }

/* ---- the list on the map */
enum View { LIST, ENTRY, OVERWRITE, DELETE_, DELETE_ALL };
std::atomic<bool> gWant{false}, gOpen{false};
std::atomic<bool> gLoadFirst{false};   /* from the mod menu's "Load Checkpoint...": the newest one selected */
std::atomic<bool> gWantAll{false};     /* the mod menu's "Delete All Checkpoints...": ask, wherever the game is */
std::atomic<int> gKey{-1};             /* a shortcut: 0 save, 1 load the newest */
std::atomic<bool> gSaveNow{false};     /* the mod menu's "Save New Checkpoint" */

/* ---- export / import */
std::mutex gLock;
std::atomic<bool> gBusy{false};
std::string gPickExport, gPickImport;   /* dialog results for the game thread (gLock) */
struct Picture { std::string path; std::vector<uint8_t> png; };
std::vector<Picture> gPictures;         /* taken, for the game thread (gLock) */
std::string gStatus;                    /* game thread */
bool gStatusWarn;

/* "Ch.12: A Strange Land" -> "A Strange Land"; the number is in the entry itself */
std::string chapterName(const Checkpoint& c) {
    size_t p = c.title.find(": ");
    return p == std::string::npos ? c.title : c.title.substr(p + 2);
}
std::string plural(size_t n) { return std::to_string(n) + (n == 1 ? " checkpoint" : " checkpoints"); }
void setStatus(const std::string& s, bool warn) {
    gStatus = s;
    gStatusWarn = warn;
    fprintf(stderr, "fe9-checkpoint: %s\n", s.c_str());
}
void pictureTaken(const std::string& path, const uint8_t* rgba, unsigned w, unsigned h) {   /* its own thread */
    std::vector<uint8_t> png = fe9_small_png(rgba, w, h, 256, 144);
    std::lock_guard<std::mutex> g(gLock);
    gPictures.push_back({path, std::move(png)});
}
void ask(bool exporting) {
    if (gBusy.exchange(true)) return;
    std::thread([exporting] {
        std::vector<char> buf(1 << 16);
        int ok = exporting ? fe9_choose_folder("Choose where to put the exported checkpoints", buf.data(), (int)buf.size())
                           : fe9_choose_checkpoint_files("Choose checkpoints (.checkpoint)", buf.data(), (int)buf.size());
        if (ok) {
            std::lock_guard<std::mutex> g(gLock);
            (exporting ? gPickExport : gPickImport) = buf.data();
        }
        gBusy = false;
    }).detach();
}
void doExport(const std::string& where) {
    const std::vector<Checkpoint>& list = fe9_checkpoints(true);
    if (list.empty()) return setStatus("There is no checkpoint to export yet.", true);
    struct timespec rt;   /* not time(): a data object of the game */
    clock_gettime(CLOCK_REALTIME, &rt);
    time_t t = rt.tv_sec;
    struct tm lt = {};
#ifdef _WIN32
    localtime_s(&lt, &t);
#else
    localtime_r(&t, &lt);
#endif
    char day[32];
    strftime(day, sizeof day, "%Y-%m-%d %H-%M", &lt);
    std::error_code ec;
    const std::string name = std::string("Path of Radiance Checkpoints ") + day;
    fs::path dir = fs::path(where) / name;
    for (int i = 2; fs::exists(dir, ec); i++) dir = fs::path(where) / (name + " " + std::to_string(i));
    fs::create_directories(dir, ec);
    size_t n = 0;
    for (const Checkpoint& c : list) {
        std::vector<uint8_t> d;
        if (fe9_file_read(c.path, d, 1 << 20) && fe9_file_write((dir / fs::path(c.path).filename()).string(), d)) n++;
    }
    std::string to = dir.make_preferred().string();
    if (n == list.size()) setStatus(plural(n) + " exported to " + to + ".", false);
    else setStatus("Only " + std::to_string(n) + " of " + plural(list.size()) + " could be written to " + to + ".", true);
}
void doImport(const std::string& paths) {
    size_t added = 0, known = 0, failed = 0;
    std::string why;
    for (size_t at = 0; at < paths.size();) {
        size_t end = paths.find('\n', at);
        if (end == std::string::npos) end = paths.size();
        std::string p = paths.substr(at, end - at);
        at = end + 1;
        if (!p.empty() && p.back() == '\r') p.pop_back();
        if (p.empty()) continue;
        bool k;
        std::string err = fe9_checkpoint_import(p, &k);
        if (!err.empty()) failed++, why = fs::path(p).filename().string() + ": " + err;
        else if (k) known++;
        else added++;
    }
    std::string s;
    if (added || !failed) s = plural(added) + " imported.";
    if (known) s += (s.empty() ? "" : " ") + std::to_string(known) + (known == 1 ? " was" : " were") + " already here.";
    if (failed) s += (s.empty() ? "" : " ") + (failed > 1 ? std::to_string(failed) + " files could not be used. " : std::string()) + why;
    setStatus(s, failed > 0);
}
void openToLoad() {
    fe9_mods_menu_close();
    gLoadFirst = true;
    gWant = true;
}
void scripted(int frame) {
    static const char* e = getenv("FE9_CHECKPOINTS_AT");
    if (!e) return;
    std::string all = e;
    for (size_t at = 0; at < all.size();) {
        size_t end = std::min(all.find(';', at), all.size());
        std::string item = all.substr(at, end - at);
        at = end + 1;
        size_t c = item.find(':');
        if (c == std::string::npos || atoi(item.c_str()) != frame) continue;
        std::string cmd = item.substr(c + 1);
        if (cmd.rfind("export:", 0) == 0) doExport(cmd.substr(7));
        else if (cmd.rfind("import:", 0) == 0) doImport(cmd.substr(7));
    }
}
}  // namespace

extern "C" {
void fe9_mods_checkpoint_list(void) { gWant = true; }
int fe9_mods_checkpoint_list_open(void) { return gOpen.load(); }
}

/* game thread, every frame (mods.cpp): the logic always, the window only with Dear ImGui (ui) */
void fe9_checkpoint_overlay(int ui) {
    static int view, sel, entry, waited, held;
    static uint32_t prev;
    static std::string msg;
    uint32_t now = fe9_gamemenu_pad_actions();
    if (gWant.load() && !gOpen.load()) {
        if (fe9_checkpoints_enabled() && fe9_checkpoint_can_load()) {
            gWant = false;
            gOpen = true;
            fe9_checkpoints(true);
            view = LIST;
            entry = waited = held = 0;
            sel = gLoadFirst.exchange(false) && fe9_checkpoint_ready() && !fe9_checkpoints().empty() ? 1 : 0;
            prev = now;
            msg.clear();
            sound("SFX_SYS_WINDOW_OPEN1");
            fprintf(stderr, "fe9-checkpoint: list open (%zu)\n", fe9_checkpoints().size());
        } else if (++waited > 90) {   /* from the map menu: the free cursor comes back a few frames later */
            sound("SFX_SYS_MISS1");
            gWant = false;
            gLoadFirst = false;
            waited = 0;
        }
    }
    if (gWantAll.exchange(false) && !gOpen.load() && !fe9_checkpoints(true).empty()) {
        gOpen = true;
        view = DELETE_ALL;
        sel = entry = held = 0;
        prev = now;
        msg.clear();
        sound("SFX_SYS_WINDOW_OPEN1");
    }
    if (!gOpen.load()) return;
    const bool map = fe9_checkpoint_ready();   /* else nothing to save: title screen, base, other phases */
    const int top = map ? 1 : 0;               /* rows above the checkpoints */
    if (view != DELETE_ALL && !fe9_checkpoint_can_load()) {
        gOpen = false;
        return;
    }
    const std::vector<Checkpoint>& list = fe9_checkpoints();
    std::vector<std::string> labels;
    std::vector<Fe9Card> cards;   /* the list; the other views are plain labels */
    std::string big;              /* the picture above Load / Overwrite / Delete */
    std::string title = "Checkpoints", note, help, confirm = "Select";
    if (view != LIST && view != DELETE_ALL && entry >= (int)list.size()) view = LIST, sel = 0;
    if (view == LIST) {
        if (map) labels.push_back("Save New Checkpoint");
        else if (list.empty()) labels.push_back("No checkpoint yet");
        for (const std::string& l : labels) cards.push_back({l, "", ""});
        for (const Checkpoint& c : list) {
            labels.push_back(fe9_checkpoint_label(c));
            cards.push_back({labels.back(), fe9_checkpoint_when(c) + "   " + chapterName(c), c.path});
        }
        const bool onOne = sel >= top && sel - top < (int)list.size();
        if (!map && !onOne) help = "Checkpoints are saved on the map, in your own phase.";
        else if (!onOne) help = "Your normal saves stay untouched.", confirm = "Save";
        else help = map ? "Load, overwrite or delete this checkpoint." : "Load or delete this checkpoint.";
        note = list.empty() ? (map ? "No checkpoint yet" : "") : plural(list.size());
    } else if (view == DELETE_ALL) {
        title = "Delete All Checkpoints";
        labels = {"No", "Yes"};
        note = plural(list.size());
        help = "Delete all your checkpoints? This cannot be undone. Your normal save files and exported checkpoints stay.";
    } else {
        const Checkpoint& c = list[entry];
        big = c.path;
        title = c.title.substr(0, c.title.find(':')) + ", Turn " + std::to_string(c.turn) + "   " + fe9_checkpoint_when(c);
        note = c.action.empty() ? c.title : c.action == "start" ? "Start of the turn" : c.action;
        if (view == ENTRY) {
            labels = {"Load", "Delete"};
            if (map) labels.insert(labels.begin() + 1, "Overwrite");
            help = sel == 0 ? (fe9_restart_anywhere() ? "Goes back to this moment. What you did since your last save or checkpoint is lost." : "Goes on from this moment.")
                   : sel == 1 && map ? "Replaces this checkpoint with this moment."
                              : "Removes this checkpoint for good.";
        } else {
            labels = {"No", "Yes"};
            help = view == OVERWRITE ? "Overwrite this checkpoint with this moment?" : "Delete this checkpoint? This cannot be undone.";
        }
    }
    if (!msg.empty()) note = msg;
    int n = (int)labels.size();
    auto edge = [&](int b) { return (now & (1u << b)) && !(prev & (1u << b)); };   /* up down left right confirm cancel */
    held = now & 0xF ? held + 1 : 0;
    bool rep = held > 20 && held % 5 == 0;
    int step = edge(0) || (rep && (now & 1)) ? -1 : edge(1) || (rep && (now & 2)) ? 1 : 0;
    bool ok = edge(4), cancel = edge(5);
    prev = now;
    if (view != LIST)
        for (const std::string& l : labels) cards.push_back({l, "", ""});
    fe9_gamemenu_cards(ui, title.c_str(), cards, sel, note.c_str(), help.c_str(), confirm.c_str(), big, fe9_checkpoint_picture);

    auto to = [&](int v, int s) { view = v, sel = s; };
    if (step && sel + step >= 0 && sel + step < n) {
        sel += step;
        msg.clear();
        sound("SFX_SYS_CURSOR_WINDOW_MOVE2");
    }
    if (cancel) {
        sound("SFX_SYS_CANCEL1");
        msg.clear();
        if (view == LIST || view == DELETE_ALL) gOpen = false;
        else if (view == ENTRY) to(LIST, entry + top);
        else to(ENTRY, view == OVERWRITE ? 1 : 1 + top);
    } else if (ok) {
        msg.clear();
        bool good = true;
        if (view == LIST && list.empty() && !map) {
            good = false;
        } else if (view == DELETE_ALL) {
            if (sel == 1) {
                int gone = 0;
                while (!fe9_checkpoints().empty() && fe9_checkpoint_delete((int)fe9_checkpoints().size() - 1)) gone++;
                good = fe9_checkpoints().empty();
                setStatus(good ? plural(gone) + " deleted." : "Not all checkpoints could be deleted.", !good);
                msg = gStatus;
            }
            if (sel == 1 && fe9_checkpoint_can_load()) to(LIST, 0);
            else gOpen = false;
        } else if ((view == LIST && map && sel == 0) || (view == OVERWRITE && sel == 1)) {
            int i = fe9_checkpoint_save(view == OVERWRITE ? entry : -1);
            good = i >= 0;
            msg = good ? "Checkpoint saved" : "The checkpoint could not be saved";
            to(LIST, good ? i + 1 : 0);
        } else if (view == LIST) {
            entry = sel - top;
            to(ENTRY, 0);
        } else if (view == ENTRY && sel == 0) {
            good = fe9_checkpoint_load(entry);
            if (good) gOpen = false;
            else msg = "This checkpoint could not be loaded";
        } else if (view == ENTRY) {
            to(sel == 1 && map ? OVERWRITE : DELETE_, 0);
        } else if (sel == 0) {
            to(ENTRY, view == OVERWRITE ? 1 : 1 + top);
        } else {
            good = fe9_checkpoint_delete(entry);
            msg = good ? "Checkpoint deleted" : "The checkpoint could not be deleted";
            to(LIST, 0);
        }
        sound(good ? "SFX_SYS_SELECT1" : "SFX_SYS_MISS1");
    }
}

void fe9_checkpoint_take_picture(const std::string& path) {
    fe9_gamemenu_picture_changed(path);   /* the name may have been used before */
    fe9_gfx_request_picture(path, pictureTaken);
}

static bool keysOn() { return fe9_checkpoints_enabled() && fe9_setting_bool("checkpoints.keys", 1); }
void fe9_checkpoint_key(int load) {
    if (keysOn() && !gOpen.load() && !fe9_mods_settings_open()) gKey = load;
}
/* the shortcuts say what happened: no window is open that could */
static void shortcut(int load) {
    bool ok = false;
    std::string say;
    if (load) {
        const bool any = !fe9_checkpoints(true).empty();
        ok = any && fe9_checkpoint_can_load() && fe9_checkpoint_load(0);
        say = ok ? "Loading " + fe9_checkpoint_label(fe9_checkpoints()[0]) : !any ? "No checkpoint yet"
              : fe9_checkpoint_can_load() ? "The checkpoint could not be loaded"
                                          : "Can't load now: only in a chapter or in the main menu";
    } else {
        const bool can = fe9_checkpoint_ready();
        int i = can ? fe9_checkpoint_save(-1) : -1;
        ok = i >= 0;
        say = ok ? "Checkpoint saved: " + fe9_checkpoint_label(fe9_checkpoints()[i])
              : can ? "The checkpoint could not be saved" : "Can't save now: only in your own turn, with no menu open";
    }
    fe9_gamemenu_notice(say);
    fprintf(stderr, "fe9-checkpoint: shortcut: %s\n", say.c_str());
    sound(ok ? "SFX_SYS_SELECT1" : "SFX_SYS_MISS1");
}

/* mod menu page "Rewind and Checkpoints", below the rewind rows (mods.cpp) */
void fe9_rows_checkpoints(GRows& r) {
    r.push_back(grow_toggle("Checkpoints", "checkpoints.enabled",
                            "Save at any moment of your own phase and load it again later, also after closing the game. "
                            "In game: map menu, Checkpoints."));
    if (!fe9_checkpoints_enabled()) return;
    const size_t n = fe9_checkpoints().size();
    GRow sv = grow_action("Save New Checkpoint", [] { gSaveNow = true; }, "Saves this moment. Only on the map, in your own phase.");
    sv.enabled = fe9_checkpoint_ready();
    r.push_back(sv);
    GRow ld = grow_action("Load Checkpoint...", [] { openToLoad(); },
                          "Closes this menu and opens the list. Possible at any time in a chapter, on the title screen and in the main menu.");
    ld.enabled = n > 0 && fe9_checkpoint_can_load();
    r.push_back(ld);
    GRow ex = grow_action("Export Checkpoints...", [] { ask(true); }, "Copies all your checkpoints into a new folder, one file each.");
    ex.enabled = !gBusy && n > 0;
    r.push_back(ex);
    GRow im = grow_action("Import Checkpoints...", [] { ask(false); },
                          "Adds checkpoint files, also from another computer or system. Your own checkpoints stay.");
    im.enabled = !gBusy;
    r.push_back(im);
    GRow da = grow_action("Delete All Checkpoints...", [] {
        fe9_mods_menu_close();
        gWantAll = true;
    }, "Closes this menu and asks before anything is deleted. A single one is deleted in the list (Load Checkpoint).");
    da.enabled = !gBusy && n > 0;
    r.push_back(da);
    r.push_back(grow_toggle("Shortcuts", "checkpoints.keys",
                            "One key saves a checkpoint, another one loads the newest at once, without asking.", true));
    if (keysOn()) {
        r.push_back(fe9_input_control_row("checkpoint_save"));
        r.push_back(fe9_input_control_row("checkpoint_load"));
    }
    /* the dialog's result goes last: a line above the entries would move the selection */
    if (gBusy) r.push_back(grow_info("A dialog is open (it may be behind the game window).", true));
    else if (!gStatus.empty()) r.push_back(grow_info(gStatus, gStatusWarn));
    else r.push_back(grow_info(n ? "You have " + plural(n) + "." : "No checkpoint yet."));
}
/* Advanced View (mods.cpp), below its switch */
void fe9_checkpoint_menu(void) {
    if (!fe9_checkpoints_enabled()) return;
    bool keys = keysOn();
    if (ImGui::Checkbox("Shortcuts: save a checkpoint, load the newest (keys: page Controls)", &keys)) fe9_setting_set("checkpoints.keys", keys ? "on" : "off");
    ImGui::BeginDisabled(!fe9_checkpoint_ready());
    if (ImGui::Button("Save new checkpoint")) gSaveNow = true;
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::BeginDisabled(fe9_checkpoints().empty() || !fe9_checkpoint_can_load());
    if (ImGui::Button("Load checkpoint...")) openToLoad();
    ImGui::EndDisabled();
    ImGui::BeginDisabled(gBusy || fe9_checkpoints().empty());
    if (ImGui::Button("Export checkpoints...")) ask(true);
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::BeginDisabled(gBusy);
    if (ImGui::Button("Import checkpoints...")) ask(false);
    ImGui::EndDisabled();
    ImGui::BeginDisabled(gBusy || fe9_checkpoints().empty());
    if (ImGui::Button("Delete all checkpoints...")) fe9_mods_menu_close(), gWantAll = true;
    ImGui::EndDisabled();
    if (!gStatus.empty()) ImGui::TextWrapped("%s", gStatus.c_str());
}
void fe9_checkpoint_files_frame(int frame) {
    if (int k = gKey.exchange(-1); k >= 0) shortcut(k);
    if (gSaveNow.exchange(false)) {
        int i = fe9_checkpoint_save(-1);
        if (i >= 0) setStatus("Saved: " + fe9_checkpoint_label(fe9_checkpoints()[i]), false);
        else setStatus("The checkpoint could not be saved.", true);
        sound(i >= 0 ? "SFX_SYS_SELECT1" : "SFX_SYS_MISS1");
    }
    std::string ex, im;
    std::vector<Picture> pics;
    {
        std::lock_guard<std::mutex> g(gLock);
        ex.swap(gPickExport);
        im.swap(gPickImport);
        pics.swap(gPictures);
    }
    for (const Picture& p : pics)
        if (fe9_checkpoint_set_picture(p.path, p.png)) {
            fe9_gamemenu_picture_changed(p.path);
            fprintf(stderr, "fe9-checkpoint: picture of %s (%zu bytes)\n", fs::path(p.path).filename().string().c_str(), p.png.size());
        }
    if (!ex.empty()) doExport(ex);
    if (!im.empty()) doImport(im);
    scripted(frame);
}
