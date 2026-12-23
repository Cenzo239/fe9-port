/* fe9/calm.h: decoration keeps its normal tempo while the game is sped up (turbo and the scene
   speeds; port/dol-extra/gameplay.cpp, docs/port/MODS.md). Map cursor, hand pointer, pulsing
   selections, window borders, map props, standing models in lists. Model: the FE10 port's
   fe10/calm.h. At normal speed every function here gives exactly what the original gives.
   Only for what is drawn: never for a counter or a motion the game waits for. */
#ifndef FE9_CALM_H
#define FE9_CALM_H
#ifdef __cplusplus
extern "C" {
#endif
long long fe9_calm_time(void);      /* OSGetTime() for pulses */
unsigned fe9_calm_ticks(void);      /* OSGetTick() for pulses */
int fe9_calm_frames(void);          /* fn_800067B4(), the frame counter, for pulses */
int fe9_calm_one(void);             /* what a counter raised by 1 every frame moves on: 1 or 0 */
void fe9_calm_step(void* actor);    /* fn_80060060 for a decorative model */
void fe9_game_frame(void);          /* fn_80006754: once per step of the game, drawn or not */
#ifdef __cplusplus
}
#endif
#define CALM_TIME fe9_calm_time
#define CALM_TICKS fe9_calm_ticks
#define CALM_FRAMES fe9_calm_frames
#define CALM_ONE() fe9_calm_one()
#define CALM_SPEED(x) ((x) * fe9_calm_one())   /* what something moves on in one frame */
#define CALM_STEP fe9_calm_step
#endif
