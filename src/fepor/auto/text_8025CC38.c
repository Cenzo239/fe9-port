// Segment 0x8025cc38-0x8025d9a4 of fepor unit text_8025CC38 (tools/carve.py).
// Segment 0x8025cc38-0x8025ec10 of fepor unit text_80256000 (tools/carve.py).
/* Functions from 0x8022CD68 to 0x80267A7C, found by decomp-toolkit. */
#include "common.h"
typedef struct SoundBucketNode { struct SoundBucketNode *next, *prev; u8 flags, index; u16 pad; } SoundBucketNode;
static inline void SoundBucket_Unlink(SoundBucketNode *node, s32 offset) {
extern u8 lbl_8034C964[];
SoundBucketNode *next = node->next;
SoundBucketNode *prev;
if(next) next->prev=node->prev;
prev=node->prev;
if(prev) prev->next=node->next;
else *(SoundBucketNode **)(lbl_8034C964+node->index*12+offset)=node->next;
}
extern u64 lbl_8029F3D0[4];
extern u32 lbl_8029F3F0[4];
extern u8 lbl_8034D034[];
extern f32 lbl_802A4590[512];
extern u32 lbl_803596F0[8];
extern u32 lbl_8029F400[8];
extern u32 lbl_8029F420[4];
extern u8 lbl_8034CBB4[];

typedef struct AudioGroupSlot { void *node; s32 id; void *data; } AudioGroupSlot;
typedef struct AudioGroupState { u8 pad[8]; s16 count; u16 padA; AudioGroupSlot slots[128]; } AudioGroupState;
typedef struct SynthMessageSlots { u8 pad[0xAC]; u32 slots[32]; } SynthMessageSlots;
typedef struct SynthMessageQueue { u8 pad[0x444]; u32 slots[4]; } SynthMessageQueue;
typedef struct SynthMsgSlot { u8 pad[0x444]; u32 value; } SynthMsgSlot;
typedef struct SampleKey { s32 data; u16 id; u16 type; u16 ref; u16 pad; } SampleKey;
typedef struct SoundKeyEntry { u16 id; s8 key; u8 pan; s16 volume; u16 pad; } SoundKeyEntry;
/* 10-byte bank table entry looked up by fn_802509D8 / used by fn_8024A34C. */
typedef struct SoundEntry {
    u16 id;
    u16 progId;
    u8 group;
    u8 channel;
    u8 volume;
    u8 pan;
    u8 key;
    u8 flags;
} SoundEntry;
typedef struct AudioTableRange { u16 count; u16 start; } AudioTableRange;
typedef struct AudioTableEntry { s32 data; u16 id; u16 ref; } AudioTableEntry;
typedef struct SynthVmState { u8 pad[0xAC]; s32 regs[16]; } SynthVmState;
typedef struct SynthInsn {
    u32 flagA : 8;
    u32 storeReg : 8;
    u32 storeMode : 8;
    u32 pad0 : 8;
    union {
        struct { u32 pad1 : 8; s32 imm : 16; u32 regA : 8; } f;
        struct { u32 pad1 : 8; u32 regB : 8; u32 modeB : 8; u32 regA : 8; } b;
    } u;
} SynthInsn;
static inline u8 *FindAudioResource(void *data, u16 id, u32 offset) {
    u8 *node;
    if (data == NULL) return NULL;
    node = (u8 *)data + *(u32 *)((u8 *)data + offset);
    while (*(u32 *)node != 0xFFFFFFFF) {
        if (*(u16 *)(node + 4) == id) return node;
        node += *(u32 *)node;
    }
    return NULL;
}
typedef struct SynthStateLink { u8 pad[0xEC]; s32 next; u8 padF0[0x458 - 0xF0]; } SynthStateLink;
typedef s32 Fn80256FF0Arg;
typedef struct ThpDecodeState { f32 tables[3][64]; u8 pad[0x398]; u16 count; u16 pad69A; u8 *cursor; u32 pad6A0; u32 bits; } ThpDecodeState;
static inline u32 ThpReadByte(void) {
extern ThpDecodeState *__THPInfo;
u8 *p=__THPInfo->cursor;
__THPInfo->cursor=p+1;
return *p;
}
static inline u16 ThpReadWord(void) {
extern ThpDecodeState *__THPInfo;
u8 **cursor=&__THPInfo->cursor;
u8 *p=*cursor;
u16 value=(p[0]<<8)|p[1];
*cursor=p+2;
return value;
}
static inline u8 SynthAllocateStream(void) {
extern u8 lbl_8035A6D0[];
u8 i;
for(i=0;i<lbl_8035A6D0[0];i++){
if(lbl_8035A6D0[i*0x2c+8]==0){
u8 *p=lbl_8035A6D0+i*0x2c;
p[8]=1;*(u32*)(p+12)=0;return i;
}
}
return 255;
}
typedef struct SynthFreeNode { u8 prev, next; u16 active; } SynthFreeNode;

/* Sound ARAM DMA slot: ARQRequest plus user completion (MusyX owner 0x2A). */
typedef struct SoundAramDmaSlot {
    s32 next;
    s32 owner;
    s32 type;
    s32 priority;
    s32 mramAddr;
    s32 aramAddr;
    s32 length;
    void *callback;
    s32 userCb;
    s32 userArg;
} SoundAramDmaSlot;
typedef struct SoundAramDmaQueue {
    SoundAramDmaSlot slots[16];
    volatile u8 next;
    volatile u8 count;
} SoundAramDmaQueue;

extern u16 __OSCurrHeap;
extern char lbl_80282AE8[];
extern u8 lbl_80368978;
extern u8 lbl_803689B0;
extern u8 lbl_8034C110[]; char lbl_80282B20[];
extern u8 lbl_8034C110[];
extern f64 lbl_8036C368;
extern u16 Ecb_8033E188[192];u16 *D_80256B30;
extern s32 initialized;
extern f32 lbl_8036C374;
extern s32 lbl_80368A28;
extern s32 lbl_80368A2C;
extern s32 lbl_80368A30;
extern s32 lbl_80368A34;
extern u32* lbl_80368A38;
extern void (*lbl_80368B34)(s16);
extern f32 lbl_8034C324[];
extern s32 D_80368AD0;
extern s32 lbl_80368B0C;
extern void (*__atexit_funcs[])(void);
extern s32 __atexit_curr_func;
extern void (*__console_exit)(void);
extern s32 __aborting;
extern void (*__stdio_exit)(void);
extern void (**_dtors)(void);
extern void _ExitProcess(void);
extern s16 lbl_802A1E90[];
extern u8 lbl_80368AAE;
extern u8 lbl_80368AAD;
extern u16 lbl_8035BF18[];
extern u32 lbl_8035C918[];

u32 fn_8026367C(void);
u16 fn_8025FC64(u8 arg0, u8 arg1, u8 arg2);
s32 __cvt_fp2unsigned(f32 arg0);
void fn_80261934(u8 arg0, void *arg1, s32 arg2);
void fn_8026146C(s32 *);
void fn_8025FFC8(void *arg0, u8 arg1, s32 arg2, u8 arg3, u32 arg4, u8 arg5);
s32 fn_80255FB0(u32);
extern void func_80013934(s32 arg0);
extern s32 lbl_803689A8;
extern u8 lbl_803548B8[1536];
extern u16 lbl_80368A08;
extern u16 lbl_8035A510[];
extern u16 lbl_8035D118[256];
extern u16 lbl_80361A98[4288];
extern f32 lbl_802831BC[];
extern f64 lbl_8036C348;
extern u16 lbl_803670C0;
extern u32 lbl_803670C8;
extern u32 lbl_800000F8;

#include "musyx/select_source.h"

typedef struct StreamQueueNode StreamQueueNode;
struct StreamQueueNode { StreamQueueNode *next, *prev; u32 time; };
typedef struct StreamTempo { u32 *start, *cursor; u32 value; u32 timing[4]; StreamQueueNode *head; u32 buffers[4]; u8 active, pad31; u16 scale, count; } StreamTempo;
static inline void StreamQueueInsert(StreamQueueNode **head, StreamQueueNode *node) {
StreamQueueNode *prev=0,*cur=*head;
while(cur){if(cur->time>node->time){node->next=cur;node->prev=prev;if(prev)prev->next=node;else *head=node;cur->prev=node;return;}prev=cur;cur=cur->next;}
node->prev=prev;if(prev)prev->next=node;else *head=node;node->next=0;
}
typedef struct StreamMsg {
    u32 unk0;   /* 0x0 */
    u32 unk4;   /* 0x4 */
    u32 unk8;   /* 0x8 */
    void *unkC; /* 0xC */
    void *unk10; /* 0x10 */
    u8 unk14;   /* 0x14 */
    u8 unk15;   /* 0x15 */
    u8 pad16[2];
} StreamMsg; /* 0x18 */

typedef struct StreamSeqEvent {
    u32 unk0; /* 0x0 */
    u8 pad4[4];
    u16 unk8; /* 0x8 */
    u16 unkA; /* 0xA */
} StreamSeqEvent; /* 0xC */

typedef struct StreamSeqChan {
    u32 unk0; /* 0x0 */
    StreamSeqEvent *unk4; /* 0x4 */
} StreamSeqChan; /* 0x8 */

typedef struct StreamChannel {
    u32 unk0; /* 0x0 */
    u32 unk4; /* 0x4 */
    u8 *unk8; /* 0x8 */
    u8 padC[0xC];
    u32 unk18; /* 0x18 */
    u8 pad1C[8];
    u32 unk24; /* 0x24 */
    u8 pad28[4];
} StreamChannel; /* 0x2C */

typedef struct StreamVoice {
    u8 unk0;
    u8 pad1[0x37];
} StreamVoice;

typedef struct StreamState {
    u8 pad0[0x124];
    StreamSeqChan seqChans[72]; /* 0x124 */
    StreamChannel channels[67]; /* 0x364 */
    u8 padEE8[0x1C];
    StreamMsg msgs[64]; /* 0xF04 */
    u8 *voices; /* 0x1504 */
    u8 pad1508[0x36];
    u8 unk153E; /* 0x153E */
    StreamVoice voiceFlags[1];
} StreamState;

extern StreamState *lbl_80368968;

typedef struct Voice {
    u8 pad0[0x110];
    u64 flags;
    u8 pad118[0x5C];
    s32 unk174;
    s32 unk178;
    s32 unk17C;
    s32 unk180;
    s32 unk184;
    s32 unk188;
    u32 unk18C;
    u32 unk190;
} Voice;

typedef struct VidList {
    struct VidList *next; /* 0x0 */
    struct VidList *prev; /* 0x4 */
    u32 vid;              /* 0x8 */
    u32 root;             /* 0xC */
} VidList;

extern u32 lbl_80368A48;

 u32 GetNewVid(void);


typedef struct GroupData {
    u8 pad0[4];
    u16 id;     /* 0x04 */
    u16 type;   /* 0x06 */
    u8 pad8[0x1C - 0x8];
    u32 unk1C;  /* 0x1C */
    u32 unk20;  /* 0x20 */
    u32 unk24;  /* 0x24 */
} GroupData;

typedef struct GroupEntry {
    GroupData *data; /* 0x0 */
    u32 unk4;        /* 0x4 */
    u32 base;        /* 0x8 */
} GroupEntry;

typedef struct GroupNode {
    struct GroupNode *next; /* 0x0 */
    u32 unk4;               /* 0x4 */
    s16 count;              /* 0x8 */
    GroupEntry entries[1];  /* 0xC */
} GroupNode;

typedef struct GroupItem {
    u16 id;
    u8 pad2[0x52];
} GroupItem;

typedef struct SynthVoice {
    struct SynthVoice *next; /* 0x000 */
    struct SynthVoice *prev; /* 0x004 */
    u8 state;                /* 0x008 */
    u8 id;                   /* 0x009 */
    u16 unkA;                /* 0x00A */
    u32 vid;                 /* 0x00C */
    u8 pad10[0xF4 - 0x10];
    u32 unkF4;               /* 0x0F4 */
    struct VidList *unkF8;   /* 0x0F8 */
    struct VidList *unkFC;   /* 0x0FC */
    u8 pad100[0x11C - 0x100];
    s32 unk11C;              /* 0x11C */
    s32 unk120;              /* 0x120 */
    u8 pad124[0xE64 - 0x124];
    VidList *lists[2];
    VidList *listE6C;
    u8 padE70[0xEF0 - 0xE70];
    s32 unkEF0;              /* 0xEF0 */
    s32 unkEF4;              /* 0xEF4 */
    u16 unkEF8;              /* 0xEF8 */
    u8 unkEFA;               /* 0xEFA */
    u8 padEFB[0x1508 - 0xEFB];
    struct {
        u8 pad0[0x32];
        u16 unk32;
        u8 pad34[4];
    } unk1508[16];           /* 0x1508 */
} SynthVoice;

typedef struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} __va_list;
typedef __va_list va_list[1];

typedef struct {
    char *buffer;
    s32 length;
    s32 position;
} __OutStr;

s32 __pformatter(s32 (*)(void *, const char *, u32), void *, const char *, va_list);
s32 __StringWrite(void *, const char *, u32);

// The structure being used in functions in this file - assumed based on offset 0xF4
typedef struct {
    u8 unkF4;  // This is likely the member accessed in function with 0xF4 offset 
} SStructType;

extern s32 _fseek(s32, s32, s32);

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

extern f64 lbl_8036C148;

#pragma use_lmw_stmw on
#pragma global_optimizer off
#pragma inline_depth(0)

#pragma inline_depth(8)
#pragma global_optimizer reset
#pragma use_lmw_stmw reset

#pragma push
#pragma global_optimizer on

#pragma pop

#pragma opt_strength_reduction off
#pragma use_lmw_stmw on

#pragma use_lmw_stmw off
#pragma opt_strength_reduction on

#pragma global_optimizer off
#pragma scheduling off

#pragma scheduling reset
#pragma global_optimizer reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma optimization_level 3

#pragma optimization_level reset

static inline u32 SynthFindVoice(u32 arg0) {
    extern SynthVoice *lbl_80368970;
    extern SynthVoice *lbl_80368974;
    SynthVoice *p;
    for (p = lbl_80368974; p != NULL; p = p->next) {
        if (p->vid == (arg0 & 0x7FFFFFFF)) {
            return p->id | (arg0 & 0x80000000);
        }
    }
    for (p = lbl_80368970; p != NULL; p = p->next) {
        if (p->vid == (arg0 & 0x7FFFFFFF)) {
            return p->id | (arg0 & 0x80000000);
        }
    }
    return -1;
}

#pragma global_optimizer on

/* Key off a synth voice by vid: demote active to keyed list, or clear deferred key-off flag. */

#pragma dont_inline on
#pragma opt_common_subs off

#pragma opt_common_subs reset
#pragma dont_inline reset

#pragma dont_inline on

#pragma dont_inline reset

#pragma opt_strength_reduction off

#pragma opt_common_subs reset
#pragma opt_loop_invariants reset
#pragma opt_strength_reduction reset

#pragma opt_strength_reduction off
#pragma global_optimizer off

#pragma global_optimizer reset
#pragma opt_strength_reduction reset

#pragma global_optimizer off

#pragma global_optimizer reset

s32 fn_802488C8(u16, u8, u8, s32, u8, s32, s32, u8, s32, s32, s32, s32, s32, s32, s32, s32);
/* Look up a sound by id and start it; 0xFF key/vol/pan use the SoundEntry defaults. */

/* Walk a sound handle's voice chain and set a u8 synth control on each matching voice. */

/* Apply a 16-bit MIDI CC (ctrl) to all voices under handle; returns whether any were updated. */

void fn_80255054(void *arg0);

void fn_80256FF0(Fn80256FF0Arg arg0);

/* Map distance into synth vol param 0x1F (inverted 80..16000 -> 16383..0) and enable flag 0x4F. */

#pragma global_optimizer off
#pragma optimization_level 2

#pragma optimization_level 2

#pragma optimization_level reset

#pragma optimization_level reset
#pragma global_optimizer on

#pragma optimization_level 3

#pragma optimization_level reset
/* Find the index of an active sound slot with the given instance id, or -1. */

#pragma global_optimizer off

#pragma global_optimizer on

#pragma global_optimizer off

#pragma global_optimizer off

#pragma global_optimizer off

#pragma global_optimizer on

#pragma global_optimizer on

#pragma global_optimizer on

#pragma dont_inline reset

/* Insert or bump-ref a sample key in the sorted table; returns 1 if a new entry was added. */

/* Insert or ref an audio-wave key by id into the sorted table; returns 1 if newly inserted. */

#pragma optimization_level 3
#pragma opt_strength_reduction off

#pragma opt_strength_reduction reset
#pragma optimization_level reset

#pragma opt_strength_reduction off

#pragma opt_strength_reduction off
/* Decrement audio table ref for id; remove the entry when the last ref drops. */

#pragma opt_strength_reduction on

/* Look up an audio group entry by id across lbl_803542B8 and fill out. */

#pragma opt_strength_reduction off

#pragma scheduling on

#pragma scheduling reset

/* Synth seq cmd: set or add voice volume (0..0x7F), store fine byte, apply if active. */

#pragma dont_inline on

#pragma dont_inline reset

#pragma global_optimizer off

#pragma global_optimizer reset

/* Build ADSR envelope from packed channel params and apply it to the synth voice. */

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma optimization_level 4
#pragma global_optimizer on
#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset
#pragma global_optimizer reset
#pragma optimization_level reset

#pragma global_optimizer on

#pragma optimization_level 3
#pragma global_optimizer off
#pragma use_lmw_stmw off

#pragma global_optimizer reset
#pragma use_lmw_stmw reset
#pragma optimization_level reset
#pragma optimization_level 3
#pragma global_optimizer off
#pragma use_lmw_stmw off

#pragma use_lmw_stmw reset
#pragma global_optimizer reset
#pragma optimization_level reset

#pragma opt_common_subs off

#pragma opt_common_subs reset
extern void (*lbl_803689AC)(u32,u32);
#pragma opt_strength_reduction off

#pragma opt_strength_reduction on

void fn_8025539C(void *arg0);

/* Set synth voice run-state; unlink from idle when leaving 0, clear schedule when entering 2. */

#pragma opt_peephole off

#pragma opt_peephole reset

int fn_80256000(u32 arg0);
#pragma global_optimizer off
void fn_80256054(void *arg0, u8 arg1);


s32 fn_802562A0(u8 arg0, u8 arg1, s32 arg2, u8 arg3);


s32 fn_80256628(u8 a,u8 b,s32 c,u8 d);
#pragma global_optimizer on
s32 fn_80256738(u8 arg0, u8 arg1, s32 arg2, u8 arg3, s32 *out);
#pragma dont_inline on
#pragma global_optimizer off
void fn_802567B0(void *arg0);
#pragma global_optimizer reset
#pragma dont_inline reset
void fn_80256974(void);


s32 fn_80256C14(u8 arg0);


void fn_80256DD8(int arg0);


void fn_80256FF0(Fn80256FF0Arg arg0);
#pragma optimization_level 3
s32 fn_80257224(u32 arg0);
#pragma optimization_level reset
void fn_802572E8(u16 *arg0);


void fn_80257444(u16 *arg0);


s32 fn_802575A0(void *arg0);


void fn_80257614(void *arg0);


void fn_80257668(void *arg0);


void fn_802576DC(void);


s32 fn_8025785C(u8 arg0, s32 arg1);


s32 fn_80257820(u16 arg0);


u32 fn_80257940(s32 arg0);


/* Set volume and per-step delta for the voice's current ADSR phase; return 1 when finished. */
s32 fn_80257998(u8 *env);


s32 fn_80257C04(void *arg0);


s32 fn_80257C2C(u8 *arg0, u32 arg1);


s32 fn_80257D7C(u8 *arg0);


s32 fn_80257EE4(u8 *env, s16 *outVol, s16 *outDelta);


s32 fn_8025807C(s32 arg0, s32 arg1, s32 arg2);


void fn_80258100(void);
#pragma global_optimizer off
#pragma inline_depth(0)
/* Free any prior stream for callId, allocate a slot, init it, and return id|serial or -1. */
int fn_802581BC(u32 callIdIn);
#pragma optimization_level 3
int fn_80258488(u32 arg0);
#pragma optimization_level reset
void fn_80258530(void *arg0, u32 arg1);
#pragma inline_depth(8)
#pragma global_optimizer reset
void fn_80258888(void);


void fn_80258A98(s32 arg0, s32 arg1);


void *fn_80258AD8(void);


/* Bind or unbind an audio resource id by type (table/bank/sample/wave/group). */
void fn_80258AE8(s32 id, void *data, u8 type, u32 remove);


void fn_80258D74(s32, s32);


/* Find groupId in groupData and register its sample/macro/curve/keymap/layer id lists. */
s32 fn_80258D94(void *groupData, u16 groupId, s32 translate, s32 sampleDir, s32 poolData);
#pragma opt_strength_reduction off
s32 fn_802590E0(void);
#pragma opt_strength_reduction reset
s32 fn_80259430(u16 gid,u16 sid,s32 arg2,s32 *arg3,s32 unlocked,u8 arg5);


s32 fn_80259584(u16 gid, u16 sid, s32 arg2, s32 arg3, s32 arg4);


/* Allocate and initialize sound voice slots and studio mix buffers. */
s32 fn_802596A8(u8 voiceCount, u8 studioCount, s32 flag);


void fn_80259A5C(void);


void fn_80259A94(s32 arg0,s32 arg1,s32 arg2);


s32 fn_80259BE4(s16 *related, u16 *dir, u16 *current, u16 target, u16 *flags, u16 flagBit);


void fn_80259CD8(u16 *arg0, u16 *arg1, s16 arg2);


void fn_80259D20(void *arg0);


void fn_80259D94(s32 *arg0, s16 *arg1, s32 *arg2);


void fn_80259E40(void *arg0, void *arg1);


void fn_8025A14C(void **arr, s32 lo, s32 hi);
#pragma use_lmw_stmw on
void fn_8025A3A4(void *arg0, u32 arg1);


s32 fn_8025C99C(void *arg0, s32 arg1);
#pragma use_lmw_stmw reset
void fn_8025C9E0(void *arg0, u8 arg1);


void fn_8025CA80(void *arg0);


void fn_8025CAE0(void);


f64 fn_802387A8(f64, f64);
#pragma fp_contract off
#if TARGET_PC
/* salCalcVolume: the draft below (86 % match) gives negative bus volumes for panned voices
   (music); host version after the MusyX 2.0 runtime (hw_volconv.c); PoR's tables:
   lbl_802A1BD8 = musyx_vol_tab (table 0, pan_tab follows it), lbl_8029FF7C = dspDLSVolTab */
static f32 fe9_pan_tab_[4] = {0.0f, 0.7079f, 1.0f, 1.0f};
static f32 fe9_pan_tab_dpl2_[4] = {0.575f, 0.7079f, 1.0f, 1.0f};
typedef struct { u32 pan_i, pan_im, span_i, span_im, rpan_i, rpan_im; f32 pan_f, pan_fm, span_f, span_fm, rpan_f, rpan_fm; } Fe9PanInfo_;
static f32 fe9_fmod1_(f32 x) { return x - (f32)(s32)x; }
static void fe9_calc_bus_(f32 *vt, f32 *vl, f32 *vr, f32 *vs, f32 vol, Fe9PanInfo_ *pi) {
    u32 i = (u32)(vol * 127.0f);
    f32 v = vol * 127.0f - (f32)i, f;
    if (i > 127) { i = 127; v = 1.0f; }
    f = (1.0f - v) * vt[i] + v * vt[i + 1];
    *vs = f * ((1.0f - pi->span_f) * fe9_pan_tab_[pi->span_i] + pi->span_f * fe9_pan_tab_[pi->span_i + 1]) * 0.7079f;
    f = f * ((1.0f - pi->span_fm) * fe9_pan_tab_[pi->span_im] + pi->span_fm * fe9_pan_tab_[pi->span_im + 1]);
    *vr = f * ((1.0f - pi->pan_f) * fe9_pan_tab_[pi->pan_i] + pi->pan_f * fe9_pan_tab_[pi->pan_i + 1]);
    *vl = f * ((1.0f - pi->pan_fm) * fe9_pan_tab_[pi->pan_im] + pi->pan_fm * fe9_pan_tab_[pi->pan_im + 1]);
}
static void fe9_calc_bus_dpl2_(f32 *vt, f32 *fvl, f32 *fvr, f32 *rvl, f32 *rvr, f32 vol, Fe9PanInfo_ *pi) {
    u32 i = (u32)(vol * 127.0f);
    f32 f = vol * 127.0f - (f32)i, v, vs;
    if (i > 127) { i = 127; f = 1.0f; }
    v = (1.0f - f) * vt[i] + f * vt[i + 1];
    vs = v * ((1.0f - pi->span_f) * fe9_pan_tab_[pi->span_i] + pi->span_f * fe9_pan_tab_[pi->span_i + 1]);
    v *= (1.0f - pi->span_fm) * fe9_pan_tab_[pi->span_im] + pi->span_fm * fe9_pan_tab_[pi->span_im + 1];
    *fvr = v * ((1.0f - pi->pan_f) * fe9_pan_tab_[pi->pan_i] + pi->pan_f * fe9_pan_tab_[pi->pan_i + 1]);
    *fvl = v * ((1.0f - pi->pan_fm) * fe9_pan_tab_[pi->pan_im] + pi->pan_fm * fe9_pan_tab_[pi->pan_im + 1]);
    *rvr = vs * ((1.0f - pi->rpan_f) * fe9_pan_tab_dpl2_[pi->rpan_i] + pi->rpan_f * fe9_pan_tab_[pi->rpan_i + 1]);
    *rvl = vs * ((1.0f - pi->rpan_fm) * fe9_pan_tab_dpl2_[pi->rpan_im] + pi->rpan_fm * fe9_pan_tab_[pi->rpan_im + 1]);
}
#endif
void fn_8025CC38(u8 arg0, f32 *out, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 fx, f32 fy, f32 fz) {
#if TARGET_PC
    {
        extern f32 lbl_8029FF7C[];
        extern f32 lbl_802A1BD8[];
        f32 *vt = arg0 == 0 ? lbl_802A1BD8 : lbl_8029FF7C;
        u32 pan = arg2, span = arg3;
        f32 p, sp;
        Fe9PanInfo_ pi;
        if (pan == 0x800000) { pan = 0; span = 0x7F0000; }
        pan = pan <= 0x10000 ? 0 : pan - 0x10000;
        span = span <= 0x10000 ? 0 : span - 0x10000;
        p = (f32)pan * 2.4220301e-07f;
        sp = (f32)span * 2.4220301e-07f;
        if (arg5) { pi.rpan_f = fe9_fmod1_(p); pi.rpan_i = (u32)p; pi.rpan_fm = fe9_fmod1_(2.0f - p); pi.rpan_im = (u32)(2.0f - p); }
        if (arg4) p = (p - 1.0f) * 0.76604f + 1.0f;
        pi.pan_f = fe9_fmod1_(p); pi.pan_i = (u32)p;
        pi.span_f = fe9_fmod1_(sp); pi.span_i = (u32)sp;
        p = 2.0f - p; sp = 2.0f - sp;
        pi.pan_fm = fe9_fmod1_(p); pi.pan_im = (u32)p;
        pi.span_fm = fe9_fmod1_(sp); pi.span_im = (u32)sp;
        if (!arg5) {
            fe9_calc_bus_(vt, &out[0], &out[1], &out[2], fx, &pi);
            fe9_calc_bus_(vt, &out[3], &out[4], &out[5], fy, &pi);
            fe9_calc_bus_(vt, &out[6], &out[7], &out[8], fz, &pi);
        } else {
            fe9_calc_bus_dpl2_(vt, &out[0], &out[1], &out[6], &out[7], fx, &pi);
            fe9_calc_bus_(vt, &out[3], &out[4], &out[5], fy, &pi);
            out[2] = 0.0f;
            out[8] = 0.0f;
        }
        return;
    }
#endif
    extern f32 lbl_8029FF7C[];
    extern f32 lbl_802A1BD8[];
    f32 *tbl;
    f32 *base;
    f32 f24, f20;
    f32 f26, f25, f30, f29, f28, f27, f23;
    f32 f31v, f21v, f22v;
    s32 r29, r28, r22, r23, r24, r26i;
    f32 *t204;
    f32 *t208;
    f32 *t214;
    s32 idx;
    f32 t, a, b, c, d, e, u, v;
    u32 xa, xb;

    tbl = lbl_8029FF7C;
    f22v = fx;
    f31v = fy;
    f21v = fz;
    base = lbl_802A1BD8;
    if (arg0 == 0) {
        tbl = base;
    }
    if (arg2 - 0x80000000U == 0) {
        arg2 = 0;
        arg3 = 0x7F0000;
    }
    xa = (arg2 < 0x10000U) ? 0 : (arg2 - 0x10000U);
    xb = (arg3 < 0x10000U) ? 0 : (arg3 - 0x10000U);
    f24 = (2.4220301e-07f) * (f32)xa;
    f20 = (2.4220301e-07f) * (f32)xb;

    f26 = 0.0f;
    f25 = 0.0f;
    r29 = 0;
    r28 = 0;
    if (arg5 != 0) {
        f26 = (f32)fn_802387A8(f24, (1.0));
        r29 = __cvt_fp2unsigned(f24);
        f23 = (2.0f) - f24;
        f25 = (f32)fn_802387A8(f23, (1.0));
        r28 = __cvt_fp2unsigned(f23);
    }
    if (arg4 != 0) {
        f24 = (1.0f) + ((0.76604f) * (f24 - (1.0f)));
    }
    f30 = (f32)fn_802387A8(f24, (1.0));
    r22 = __cvt_fp2unsigned(f24);
    f29 = (f32)fn_802387A8(f20, (1.0));
    r23 = __cvt_fp2unsigned(f20);
    f23 = (2.0f) - f24;
    f20 = (2.0f) - f20;
    f28 = (f32)fn_802387A8(f23, (1.0));
    r24 = __cvt_fp2unsigned(f23);
    f27 = (f32)fn_802387A8(f20, (1.0));
    r26i = __cvt_fp2unsigned(f20);

    if (arg5 == 0) {
        f20 = (127.0f) * f22v;
        idx = __cvt_fp2unsigned(f20);
        t204 = base + (0x204 / 4);
        t208 = t204 + 1;
        f26 = (1.0f) - f29;
        t = f20 - (f32)(u32)idx;
        u = ((1.0f) - t) * tbl[idx];
        v = t * tbl[idx + 1];
        a = u + v;
        f25 = (127.0f) * f31v;
        f31v = (1.0f) - f27;
        f24 = (1.0f) - f30;
        f23 = (1.0f) - f28;
        u = f26 * t204[r23];
        v = f29 * t208[r23];
        out[2] = (0.7079f) * (a * (u + v));
        u = f31v * t204[r26i];
        v = f27 * t208[r26i];
        c = u + v;
        a = a * c;
        u = f24 * t204[r22];
        v = f30 * t208[r22];
        out[1] = a * (u + v);
        u = f23 * t204[r24];
        v = f28 * t208[r24];
        out[0] = a * (u + v);

        idx = __cvt_fp2unsigned(f25);
        f22v = (127.0f) * f21v;
        t = f25 - (f32)(u32)idx;
        u = ((1.0f) - t) * tbl[idx];
        v = t * tbl[idx + 1];
        a = u + v;
        u = f26 * t204[r23];
        v = f29 * t208[r23];
        out[5] = (0.7079f) * (a * (u + v));
        u = f31v * t204[r26i];
        v = f27 * t208[r26i];
        a = a * (u + v);
        u = f24 * t204[r22];
        v = f30 * t208[r22];
        out[4] = a * (u + v);
        u = f23 * t204[r24];
        v = f28 * t208[r24];
        out[3] = a * (u + v);

        idx = __cvt_fp2unsigned(f22v);
        t = f22v - (f32)(u32)idx;
        u = ((1.0f) - t) * tbl[idx];
        v = t * tbl[idx + 1];
        a = u + v;
        u = f26 * t204[r23];
        v = f29 * t208[r23];
        out[8] = (0.7079f) * (a * (u + v));
        u = f31v * t204[r26i];
        v = f27 * t208[r26i];
        a = a * (u + v);
        u = f24 * t204[r22];
        out[7] = a * (u + (f30 * t208[r22]));
        u = f23 * t204[r24];
        out[6] = a * (u + (f28 * t208[r24]));
    } else {
        f20 = (127.0f) * f22v;
        idx = __cvt_fp2unsigned(f20);
        t204 = base + (0x204 / 4);
        t208 = t204 + 1;
        t214 = base + (0x214 / 4);
        f23 = (1.0f) - f29;
        f24 = (1.0f) - f27;
        t = f20 - (f32)(u32)idx;
        u = ((1.0f) - t) * tbl[idx];
        a = u + (t * tbl[idx + 1]);
        f21v = (1.0f) - f30;
        u = f23 * t204[r23];
        c = a * (u + (f29 * t208[r23]));
        u = f24 * t204[r26i];
        d = a * (u + (f27 * t208[r26i]));
        e = (1.0f) - f28;
        f22v = (127.0f) * f31v;
        u = f21v * t204[r22];
        out[1] = d * (u + (f30 * t208[r22]));
        u = e * t204[r24];
        out[0] = d * (u + (f28 * t208[r24]));
        u = ((1.0f) - f26) * t214[r29];
        out[7] = c * (u + (f26 * t208[r29]));
        u = ((1.0f) - f25) * t214[r28];
        out[6] = c * (u + (f25 * t208[r28]));

        idx = __cvt_fp2unsigned(f22v);
        t = f22v - (f32)(u32)idx;
        u = ((1.0f) - t) * tbl[idx];
        a = u + (t * tbl[idx + 1]);
        u = f23 * t204[r23];
        out[5] = (0.7079f) * (a * (u + (f29 * t208[r23])));
        u = f24 * t204[r26i];
        a = a * (u + (f27 * t208[r26i]));
        u = f21v * t204[r22];
        out[4] = a * (u + (f30 * t208[r22]));
        u = e * t204[r24];
        out[3] = a * (u + (f28 * t208[r24]));
        out[2] = (0.0f);
        out[8] = (0.0f);
    }
}
#pragma fp_contract off
void fn_8025D328(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 *arg5, f32 *arg6) {
    extern void *lbl_80368AB8;
    extern void (*lbl_80368AA8)(void *, void *, void *, void *, void *, void *, f32 *, f32 *);
    extern u8 lbl_80368AAF;
    void fn_8025ED88(void *, void *, f32 *);
    void fn_8025EE34(f32 *);

    f32 sp1C[3];
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f31;
    f32 var_f29;
    f32 var_f25;
    f32 var_f26;
    f32 var_f28;
    f32 var_f27;
    f32 var_f30;
    f32 var_f24;
    f32 temp_f6;
    f32 temp_f4;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f0;
    f32 temp_f5;
    f32 temp_f8;
    f32 temp_f1;
    f32 var_f0;
    f32 var_f1;
    f32 var_f5;
    f64 temp_f1d;
    f64 temp_f1d2;
    f64 temp_f1d3;
    u32 var_r30;
    void *var_r31;
    s32 temp_r3;

    temp_f31 = (0.0f);
    *arg1 = temp_f31;
    var_f29 = temp_f31;
    var_f25 = (1.0f);
    *arg2 = (1.0f);
    var_f26 = (1.0f);
    var_f28 = temp_f31;
    var_f27 = temp_f31;
    var_r31 = lbl_80368AB8;
    var_r30 = 0;
    while (var_r31 != NULL) {
        temp_f6 = *(f32 *)((u8 *)var_r31 + 0x18);
        temp_f4 = *(f32 *)((u8 *)arg0 + 0x10) - (*(f32 *)((u8 *)var_r31 + 0xC) + (*(f32 *)((u8 *)var_r31 + 0x28) * temp_f6));
        temp_f2 = *(f32 *)((u8 *)arg0 + 0x14) - (*(f32 *)((u8 *)var_r31 + 0x10) + (*(f32 *)((u8 *)var_r31 + 0x2C) * temp_f6));
        temp_f3 = *(f32 *)((u8 *)arg0 + 0x18) - (*(f32 *)((u8 *)var_r31 + 0x14) + (*(f32 *)((u8 *)var_r31 + 0x30) * temp_f6));
        var_f30 = (temp_f3 * temp_f3) + ((temp_f4 * temp_f4) + (temp_f2 * temp_f2));
        if (var_f30 > temp_f31) {
            temp_f1d = __frsqrte(var_f30);
            temp_f1d2 = (0.5) * temp_f1d * ((3.0) - ((f64)var_f30 * (temp_f1d * temp_f1d)));
            temp_f1d3 = (0.5) * temp_f1d2 * ((3.0) - ((f64)var_f30 * (temp_f1d2 * temp_f1d2)));
            sp10 = (f32)((f64)var_f30 * ((0.5) * temp_f1d3 * ((3.0) - ((f64)var_f30 * (temp_f1d3 * temp_f1d3)))));
            var_f30 = sp10;
        }
        temp_f0 = *(f32 *)((u8 *)arg0 + 0x28);
        if (temp_f0 >= var_f30) {
            temp_f8 = var_f30 / temp_f0;
            temp_f5 = *(f32 *)((u8 *)arg0 + 0x34);
            if (temp_f5 >= (0.0f)) {
                temp_f6 = *(f32 *)((u8 *)arg0 + 0x30);
                var_f24 = *(f32 *)((u8 *)var_r31 + 0x88) * (temp_f6 + ((*(f32 *)((u8 *)arg0 + 0x2C) - temp_f6) * ((1.0f) - ((((1.0f) - temp_f5) * temp_f8) + (temp_f8 * (temp_f5 * temp_f8))))));
            } else {
                temp_f7:
                ;
                {
                    f32 temp_f7 = *(f32 *)((u8 *)arg0 + 0x30);
                    f32 temp_f6b = (1.0f) - temp_f8;
                    var_f24 = *(f32 *)((u8 *)var_r31 + 0x88) * (temp_f7 + ((*(f32 *)((u8 *)arg0 + 0x2C) - temp_f7) * ((1.0f) - ((((1.0f) + temp_f5) * temp_f8) - (temp_f5 * ((1.0f) - (temp_f6b * temp_f6b)))))));
                }
            }
            if ((*(u32 *)((u8 *)arg0 + 0xC) & 0x180) && lbl_80368AA8 != NULL) {
                lbl_80368AA8(arg0, (u8 *)var_r31 + 0xC, (u8 *)var_r31 + 0x28, (u8 *)var_r31 + 0x40, (u8 *)arg0 + 0x10, (u8 *)arg0 + 0x1C, &sp14, &sp18);
                var_f24 *= (1.0f) - sp14;
            } else {
                sp18 = (0.0f);
            }
            if (lbl_80368AAF != 0) {
                *arg1 += var_f24;
            } else if (*arg1 < var_f24) {
                *arg1 = var_f24;
            }
            temp_r3 = *(s32 *)((u8 *)arg0 + 0xC);
            if (!(temp_r3 & 0x80000)) {
                if ((temp_r3 & 8) || (*(u32 *)((u8 *)var_r31 + 8) & 1)) {
                    temp_f2 = *(f32 *)((u8 *)var_r31 + 0x1C) - *(f32 *)((u8 *)arg0 + 0x1C);
                    temp_f4 = *(f32 *)((u8 *)var_r31 + 0x20) - *(f32 *)((u8 *)arg0 + 0x20);
                    temp_f3 = *(f32 *)((u8 *)var_r31 + 0x24) - *(f32 *)((u8 *)arg0 + 0x24);
                    var_f1 = (temp_f3 * temp_f3) + ((temp_f2 * temp_f2) + (temp_f4 * temp_f4));
                    if (var_f1 > (0.0f)) {
                        temp_f1d = __frsqrte(var_f1);
                        temp_f1d2 = (0.5) * temp_f1d * ((3.0) - ((f64)var_f1 * (temp_f1d * temp_f1d)));
                        temp_f1d3 = (0.5) * temp_f1d2 * ((3.0) - ((f64)var_f1 * (temp_f1d2 * temp_f1d2)));
                        spC = (f32)((f64)var_f1 * ((0.5) * temp_f1d3 * ((3.0) - ((f64)var_f1 * (temp_f1d3 * temp_f1d3)))));
                        var_f1 = spC;
                    }
                    if (var_f1 > (0.0f)) {
                        temp_f8 = (*(f32 *)((u8 *)arg0 + 0x10) + (*(f32 *)((u8 *)arg0 + 0x1C) * (0.016666668f))) - (*(f32 *)((u8 *)var_r31 + 0xC) + (*(f32 *)((u8 *)var_r31 + 0x1C) * (0.016666668f)));
                        temp_f6 = (*(f32 *)((u8 *)arg0 + 0x14) + (*(f32 *)((u8 *)arg0 + 0x20) * (0.016666668f))) - (*(f32 *)((u8 *)var_r31 + 0x10) + (*(f32 *)((u8 *)var_r31 + 0x20) * (0.016666668f)));
                        temp_f4 = (*(f32 *)((u8 *)arg0 + 0x18) + (*(f32 *)((u8 *)arg0 + 0x24) * (0.016666668f))) - (*(f32 *)((u8 *)var_r31 + 0x14) + (*(f32 *)((u8 *)var_r31 + 0x24) * (0.016666668f)));
                        var_f5 = (temp_f4 * temp_f4) + ((temp_f8 * temp_f8) + (temp_f6 * temp_f6));
                        if (var_f5 > (0.0f)) {
                            temp_f1d = __frsqrte(var_f5);
                            temp_f1d2 = (0.5) * temp_f1d * ((3.0) - ((f64)var_f5 * (temp_f1d * temp_f1d)));
                            temp_f1d3 = (0.5) * temp_f1d2 * ((3.0) - ((f64)var_f5 * (temp_f1d2 * temp_f1d2)));
                            sp8 = (f32)((f64)var_f5 * ((0.5) * temp_f1d3 * ((3.0) - ((f64)var_f5 * (temp_f1d3 * temp_f1d3)))));
                            var_f5 = sp8;
                        }
                        if (var_f5 < var_f30) {
                            temp_f2 = *(f32 *)((u8 *)var_r31 + 0x84);
                            temp_f1 = temp_f2 - var_f1;
                            if (temp_f1 >= (1e-05f)) {
                                *arg2 = temp_f2 / temp_f1;
                            } else {
                                *arg2 = (100000.0f) * temp_f2;
                            }
                        } else {
                            temp_f2 = *(f32 *)((u8 *)var_r31 + 0x84);
                            *arg2 = temp_f2 / (temp_f2 + var_f1);
                        }
                    }
                }
                if ((0.0f) != var_f30) {
                    fn_8025ED88((u8 *)var_r31 + 0x4C, (u8 *)arg0 + 0x10, sp1C);
                    if (sp1C[2] <= (0.0f)) {
                        temp_f1 = *(f32 *)((u8 *)var_r31 + 0x7C);
                        if (-temp_f1 < sp1C[2]) {
                            var_f0 = -sp1C[2] / temp_f1;
                        } else {
                            var_f0 = (1.0f);
                        }
                        var_f29 += var_f0;
                    } else {
                        temp_f1 = *(f32 *)((u8 *)var_r31 + 0x80);
                        if (temp_f1 > sp1C[2]) {
                            var_f0 = -sp1C[2] / temp_f1;
                        } else {
                            var_f0 = (-1.0f);
                        }
                        var_f29 += var_f0;
                    }
                    if (((0.0f) != sp1C[0]) || ((0.0f) != sp1C[1]) || ((0.0f) != sp1C[2])) {
                        fn_8025EE34(sp1C);
                    }
                    var_f27 += sp1C[0];
                    var_f28 -= sp1C[1];
                    if ((*(u32 *)((u8 *)arg0 + 0xC) & 0x80) && (var_f25 > (0.0f))) {
                        var_f25 = (0.0f);
                    }
                    if (var_f26 > sp18) {
                        var_f26 = sp18;
                    }
                } else {
                    *arg6 = (0.0f);
                }
            }
        }
        var_r31 = *(void **)var_r31;
        var_r30 += 1;
    }
    if (var_r30 != 0) {
        *arg3 = var_f27 / (f32)var_r30;
        *arg4 = var_f28 / (f32)var_r30;
        *arg5 = var_f29 / (f32)var_r30;
    }
    temp_r3 = *(s32 *)((u8 *)arg0 + 0xC);
    if (temp_r3 & 0x80) {
        if (temp_r3 & 0x100) {
            if (var_f25 < var_f26) {
                var_f0 = var_f26;
            } else {
                var_f0 = var_f25;
            }
            *arg6 = var_f0;
        } else {
            *arg6 = var_f25;
        }
    } else if (temp_r3 & 0x100) {
        *arg6 = var_f26;
    } else {
        *arg6 = (0.0f);
    }
}
void fn_8025D9A4(u16 *arg0, u32 arg1);
#pragma optimization_level reset
u32 fn_8025DAA0(
    void *arg0,
    f32 arg1,
    f32 arg2,
    f32 arg3,
    f32 arg4,
    f32 arg5,
    f32 arg6);


void fn_8025DBF4(void);
// hoisted
#pragma cplusplus off
s32 fn_8024A34C(u16, u8, s32, s32, u8, s32);
#pragma cplusplus reset


/* .sdata2 constants of this unit: 0.0f, 1.0f, 16383.0f, 127.0f, 64.0f, 8192.0f, 0.3f */
extern const f32 lbl_8036C2E0;
extern const f32 lbl_8036C2E4;
extern const f32 lbl_8036C310;
extern const f32 lbl_8036C314;
extern const f32 lbl_8036C318;
extern const f32 lbl_8036C31C;
extern const f32 lbl_8036C328;

/* MIDI-style controller values: 0..0x7F (out-of-range casts give 0x7F) and 0..0x3FFF */
static inline s32 fn_8025E4E8_Clamp7F(f32 x)
{
    s32 v = 0x7F;
    if ((u8)x <= 0x7F)
        v = (s32)x;
    return v;
}

static inline s32 fn_8025E4E8_Clamp3FFF(f32 x)
{
    if (x > lbl_8036C310)
        return 0x3FFF;
    return (s32)x;
}

void fn_8025E4E8(void);


void fn_8025EC10(u32 arg0);


s32 fn_8025EC48(u8 voices, u8 music, u8 sfx, u8 studios, u32 flags, u32 aramSize);
#pragma dont_inline on


u8 fn_8025ED80(void);
#pragma dont_inline reset
#pragma fp_contract off
void fn_8025ED88(f32 *m, f32 *v, f32 *out);
#pragma optimization_level 3
void fn_8025EE34(f32 *arg0);
#pragma optimization_level reset
void fn_8025EEE8(s32 arg0, s32 arg1, s32 arg2);


void fn_8025EF0C(u8 arg0, s32 arg1, s32 arg2);
#pragma global_optimizer off
void fn_8025F0EC(u8 arg0, u8 arg1);
#pragma global_optimizer off
void fn_8025F310(u8 arg0, u8 arg1);
#pragma global_optimizer on
int fn_8025F534();


int fn_8025FA50(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma optimization_level 3
void fn_8025FB74(u32 arg0, u32 arg1, u32 arg2);
#pragma optimization_level reset
/* Read channel param `op` from group/channel tables as a 14-bit value (0 if channel is 255). */
u16 fn_8025FC64(u8 op,u8 channel,u8 group);


void *fn_8025FF28(u8 arg0, u8 arg1);


void fn_8025FF6C(u8 arg0, u8 arg1);


void fn_8025FFC8(void *arg0, u8 arg1, s32 arg2, u8 arg3, u32 arg4, u8 arg5);


void fn_80260060(u8 op, void *a,void *b);


void fn_80260174(u8 arg0, u8 arg1, u8 arg2);


u8 fn_802601B0(u8 arg0, u8 arg1);
#pragma global_optimizer off
u16 fn_802601EC(void *arg0, void *arg1, u8 arg2, u8 arg3);
#pragma global_optimizer reset
u16 fn_8026068C(void *arg0);


u16 fn_802606D4(void *arg0);


u16 fn_8026071C(void *arg0);


s32 fn_80260764(void *arg0);


u16 fn_802607AC(void *arg0);


s32 fn_802607F4(void *arg0);


s32 fn_8026083C(void *arg0);


s32 fn_80260884(void *arg0);


s32 fn_802608CC(void *arg0);


s32 fn_80260914(void *arg0);


s32 fn_8026095C(void *arg0);


s32 fn_802609A4(void *arg0);


s32 fn_802609EC(void *arg0);


s32 fn_80260A34(void *arg0);


s32 fn_80260A7C(u32 arg0, u32 arg1, u32 arg2, u32 arg3);


static inline u32 Sound_TakeChannelFlag(u32 index, u32 channel, u32 set)
{
    extern u16 lbl_8035D118[256];
    extern u32 lbl_802A1E10[];
    u32 *row = (u32 *)((u8 *)lbl_8035D118 + ((set & 0xFF) << 6));
    u32 mask = lbl_802A1E10[index & 0xFF];
    u32 result = (mask & row[channel & 0xFF]) != 0;
    if (result) row[channel & 0xFF] &= ~mask;
    return result;
}

s32 fn_80260B30(u32 arg0, u32 arg1, u32 arg2, u32 arg3);


void fn_80260BE4(u8 *arg0);


s32 fn_80260EA8(s32 arg0);


u16 fn_80260F18(void *arg0, s32 arg1);
#pragma dont_inline on
void fn_80261014(SynthVmState *arg0, s32 arg1, s32 arg2);
#pragma dont_inline reset
u16 fn_802611F8(void);


s16 fn_80261214(s32 arg0);


void *fn_802612A0(void *key, void *base, s32 count, s32 stride, s32 (*cmp)(void *, void *));
#pragma fp_contract on
#pragma opt_lifetimes off
#pragma scheduling off
#pragma opt_common_subs off
f64 fn_80261344(f32 x);
#pragma opt_common_subs reset
#pragma scheduling reset
#pragma opt_lifetimes reset
#pragma fp_contract off
f32 fn_80261398(f32 x);


void fn_8026146C(s32 *arg0);


void fn_8026147C(u32 *arg0, s32 arg1);


u32 fn_802614C4(u32 arg0);


void fn_802614CC(void);


s32 fn_80261620(s32 arg0, s32 arg1, s32 arg2, s32 arg3);


int fn_802616E4(int arg0);


u8 fn_802616EC(void);


s32 fn_802616F4(s32 arg0);


void fn_80261714(s32 arg0);


void fn_8026171C(s32 arg0, s32 arg1);


void fn_80261730(u32 arg0, u16 arg1, void *arg2, u32 arg3,
                 u32 arg4, u32 arg5, u32 arg6, u32 arg7);
#pragma optimization_level 2
void fn_802618E4(s32 arg0);
#pragma optimization_level 4
void fn_80261934(u8 arg0, void *arg1, s32 arg2);


void fn_80261AE0(s32 arg0, s32 arg1, s32 arg2);


u8 fn_80261B00(s32 arg0);


u8 fn_80261B14(s32 arg0);


u16 fn_80261B28(s32 arg0);


s32 fn_80261B3C(s32 arg0);


void fn_80261B50(s32 arg0, s8 arg1);


void fn_80261B64(s32 arg0, s32 arg1);


void fn_80261BA0(s32 arg0);


void fn_80261BC8(s32 arg0, u16 arg1);


void fn_80261C40(s32 arg0, s32 arg1);


void fn_80261C6C(s32 arg0, s32 arg1);


void fn_80261C98(u32 arg0, s16 *arg1, s16 *arg2);


void fn_80261D90(s32 arg0, u8 arg1, u16 arg2, u16 arg3);
#pragma global_optimizer off
void fn_80261E10(s32 arg0, u8 arg1);
#pragma global_optimizer reset
void fn_80261E6C(s32 arg0, s32 arg1, s32 arg2, s32 arg6,
                 f32 arg3, f32 arg4, f32 arg5);


void fn_8026212C(u8 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);


u32 fn_80262154(u32 arg0);


void fn_80262200(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);


u32 fn_80262290(s32 arg0);


void fn_802622B0(s32);


s32 fn_802622D0(s32 arg0);


s32 fn_802622F4(s32);


u32 fn_802622F8(u32 arg0);


void fn_80262354(void *arg0, void *arg1);


void fn_80262378(void **arg0, s32 *arg1, void *arg2);


void fn_80262410(s32, s32);


void fn_80262430(void *arg0, s32 arg1, void *arg2);


void fn_802624B8(void);


void fn_802624D8(void);


void fn_802624DC(void *arg0);


void fn_802624F8(void);


int fn_80262504(void);


int fn_80262510(int arg0);


s32 fn_80262538(s32 arg0);


void fn_80262558(void *arg0);


/* Queue an MRAMâARAM DMA on the low or high sound queue and post it to ARQ. */
void fn_802625F8(s32 mramAddr, s32 aramAddr, s32 length, s32 useHiQueue, s32 userCb, s32 userArg);


void fn_802627D4(void);


void fn_802627EC(u32 arg0);


u32 fn_80262AD0(void);


s32 fn_80262AF0(void);


s32 fn_80262B14(s32 arg0);


void fn_80262B1C(s32 arg0, s32 arg1);


u32 fn_80262B74(void *arg0, u32 arg1, void *arg2);


void fn_80262F98(s32 unused, s32 arg1, void *arg2);


void fn_80262FB0(void);


typedef struct { void *prev; u32 smallest; } HeapWalk80263074;

u8 fn_80263074(u32 arg0, u32 smallest, void *previous);


s32 fn_802631AC(u8 arg0, s32 *arg1);


void fn_802631E4(s32 arg0);
#pragma global_optimizer off
void fn_802632DC(void);
#pragma global_optimizer reset
void fn_80263384(void);
#pragma scheduling on
void fn_80263394(void);

void fn_802633F8(void);


s32 fn_8026341C(void (*callback)(void), s32 unused, s32 *outSize);


int fn_802634E4(void);


int fn_80263504(void);


s32 fn_80263534(void);
#pragma peephole off
void fn_80263608(s32 arg0);
#pragma peephole on
u32 fn_8026367C(void);


int fn_802636C8(void);


int fn_802636F4(void);
#pragma push
#pragma optimization_level 2
int fn_8026372C(void);
#pragma pop
int fn_80263764(void);


int fn_80263784(void);


extern u8 lbl_80363F18[16];

s32 fn_802637A4(s32 arg0);


s32 fn_802637D0(s32 arg0);


void fn_80263800(s32 arg0);


void fn_80263830(void *arg0);
#pragma global_optimizer off
s32 fn_8026386C(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
#pragma opt_propagation off

void fn_80263C94(u8 arg0, void *arg1, void *arg2);


void fn_80263CF0(void *arg0);


s32 fn_80263D30(
    void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6
);
#pragma optimization_level 3
void fn_8026423C(s32 *a, s32 *b, f32 c0, f32 c1);
#pragma optimization_level reset
void fn_802643C0(s32 *arg0, u8 *arg1, s32 arg2);


/* Mix wet aux into ch0/ch1 if needed, then run aux FX on all three PCM channels. */
void fn_802648CC(s32 ch0, s32 ch1, s32 ch2, void *aux);


s32 fn_802649AC(void *arg0);


void fn_80264B7C(void *arg0);


s32 fn_80264BA4(void *arg0);
#pragma fp_contract on
void fn_80264BF0(void *arg0);
#pragma fp_contract off
void fn_80264D88(void *arg0);

void fn_80264F74(u8 arg0, void *arg1, u8 *state);


extern s32 lbl_803631FC;
extern s32 lbl_80363200;
s32 fn_80265230(void *arg0);

extern u64 lbl_8029F3D0[4];
extern u32 lbl_8029F3F0[4];
