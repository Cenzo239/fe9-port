/* fe9/gamemenu.h: the game-styled mod menu (port/dol-extra/gamemenu.cpp, docs/port/MOD_MENU.md).
   Model: the FE10 port's fe10/gamemenu.h.

   The menu is a list of pages; a page is a list of rows that the code owning the settings builds
   fresh every frame (so a row always shows the current value). gamemenu.cpp draws them with the
   game's own window art, font, pointer and button glyphs, and moves through them with the
   GameCube controller as the game reads it (PADRead: keyboard, controllers and test scripts) and
   the mouse. Aurora build only (C++). */
#ifndef FE9_GAMEMENU_H
#define FE9_GAMEMENU_H

#ifdef __cplusplus
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

struct GRow {
    enum Kind {
        Section,   /* opens a page (act); names[0], if any, is shown as its value (Action too) */
        Toggle,    /* names = {Off, On}; cur 0/1; set(v) */
        Choice,    /* names[]; cur; set(i); left/right steps, Confirm steps forward */
        Action,    /* act() on Confirm */
        Info,      /* text only, not selectable */
    } kind = Info;
    std::string label;
    std::vector<std::string> names;
    int cur = 0;
    std::function<void(int)> set;
    std::function<void()> act;
    std::string help;        /* shown at the bottom while the row is selected */
    bool enabled = true;
    bool warn = false;       /* Info: highlighted note (restart needed ...) */
    bool scroll = false;     /* Info: can be selected, so that a long text scrolls */
    int indent = 0;          /* steps to the right: the row belongs to the row above */
};
using GRows = std::vector<GRow>;

/* row helpers (gamemenu.cpp); the setters save settings.ini and tell the mod layer */
GRow grow_info(const std::string& text, bool warn = false);
GRow grow_toggle(const std::string& label, const char* key, const std::string& help, int def = 0);
GRow grow_choice(const std::string& label, const char* key, std::vector<std::string> vals,
                 std::vector<std::string> names, const std::string& help, const char* def = nullptr);
GRow grow_action(const std::string& label, std::function<void()> act, const std::string& help = {});
GRow grow_section(const std::string& label, const char* page, const std::string& help);
#ifdef _WIN32
#define FE9_FILE_MANAGER "Explorer"
#elif defined(__linux__)
#define FE9_FILE_MANAGER "the file manager"
#else
#define FE9_FILE_MANAGER "Finder"
#endif
void fe9_reveal_folder(const std::string& dir);   /* savetransfer.cpp: Finder / Explorer / file manager */

/* page builders, each in the file that owns the state */
void fe9_rows_graphics(GRows& r);    /* mods.cpp */
void fe9_rows_textures(GRows& r);
void fe9_rows_mods(GRows& r);
void fe9_rows_battle_models(GRows& r);
void fe9_rows_tempo(GRows& r);
void fe9_rows_text(GRows& r);
void fe9_rows_rules(GRows& r);
void fe9_rows_rewind(GRows& r);
void fe9_rows_checkpoints(GRows& r);   /* checkpointmenu.cpp */
void fe9_checkpoint_menu(void);         /* checkpointmenu.cpp: the Advanced View part */
void fe9_checkpoint_overlay(int ui);    /* checkpointmenu.cpp: the list on the map, every frame */
void fe9_checkpoint_files_frame(int frame);   /* checkpointmenu.cpp: export / import between frames */
void fe9_rows_restart(GRows& r);
void fe9_rows_turbo(GRows& r);       /* input.cpp */
void fe9_rows_controls(GRows& r);
void fe9_rows_control_edit(GRows& r);   /* the inputs of the control chosen there */
GRow fe9_input_control_row(const char* action);   /* a row of the page Controls, for another page */
void fe9_checkpoint_key(int load);    /* checkpointmenu.cpp: a shortcut was pressed, 0 save, 1 load newest (any thread) */
void fe9_gamemenu_notice(const std::string& text);   /* game thread: a line at the top of the picture for 3 s */
void fe9_rows_saves(GRows& r);      /* savetransfer.cpp */
void fe9_rows_updates(GRows& r);    /* update.cpp */
void fe9_saves_menu(void);           /* savetransfer.cpp: the Advanced View part */
void fe9_saves_frame(int frame);     /* savetransfer.cpp: game thread, from fe9_mods_frame */
bool fe9_mods_outdated(void);         /* mods.cpp: a mod built from the disc should be rebuilt */
std::string fe9_input_binding_text(const char* action);   /* input.cpp: "V key or L1 / LB / L button" */
std::string fe9_input_key_name(const char* action);       /* its first key, "" without one */

/* replacement PNG for a texture key "tex1_..." in the enabled mods (mods.cpp), honouring the
   texture category switches; "" = none */
std::string fe9_mods_find_texture(const std::string& key);

/* screenshots with the menu (gx_aurora.cpp): the EFB read-back has no Dear ImGui layer, so the
   menu's draw commands of the captured frame are kept and painted onto the picture on the CPU */
std::shared_ptr<void> fe9_overlay_capture(void);
/* the game's picture without menu windows (gx_aurora.cpp): fn gets RGBA rows, on its own thread */
typedef void (*fe9_picture_fn)(const std::string& key, const uint8_t* rgba, unsigned w, unsigned h);
void fe9_gfx_request_picture(const std::string& key, fe9_picture_fn fn);
/* PNG in memory: a small copy of rgba, at most w x h */
std::vector<uint8_t> fe9_small_png(const uint8_t* rgba, unsigned srcW, unsigned srcH, unsigned w, unsigned h);
/* a list in the menu's style whose entries have a second line and a picture (checkpoints) */
struct Fe9Card {
    std::string text, sub;     /* sub empty: a plain entry */
    std::string picture;       /* key for load; empty: none */
};
typedef bool (*fe9_picture_load)(const std::string& key, std::vector<uint8_t>& png);
void fe9_gamemenu_cards(int drawUi, const char* title, const std::vector<Fe9Card>& cards, int sel, const char* note,
                        const char* help, const char* confirm, const std::string& big, fe9_picture_load load);
void fe9_gamemenu_picture_changed(const std::string& key);   /* game thread: load it again */
void fe9_overlay_composite(const std::shared_ptr<void>& cmds, uint8_t* rgba, unsigned w, unsigned h);
#endif

#ifdef __cplusplus
extern "C" {
#endif
void fe9_gamemenu_frame(int drawUi);    /* game thread, from fe9_mods_frame (input, sounds, draw) */
uint32_t fe9_gamemenu_pad_actions(void);   /* menu pad bits: up down left right confirm cancel */
void fe9_gamemenu_picker(int drawUi, const char* title, const char* const* items, int n, int sel, const char* note,
                         const char* help, const char* confirm);   /* a list in the menu's style (rewind) */
void fe9_gamemenu_select(const char* label);   /* the next frame selects the row with this label (a string literal) */
void fe9_gamemenu_opened(int how);      /* the menu is being opened (0 key/pad, 1 map menu entry) */
int fe9_gamemenu_classic(void);         /* 1: the Dear ImGui window (Advanced View) instead */
void fe9_gamemenu_set_classic(int on);
/* pad_dol.cpp PADRead (game thread): the controller as the game would read it; returns 1 when the
   menu (or the classic window / rewind window) takes it, then the game gets nothing */
int fe9_gamemenu_pad(void* status);
int fe9_gamemenu_blocking(void);        /* 1 while the menu is open or its closing press is still held */
void fe9_mods_settings_changed(void);   /* mods.cpp: re-apply mod / texture / turbo switches */
void fe9_input_reload_settings(void);   /* input.cpp: turbo factor / mode from settings.ini */
#ifdef __cplusplus
}
#endif

#endif
