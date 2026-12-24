/* End of the memory that the game accepts as a string argument of an event script command.
   GameCube: 24 MB of MEM1. On the PC a mod can raise the arena top (fe9_mod_arena_extra), and
   a script loaded above 24 MB (ending.cmb with the battle models) had its BGM, picture and fade
   commands refused: black and silent instead of the credits. Same value as FE9_MEM1_HI
   (port/include/fe9/host.h). */
#ifndef MEM1_END_H
#define MEM1_END_H
#if TARGET_PC
#define MEM1_END 0x83800000U
#else
#define MEM1_END 0x81800000U
#endif
#endif
