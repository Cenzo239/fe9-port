/* fe9/mods.h: the mod layer's C interface (docs/port/MODS.md). Model: the FE10 port's
   fe10/mods.h, input.h and gameplay hooks, reduced to one header.

   Settings live in <user dir>/settings.ini as flat "section.key = value" lines (app_mac.cpp).
   Every switch defaults to the original game's behaviour. */
#ifndef FE9_MODS_H
#define FE9_MODS_H

#ifdef __cplusplus
extern "C" {
#endif

/* app_mac.cpp: raw settings (NULL when unset) */
const char* fe9_setting(const char* key);
void fe9_setting_set(const char* key, const char* value);

/* mods.cpp: typed settings with defaults */
const char* fe9_setting_str(const char* key, const char* def);
int fe9_setting_int(const char* key, int def);
int fe9_setting_bool(const char* key, int def);   /* on/1/yes/true -> 1, off/0/no/false -> 0 */
float fe9_setting_float(const char* key, float def);
void fe9_mods_set_live(const char* key, const char* value);   /* + applied in the next frame */
int fe9_side_pattern_on(void);   /* graphics.side_pattern: the ornament beside talks in 16:9 */
const char* fe9_aspect(void);   /* mods.cpp: graphics.aspect, 16:9 unless the player chose another */
float fe9_wide_shift(void);   /* gx_aurora.cpp, 16:9: the x shift (2D space) of the element being made */
int fe9_wide(void);   /* gx_aurora.cpp: graphics.aspect = 16:9 is on (this frame) */

/* mods.cpp: overlay menu (F1) */
int fe9_mods_menu_open(void);
int fe9_mods_settings_open(void);   /* the menu without the mod builder window */
int fe9_mods_gamemenu_mouse(void);   /* the game-styled mod menu takes the mouse (mouse.cpp) */
void fe9_mods_menu_toggle(void);
void fe9_mods_flip_textures(void);
void fe9_mods_gfx_config(void* auroraConfig);      /* gx_aurora.cpp, before aurora_initialize */

/* os_dol.cpp: console clock factor (turbo, scene tempo) */
void fe9_os_set_turbo(float factor);
float fe9_os_turbo(void);

/* input.cpp */
int fe9_input_turbo(void);                  /* 1 while turbo is on */
void fe9_input_turbo_key(void);             /* test aid (FE9_PAD_CTL "turbo"): switch it */
void fe9_input_set_movie(int on);           /* game thread: a movie runs, turbo waits */
void fe9_input_set_scene_speed(float f);    /* game thread: tempo factor of the current scene */
void fe9_input_menu(void);                  /* ImGui page "Controls" */
void fe9_input_speed_menu(void);            /* ImGui rows: turbo factor / mode */
void fe9_input_save_fullscreen(void);       /* game thread: F11 to settings.ini */

/* rewind.cpp (the overlay is in mods.cpp) */
void fe9_rewind_frame(void);
void fe9_rewind_cursor(void);
int fe9_rewind_enabled(void);
int fe9_rewind_gameover(void);   /* the map found gf_gameover: 1 = caught, flag to be cleared */
int fe9_rewind_ready(void);
int fe9_rewind_count(void);
int fe9_rewind_uses_left(void);
void fe9_rewind_label(int i, char* buf, int n);
int fe9_rewind_is_start(int i);   /* point i is the start of a turn, not an action */
void fe9_rewind_request(int i);
int fe9_rewind_back(int n);
const char* fe9_last_action(void);         /* "start", "Ike defeated Soldier", "" = not known */
void fe9_last_action_set(const char* what);
void fe9_rewind_reset(void);   /* the chapter starts again: no points, all uses */

/* restart.cpp (the list is in mods.cpp) */
void fe9_restart_frame(void);
int fe9_tutorial_demo(void);              /* a tutorial demonstration runs */
int fe9_restart_cursor(void);              /* free cursor: 1 = no input, the map is being left */
int fe9_restart_ready(void);
int fe9_restart_options(int* out);         /* up to 3 image numbers; returns how many */
const char* fe9_restart_label(int k);
int fe9_restart_request(int k);
int fe9_restart_cmd(const char* s);
int fe9_restart_from_slot(const void* slot, unsigned size);   /* a suspend slot (checkpoints.cpp) */
int fe9_restart_pending(void);             /* the map is being left */
int fe9_restart_title_ready(void);         /* title screen or the file menu's main list */
int fe9_restart_title_slot(const void* slot, unsigned size);   /* load it from there */
int fe9_restart_buttons(void);             /* pressed for the player while a checkpoint loads */
int fe9_restart_anywhere(void);            /* a chapter is running (map, base, preparations) */
void fe9_mods_menu_close(void);            /* mods.cpp */

/* checkpoints.cpp (C++ side: fe9/checkpoints.h; the windows are in checkpointmenu.cpp) */
int fe9_checkpoints_enabled(void);
int fe9_checkpoint_can_load(void);         /* anywhere in a chapter, on the title screen and in the file menu */
int fe9_checkpoint_ready(void);            /* free cursor of the player phase: save and load are possible */
int fe9_checkpoint_capturing(void);        /* fn_801E047C: no card write */
void fe9_checkpoint_frame(void);
void fe9_checkpoint_cursor(void);
void fe9_checkpoint_loaded(void);
int fe9_checkpoint_cmd(const char* s);     /* FE9_PAD_CTL "checkpoint save" / "checkpoint load N" */
#ifdef __cplusplus
__attribute__((weak)) void fe9_mods_checkpoint_list(void);     /* checkpointmenu.cpp (Aurora build): open the list */
__attribute__((weak)) int fe9_mods_checkpoint_list_open(void);
#endif
#ifdef __cplusplus
__attribute__((weak)) void fe9_mods_restart_list(int gameOver);   /* mods.cpp (Aurora build): open the list */
__attribute__((weak)) int fe9_mods_restart_list_open(void);
#endif
void fe9_mods_danger_key(void);             /* mods.cpp: danger-zone key pressed (input thread) */
void fe9_mods_rewind_key(void);             /* mods.cpp: rewind action pressed (input thread) */

/* gameplay.cpp (game hooks; each returns the original behaviour when its switch is off) */
float fe9_gameplay_frame(void);             /* game thread, every frame: scene tempo factor */

#ifdef __cplusplus
}
#endif
#endif
