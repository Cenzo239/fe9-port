#include <dolphin/types.h>

struct Console {
    char** lines; s16 width; s16 numLines; s16 x; s16 y; s16 w; s16 h; s16 x10; s16 lineHeight; s16 visibleLines;
    bool scrolling; bool x17; bool visible; u8 pad[0x13]; s32 x2c; s32 x30; s16 x34; s16 x36; s16 curLine; s16 topLine; s16 x3c; u8 pad2[2];
};
static Console* sConsole;
extern "C" void* MemAlloc(s32 size, const char* name, s32 flags);

extern "C" {
void ConsoleSetVisible(bool v) { sConsole->visible = v; }
void ConsoleReset(void) { sConsole->x10 = sConsole->h - 16; sConsole->visible = false; }
int ConsolePrintf(const char* fmt, ...) { return 0; }
void ConsolePrintVec4(const f32* v) { ConsolePrintf("%f  %f  %f  %f\n", v[0], v[1], v[2], v[3]); }
void ConsolePrintVec3(const f32* v) { ConsolePrintf("%f  %f  %f\n", v[0], v[1], v[2]); }
void ConsoleInput(u16 b, s8 stick) {
    if (b & 0x10) sConsole->visible = !sConsole->visible;
    if (sConsole->scrolling) {
        sConsole->x10 -= stick / 8;
        if (sConsole->x10 < 16) sConsole->x10 = 16;
        if (sConsole->x10 > sConsole->h - 16) sConsole->x10 = sConsole->h - 16;
    }
    if (b & 0xf) {
        if (sConsole->scrolling) {
            s32 a = sConsole->topLine - sConsole->visibleLines;
            s32 d = sConsole->curLine - sConsole->numLines;
            if (a < 0) a = 0;
            if (b & 8) { if (a > 0 && a > d) sConsole->topLine--; }
            if (b & 4) { sConsole->topLine++; if (sConsole->topLine == sConsole->curLine) sConsole->scrolling = false; }
            if (b & 1) { int i; for (i = 0; i < 8; i++) { if (a > 0 && a > d) sConsole->topLine--; } }
            if (b & 2) { int i; for (i = 0; i < 8; i++) { sConsole->topLine++; if (sConsole->topLine == sConsole->curLine) sConsole->scrolling = false; } }
        } else if (b & 8) {
            sConsole->scrolling = true;
            sConsole->topLine = sConsole->curLine - 1;
        }
    }
}
void ConsoleDraw(void) {}
void ConsoleClear(void) {
    int i;
    for (i = 0; i < sConsole->numLines; i++) sConsole->lines[i][0] = 0;
    sConsole->x2c = 0; sConsole->x30 = 0;
}
void ConsoleSetWindow(s16 x, s16 y, s16 w, s16 h, s16 lh) {
    if (x >= 0) sConsole->x = x;
    if (y >= 0) sConsole->y = y;
    if (w >= 0) sConsole->w = w;
    if (h >= 0) sConsole->h = h;
    if (lh >= 0) sConsole->lineHeight = lh;
    if (sConsole->x + sConsole->w > 640) sConsole->w = 639 - sConsole->x;
    sConsole->visibleLines = h / lh;
}
static inline void ConsoleInitLines(Console* p) {
    int i;
    for (i = 0; i < p->numLines; i++) {
        p->lines[i] = p->lines[0] + p->width * i;
        p->lines[i][0] = 0;
    }
}
void ConsoleInit(int width, int numLines) {
    Console* p;
    int ptrs;
    if (!width) width = 0x34;
    if (!numLines) numLines = 0x200;
    p = (Console*)MemAlloc(sizeof(Console), "", 0);
    sConsole = p;
    p->width = (width + 8) & 0xFC;
    p->numLines = numLines;
    p->x34 = 8;
    p->x36 = 0;
    p->scrolling = false;
    p->x17 = false;
    p->visible = true;
    p->x3c = 0;
    ptrs = p->numLines * 4;
    p->lines = (char**)MemAlloc(ptrs + p->width * p->numLines, "", 0);
    p->lines[0] = (char*)p->lines + ptrs;
    ConsoleInitLines(p);
    ConsoleSetWindow(0, 16, 608, 416, 16);
    p->x10 = p->h - 0x41;
}
}
