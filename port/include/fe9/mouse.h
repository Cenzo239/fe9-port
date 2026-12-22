/* fe9/mouse.h: mouse pointing (port/dol-extra/mouse.cpp, docs/port/P7_APP.md "Mouse").
   Positions are normalised to the game picture: u, v in 0..1 (outside = off the picture). */
#ifndef FE9_MOUSE_H
#define FE9_MOUSE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* main thread (input.cpp SDL events) and FE9_PAD_CTL (pad_dol.cpp) */
void fe9_mouse_motion(float u, float v);
void fe9_mouse_button(int b, int down, float u, float v);   /* b: 1 left, 2 middle, 3 right */
void fe9_mouse_wheel(int d);                                /* d > 0: a notch up */

/* game thread (input.cpp fe9_input_pad, once per PADRead) */
void fe9_mouse_frame(void);
int fe9_mouse_left_held(void);   /* "Mouse Left" as the bindings see it (a click reaches the game here) */
int fe9_mouse_held(int b);       /* physical button state (middle, right) */
uint16_t fe9_mouse_pad(void);    /* d-pad presses of the mouse (wheel, edge clicks, gauntlet chase) */

/* the game-styled mod menu (gamemenu.cpp): events since the last call */
void fe9_mouse_take_menu(float* u, float* v, int* moved, int* lclick, float* cu, float* cv, int* rclick, int* wheel);

/* settings.ini input.mouse / input.mouse_hover */
int fe9_mouse_enabled(void);
int fe9_mouse_hover(void);
void fe9_mouse_set(int enabled, int hover);
int fe9_mouse_tile_uv(int x, int y, float* u, float* v);   /* tests: map cell (x, y) on the picture */

/* game hooks (#if TARGET_PC in the game sources) */
void fe9_mouse_map_drawn(const float* view);                                   /* fn_80049E24 */
int fe9_mouse_cursor(float cx, float cy, int margin, float* x, float* y);      /* fn_800F2174 */
void fe9_mouse_cursor_after(void);                                             /* fn_800F2174 end */
void fe9_mouse_pan(float x, float y);     /* camera keys: right / up on the picture, -1..1 */
int fe9_mouse_map_free(void);             /* 1 while the player moves the map cursor (not target choice) */
void fe9_mouse_select(const void* list);                                       /* fn_8002F0D0 */
int fe9_mouse_menu_local(int x, int y, float* lx, float* ly);                  /* fn_80024DE4 */
void fe9_mouse_menu_entry(int i, int x, int y, int rowH, int w, int hit);
void fe9_mouse_menu_miss(void);
void fe9_mouse_hand(int x, int y, const float* m);
/* screens with their own cursor: where the mouse points (0 nothing, 1 hover, 2 click; 2D space)
   and the step toward the entry under it (fe9_mouse_steer returns d-pad bits for the screen) */
int fe9_mouse_at(float* x, float* y);
unsigned fe9_mouse_steer(int cur, int hit, unsigned less, unsigned more);
void fe9_mouse_pick(int hit);
void fe9_mouse_unclick(void);                                   /* the click is the hook's own: no A */
int fe9_mouse_peek(float* x, float* y);                         /* a pending click (2) / the mouse (1), 2D */
void fe9_mouse_take(void);                                      /* the pending click is the screen's: no A */
void fe9_mouse_win_drawn(const void* obj, const float* m);      /* fn_8013F3D0: a window's matrix */
int fe9_mouse_at_win(const void* obj, float* lx, float* ly);    /* fe9_mouse_at in its coordinates */
int fe9_mouse_grid(float lx, float ly, float x0, float y0, float cw, float rh, int cols, int top, int vis, int count);
/* a screen's entries as drawn (rects: n x {x0, y0, x1, y1} in the space of the 2D matrix m, NULL =
   2D space; rect i is entry first + i, cur an entry number): fe9_mouse_pad steps the d-pad toward
   the entry under the mouse */
void fe9_mouse_targets(const void* owner, int first, int n, const float* rects, int cur, int active, const float* m);
void fe9_mouse_rows(const void* owner, int first, int n, int x0, int y0, int w, int rowH, int cur, int active);
void fe9_mouse_cells(const void* owner, int x0, int y0, int colW, int rowH, int cols, int top, int vis, int count, int cur, int active);
void fe9_mouse_emenu(const void* menu, int xoff, int w, int h, int lastDy, int active);
/* a 2D point through the current 2D model matrix (fn_80009E44) back into the window's local space */
int fe9_mouse_local(const float* m, float x, float y, float* lx, float* ly);                             /* fn_8008BF68, fn_801FF6B8 */

#ifdef __cplusplus
}
#endif
#endif
