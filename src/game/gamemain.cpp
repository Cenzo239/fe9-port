#include <dolphin/types.h>
#include <dolphin/os.h>

// Game entry state machine: script table and its callbacks.

struct ScriptContext {
    u8 pad[0x60];
    s32 state; // 0x60
    s32 x64;   // 0x64
};

struct Obj9C {
    u8 pad[3];
    u8 x9f_0 : 4;
    u8 x9f_4 : 1;
    u8 x9f_5 : 3;
};

struct GlobalState {
    u8 pad0[0x10];
    u8 x10;
    u8 pad11[0x52 - 0x11];
    s8 x52;
    s8 x53;
    u8 pad54[0x58 - 0x54];
    u64 x58;
    u64 x60;
    u8 pad68[0x9c - 0x68];
    Obj9C x9c;
    u8 padA0;
    u8 xa1;
};

struct Unit {
    u8 pad[0x64];
    u8 x64;
    u8 x65;
};

struct Unk803682F0 {
    s32 x0;
    Unit* x4;
};

extern "C" {
extern GlobalState lbl_80330708;
extern Unk803682F0 lbl_803682F0;
extern u32 lbl_803682A4;
extern u8 lbl_80367AEC;
extern u8 lbl_80367AEE;
extern u8 lbl_80367AF6;
extern u8 lbl_802F0308[];
extern u8 lbl_802F0350[];
extern u8 lbl_8028C8E0[];
s32 lbl_80367108;

void fn_800111FC();
s32 fn_801047D0();
void *fn_8000CAF0(void*, s32);
void fn_800C4664(s32);
void *fn_8005C84C(const char*);
void fn_800C2750();
void fn_8006826C(s32);
void fn_80066F64();
void fn_80067480();
void fn_8001B134(const char*);
void fn_800FC678();
void fn_800A6450();
void fn_801A2AC4();
void fn_8007C408();
void fn_8007C34C();
void fn_80200494();
void fn_800110B8();
void fn_8008CD9C();
void fn_8005AC88(void*);
void *fn_8003FCCC(const char*);
void fn_80147188(s32);
void fn_80146AF0();
void fn_801998B0(void*);
void fn_80199818(void*);
u64 fn_80006798();
void fn_800C4B8C();
void fn_800C50FC(const char*, s32);
void fn_801ED3D4();
void fn_80121414();
void fn_801E379C(Unit*);
void fn_8014D2B0(GlobalState*, u8);
void fn_8014D41C(GlobalState*);
void fn_801E2594(Unk803682F0*);
ScriptContext* fn_8000C0C0(void*);
void fn_8002D548();
void fn_8014D920();
u8 fn_8016947C();
void fn_80016C58();
void fn_8014CBD8(GlobalState*, f32, f32);
void fn_800187F0();
void fn_80016DE0();
void fn_8000C070(ScriptContext*, u8);
void fn_80014E78();
void fn_80015960();
void fn_80015CBC();
void fn_80015D54();
void fn_8001621C();
void fn_80016358();
void fn_8002D3A0();
void fn_8002D648();
void fn_8002D72C();
void fn_8005BCAC();
void fn_8005BCD0();
void fn_8009A584();
void fn_800A6AAC();
void fn_800A9088();
void fn_800C0AF4();
void fn_800C4384();
void fn_800C5EF8();
void fn_800DB110();
void fn_80117CCC();
void fn_80117D20();
void fn_8011AC78();
void fn_801214A4();
void fn_8014517C();
void fn_8014519C();
void fn_80169394();
void fn_80169414();
void fn_80169498();
void fn_80169804();
void fn_801C29E8();
void fn_801D3124();
void fn_801D322C();
void fn_801D3AE0();
void fn_801D3B14();
void fn_801D3B7C();
void fn_801F1D70();
void fn_801F2DB4();
void fn_801F52DC();
void fn_801F65C8();
void fn_801F661C();
void fn_801F8798();
void fn_801F87C4();
void fn_80005C8C();
void fn_80005D88();
void fn_80005DC8();
#if TARGET_PC /* used through a function pointer called as returning int (x86-64 extends nothing): a full-register result */
s32 fn_80005E2C();
#else
u8 fn_80005E2C();
#endif
#if TARGET_PC /* used through a function pointer called as returning int (x86-64 extends nothing): a full-register result */
s32 fn_80005E98();
#else
bool fn_80005E98();
#endif
void fn_80005EB4();
void fn_80005ED4();
void fn_80005F04();
void fn_800060F8();
void fn_80006118();
void fn_800061CC(ScriptContext*);
void fn_8005BCAC();
#if TARGET_PC
s32 fe9_restart_slot_loading(const void*);
void fe9_restart_slot_loaded(void);
s32 fe9_boot_skip_logos();
#endif
}

const char* lbl_802832E0[] = {"\x93\xfa\x96{\x8c\xea", "English", "German", "French", "Spanish", "Italian", "Dutch"};
const char* gRankNames[] = {"-", "C", "B", "A"};
const char* gOwnerNames[] = {"\x82\xc8\x82\xb5", "\x83v\x83\x8c\x83""C\x83\x84\x81[", "\x82""b\x82o"};

#if TARGET_PC
fe9_sw lbl_802832FC_sw[] __asm__(FE9_SYM_PFX "lbl_802832FC") = {
#else
void* lbl_802832FC[] = {
#endif
    (void*)0x00002003,
    (void*)"GameController",
    (void*)0x00002005,
    (void*)fn_80005DC8,
    (void*)0x54911001,
    (void*)0x00012010,
#if TARGET_PC /* also at a cold start: label 1 is past the health warning and the logos */
    (void*)fe9_boot_skip_logos,
#else
    (void*)fn_80005E2C,
#endif
    (void*)0x00012102,
    (void*)0x00000000,
    (void*)0x00001001,
    (void*)0x0000200F,
    (void*)fn_800C5EF8,
    (void*)0x0000100A,
    (void*)0x00011001,
    (void*)0x0000100A,
    (void*)0x0000200F,
    (void*)fn_80014E78,
    (void*)0x0000200F,
    (void*)fn_80005C8C,
    (void*)0x0000200F,
    (void*)fn_8014519C,
    (void*)0x00031001,
    (void*)0x0002100C,
    (void*)0x00003105,
    (void*)"TITLE",
    (void*)0x00300000,
    (void*)0x0000200F,
    (void*)fn_800A9088,
    (void*)0x0000100A,
    (void*)0x00002102,
    (void*)0x00000000,
    (void*)0x00001106,
    (void*)0x00002015,
    (void*)fn_8014517C,
    (void*)0x0000200F,
    (void*)fn_800061CC,
    (void*)0x00041001,
    (void*)0x00022102,
    (void*)0x0000010A,
    (void*)0x0000200F,
    (void*)fn_80005ED4,
    (void*)0x0000200F,
    (void*)fn_800DB110,
    (void*)0x0000100A,
    (void*)0x0000200F,
    (void*)fn_80005EB4,
    (void*)0x0000200F,
    (void*)fn_8005BCD0,
    (void*)0x0000200F,
    (void*)fn_800C4384,
    (void*)0x0003100C,
    (void*)0x00021001,
    (void*)0x001B1001,
    (void*)0x0000200F,
    (void*)fn_80005D88,
    (void*)0x00003105,
    (void*)"TITLE",
    (void*)0x00800000,
    (void*)0x0000201D,
    (void*)lbl_8028C8E0,
    (void*)0x00001106,
    (void*)0x0005100C,
    (void*)0x00051001,
    (void*)0x00003105,
    (void*)"FILEMENU",
    (void*)0x00200000,
    (void*)0x0000200F,
    (void*)fn_801D3B7C,
    (void*)0x00001106,
    (void*)0x00002015,
    (void*)fn_8014517C,
    (void*)0x0000200F,
    (void*)fn_800061CC,
    (void*)0x00061001,
    (void*)0x00003105,
    (void*)"FILEMENU",
    (void*)0x00200000,
    (void*)0x0000200F,
    (void*)fn_801D3AE0,
    (void*)0x00001106,
    (void*)0x0000200F,
    (void*)fn_800061CC,
    (void*)0x001E1001,
    (void*)0x00003105,
    (void*)"TrialMenu",
    (void*)0x00600000,
    (void*)0x0000200F,
    (void*)fn_801F661C,
    (void*)0x00001106,
    (void*)0x0000200F,
    (void*)fn_800061CC,
    (void*)0x00201001,
    (void*)0x00003105,
    (void*)"TrialMenu",
    (void*)0x00600000,
    (void*)0x0000200F,
    (void*)fn_801F65C8,
    (void*)0x00001106,
    (void*)0x0006100C,
    (void*)0x00211001,
    (void*)0x0000200F,
    (void*)fn_801C29E8,
    (void*)0x0006100C,
    (void*)0x00221001,
    (void*)0x0000200F,
    (void*)fn_801F1D70,
    (void*)0x0006100C,
    (void*)0x00231001,
    (void*)0x0000200F,
    (void*)fn_801F2DB4,
    (void*)0x0006100C,
    (void*)0x00251001,
    (void*)0x00003105,
    (void*)"JOYBOOT",
    (void*)0x00600000,
    (void*)0x0000200F,
    (void*)fn_801F52DC,
    (void*)0x00001106,
    (void*)0x0006100C,
    (void*)0x001F1001,
    (void*)0x0000200F,
    (void*)fn_80006118,
    (void*)0x001C1001,
    (void*)0x001D1001,
    (void*)0x0000200F,
    (void*)fn_80005F04,
    (void*)0x0000200F,
    (void*)fn_800061CC,
    (void*)0x001A1001,
    (void*)0x0000200F,
    (void*)fn_800060F8,
    (void*)0x000A100C,
    (void*)0x000A1001,
    (void*)0x0000200F,
    (void*)fn_801ED3D4,
    (void*)0x00182010,
    (void*)fn_801F87C4,
    (void*)0x0000200F,
    (void*)fn_8002D548,
    (void*)0x0000200F,
    (void*)fn_8014D920,
    (void*)0x0000200F,
    (void*)fn_801D3124,
    (void*)0x0000200F,
    (void*)fn_801214A4,
    (void*)0x0000210B,
    (void*)"Opening0",
    (void*)0x0000100A,
    (void*)0x000C1001,
    (void*)0x000D210A,
    (void*)"Opening1",
    (void*)0x000E2011,
    (void*)fn_801D3124,
    (void*)0x0000200F,
    (void*)fn_801D322C,
    (void*)0x002D100A,
    (void*)0x000E1001,
    (void*)0x0000200F,
    (void*)fn_80016358,
    (void*)0x0000200F,
    (void*)fn_80015CBC,
    (void*)0x0000200F,
    (void*)fn_80169804,
    (void*)0x001E100A,
    (void*)0x000D2010,
    (void*)fn_8016947C,
    (void*)0x0000210B,
    (void*)"Opening1",
    (void*)0x0000100A,
    (void*)0x000D1001,
    (void*)0x0000200F,
    (void*)fn_80169498,
    (void*)0x0010210A,
    (void*)"Opening2",
    (void*)0x000F1001,
    (void*)0x0000200F,
    (void*)fn_80015960,
    (void*)0x0000100A,
    (void*)0x0000200F,
    (void*)fn_80015D54,
    (void*)0x0000200F,
    (void*)fn_80015CBC,
    (void*)0x0000200F,
    (void*)fn_8011AC78,
    (void*)0x001E100A,
    (void*)0x0000200F,
    (void*)fn_800A6AAC,
    (void*)0x0000200F,
    (void*)fn_8009A584,
    (void*)0x0000210B,
    (void*)"Opening2",
    (void*)0x0000100A,
    (void*)0x00101001,
    (void*)0x0000200F,
    (void*)fn_8001621C,
    (void*)0x0000200F,
    (void*)fn_8005BCAC,
    (void*)0x0000200F,
    (void*)fn_8002D72C,
    (void*)0x0000100A,
    (void*)0x0000200F,
    (void*)fn_800061CC,
    (void*)0x00121001,
    (void*)0x00022102,
    (void*)0x000001F4,
    (void*)0x0000200F,
    (void*)fn_8002D548,
    (void*)0x0000200F,
    (void*)fn_8014D920,
    (void*)0x0000200F,
    (void*)fn_8002D648,
    (void*)0x0000100A,
    (void*)0x0000200F,
    (void*)fn_800061CC,
    (void*)0x00151001,
    (void*)0x0000200F,
    (void*)fn_80169414,
    (void*)0x00012102,
    (void*)0x00000000,
    (void*)0x0000100A,
    (void*)0x0000200F,
    (void*)fn_80169394,
    (void*)0x0000200F,
    (void*)fn_80169498,
    (void*)0x0000100A,
    (void*)0x000E100C,
    (void*)0x00161001,
    (void*)0x00022102,
    (void*)0x000001F4,
    (void*)0x0000200F,
    (void*)fn_80117D20,
    (void*)0x0000100A,
    (void*)0x0000200F,
    (void*)fn_80117CCC,
    (void*)0x0000200F,
    (void*)fn_80169498,
    (void*)0x0000100A,
    (void*)0x000F100C,
    (void*)0x00131001,
    (void*)0x000A2010,
    (void*)fn_80005E98,
    (void*)0x00003105,
    (void*)"FILEMENU",
    (void*)0x00200000,
    (void*)0x0000200F,
    (void*)fn_801D3B14,
    (void*)0x0000100A,
    (void*)0x00001106,
    (void*)0x000A100C,
    (void*)0x00141001,
    (void*)0x0000200F,
    (void*)fn_800C0AF4,
    (void*)0x00003105,
    (void*)"FILEMENU",
    (void*)0x00200000,
    (void*)0x0000200F,
    (void*)fn_801D3B14,
    (void*)0x0000100A,
    (void*)0x00001106,
    (void*)0x0000200F,
    (void*)fn_8002D548,
    (void*)0x0000200F,
    (void*)fn_8002D3A0,
    (void*)0x0010100C,
    (void*)0x00111001,
    (void*)0x0000200F,
    (void*)fn_8002D3A0,
    (void*)0x0010100C,
    (void*)0x00181001,
    (void*)0x0000200F,
    (void*)fn_801F8798,
    (void*)0x0003100C,
    (void*)0x00191001,
    (void*)0x0003100C,
    (void*)0x00000000,
};
#if TARGET_PC
/* host: the script words stay 32-bit (window addresses / GameCube text addresses) */
#define lbl_802832FC ((void**)lbl_802832FC_sw)
#endif


extern "C" {

void fn_80005C18() {
    fn_800111FC();
    lbl_80367108 = fn_801047D0();
}

s32 fn_80005C40() { return fn_801047D0(); }

void fn_80005C60() { fn_8000CAF0(lbl_802832FC, 3); }

void fn_80005C8C() {
    fn_800C4664(0x100000);
    fn_8005C84C("system.cmp");
    fn_800C4664(-0x100000);
    fn_800C2750();
    fn_8006826C(0x200);
    fn_80066F64();
    fn_80067480();
    fn_8001B134("FE8Data.bin");
    fn_800FC678();
    fn_800A6450();
    fn_801A2AC4();
    fn_8007C408();
    fn_8007C34C();
    fn_80200494();
    fn_8005BCAC();
    fn_800110B8();
    fn_8008CD9C();
    fn_8005AC88(lbl_802F0308);
    fn_8005AC88(lbl_802F0350);
    fn_8003FCCC("s/rect.bin");
    fn_8003FCCC("window/rectdesc.bin");
    fn_8003FCCC("mess/common.m");
    fn_80147188(0);
    lbl_80367AEC = 0x64;
    lbl_80367AEE = 0x64;
    lbl_80367AF6 = 0;
    fn_80146AF0();
    lbl_80330708.xa1 = 0x40;
}

void fn_80005D88() {
    Obj9C* o = &lbl_80330708.x9c;
    fn_801998B0(o);
    fn_80199818(o);
}

void fn_80005DC8() {
    lbl_80330708.x58 += fn_80006798();
    lbl_80330708.x60 += fn_80006798();
}

#if TARGET_PC /* used through a function pointer called as returning int (x86-64 extends nothing): a full-register result */
s32 fn_80005E2C() {
#else
u8 fn_80005E2C() {
#endif
    u8 ret;
    if (!(OSGetResetCode() >> 31)) {
        ret = 0;
    } else {
        u32 flags = lbl_803682A4;
        ret = 1;
        if (flags & 0x90000) {
            ret = !(OSGetResetCode() & 2);
        } else if (flags & 0x60000) {
            ret = !(OSGetResetCode() & 0x20);
        }
    }
    return ret;
}

#if TARGET_PC
char* getenv(const char*);
/* The start goes straight to loading the game data and the opening movie, by the way the game
   itself takes after its soft reset (docs/port/P3_BOOT.md section 10). fn_80005E2C keeps its
   answer: the title asks it too and plays the movie first only after a cold start.
   FE9_LOGOS=1: health warning, logos and progressive-scan prompt as on the console. */
s32 fe9_boot_skip_logos() {
    const char* e = getenv("FE9_LOGOS");
    if (fn_80005E2C()) return 1;
    if (e && *e == '1') return 0;
    lbl_803682A4 |= 0x30; /* what E_OpeningLogo leaves: video mode chosen (fn_800C79FC, fn_800C7414) */
    return 1;
}
#endif

#if TARGET_PC /* used through a function pointer called as returning int (x86-64 extends nothing): a full-register result */
s32 fn_80005E98() { return lbl_80330708.x10 == 0x1d; }
#else
bool fn_80005E98() { return lbl_80330708.x10 == 0x1d; }
#endif

void fn_80005EB4() { fn_800C4B8C(); }

void fn_80005ED4() { fn_800C50FC("BATTLE_FILE", 0xB00000); }

void fn_80005F04() {
    ScriptContext* c;
    Unit* u = lbl_803682F0.x4;
#if TARGET_PC /* mod "restart chapter" (port/dol-extra/restart.cpp) */
    fe9_restart_slot_loading(u);
#endif
    fn_801ED3D4();
    fn_80121414();
    fn_801E379C(u);
    switch (u->x65) {
    case 10:
        lbl_80330708.x9c.x9f_4 = 1;
        fn_8014D2B0(&lbl_80330708, u->x64);
        fn_8014D41C(&lbl_80330708);
    case 4:
        fn_801E2594(&lbl_803682F0);
        c = fn_8000C0C0(lbl_802832FC);
        c->state = 10;
        break;
    case 5:
    case 6:
    case 7:
        fn_8002D548();
        fn_8014D920();
        fn_801E379C(u);
        fn_801E2594(&lbl_803682F0);
        c = fn_8000C0C0(lbl_802832FC);
        c->state = 0x11;
        break;
    case 1:
        fn_8002D548();
        fn_8014D920();
        fn_801E379C(u);
        fn_801E2594(&lbl_803682F0);
        if (!fn_8016947C()) {
            fn_80016C58();
            c = fn_8000C0C0(lbl_802832FC);
        c->state = 0xe;
        } else {
            fn_8014CBD8(&lbl_80330708, lbl_80330708.x52, lbl_80330708.x53);
            fn_800187F0();
            c = fn_8000C0C0(lbl_802832FC);
        c->state = 0x15;
        }
        break;
    case 2:
        fn_8002D548();
        fn_8014D920();
        fn_801E379C(u);
        fn_801E2594(&lbl_803682F0);
        c = fn_8000C0C0(lbl_802832FC);
        c->state = 0x16;
        break;
    case 3:
        fn_801E2594(&lbl_803682F0);
        fn_801E379C(u);
        fn_80016DE0();
        c = fn_8000C0C0(lbl_802832FC);
        c->state = 10;
        break;
    case 8:
        c = fn_8000C0C0(lbl_802832FC);
        c->state = 0x12;
        break;
    }
#if TARGET_PC
    fe9_restart_slot_loaded();
#endif
}

void fn_800060F8() { fn_80016DE0(); }

void fn_80006118() {
    Unit* u = lbl_803682F0.x4;
    u->x64 = fn_8000C0C0(lbl_802832FC)->x64;
    u->x65 = 10;
}

void fn_80006160(s32 a) { fn_8000C0C0(lbl_802832FC)->x64 = a; }

void fn_80006198() {
    ScriptContext* c = fn_8000C0C0(lbl_802832FC);
    fn_8000C070(c, c->state);
}

void fn_800061CC(ScriptContext* c) { fn_8000C070(c, c->state); }

s32 fn_800061F4() { return fn_8000C0C0(lbl_802832FC)->state; }

void fn_80006220(s32 a) { fn_8000C0C0(lbl_802832FC)->state = a; }
}
