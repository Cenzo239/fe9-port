// Segment 0x80263d30-0x802648cc of fepor unit text_80256000 (tools/carve.py).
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
void fn_8025CC38(u8 arg0, f32 *out, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 fx, f32 fy, f32 fz);
#pragma fp_contract off
void fn_8025D328(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 *arg5, f32 *arg6);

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
)
{
    extern const f32 lbl_8036C3A8;
    extern const f32 lbl_8036C3AC;
    extern const f32 lbl_8036C3B0;
    extern const f32 lbl_8036C3B4;
    extern const f32 lbl_8036C3B8;
    extern const f32 lbl_8036C3BC;
    extern const f32 lbl_8036C3C8;
    extern const f32 lbl_8036C3CC;
    extern const f64 lbl_8036C3C0;
    extern const f64 lbl_8036C3D0;
    extern u32 lbl_802A4570[];
    extern void *fn_802637A4(s32);
    extern f64 pow(f64, f64);
    extern void *memset(void *, s32, u32);

    u8 *data;
    u8 channel;
    u8 sub;
    u32 length;
    u32 size;
    f32 frequency;
    f32 value;
    u8 *record;
    u32 index;

    data = (u8 *)arg0;

    if (arg1 < lbl_8036C3A8 || arg1 > lbl_8036C3AC ||
        arg2 < lbl_8036C3B0 || arg2 > lbl_8036C3B4 ||
        arg3 < lbl_8036C3A8 || arg3 > lbl_8036C3AC ||
        arg6 < lbl_8036C3A8 || arg6 > lbl_8036C3AC ||
        arg4 < lbl_8036C3A8 || arg4 > lbl_8036C3AC ||
        arg5 < lbl_8036C3A8 || arg5 > lbl_8036C3B8) {
        return 0;
    }
    memset(data, 0, 0x1C4);
    frequency = lbl_8036C3BC * arg2;

    for (channel = 0; channel < 3; channel++) {
        for (sub = 0; sub < 3; sub++) {
            index = channel * 3 + sub;
            record = data + index * 0x14;
            length = lbl_802A4570[sub] + 2;
            size = length * 4;
            *(u32 *)(record + 0xBC) = size;
            *(void **)(record + 0xC0) = fn_802637A4(size);
            memset(*(void **)(record + 0xC0), 0, size);
            *(f32 *)(record + 0xC4) = lbl_8036C3A8;
            *(s32 *)(record + 0xB8) = *(s32 *)(record + 0xB4) - ((s32)length >> 1) * 4;
            while (*(s32 *)(record + 0xB8) < 0) *(s32 *)(record + 0xB8) += *(s32 *)(record + 0xBC);
            *(s32 *)(record + 0xB4) = 0;
            *(s32 *)(record + 0xB8) = 0;
            *(s32 *)(record + 0xB8) = *(s32 *)(record + 0xB4) - (s32)(lbl_802A4570[sub] * 4);
            while (*(s32 *)(record + 0xB8) < 0) *(s32 *)(record + 0xB8) += *(s32 *)(record + 0xBC);
            value = (f32)pow(lbl_8036C3C0, (f32)((s32)lbl_802A4570[sub] * -3) / frequency);
            *(f32 *)(data + index * 4 + 0x16C) = value;
        }
        { u8 sub2;
        for (sub2 = 0; sub2 < 2; sub2++) {
            index = channel * 3 + sub2;
            length = lbl_802A4570[sub2 + 3] + 2;
            record = data + index * 0x14;
            size = length * 4;
            *(u32 *)(record + 0x08) = size;
            *(void **)(record + 0x0C) = fn_802637A4(size);
            memset(*(void **)(record + 0x0C), 0, size);
            *(f32 *)(record + 0x10) = lbl_8036C3A8;
            *(s32 *)(record + 0x04) = *(s32 *)(record + 0x00) - ((s32)length >> 1) * 4;
            while (*(s32 *)(record + 0x04) < 0) *(s32 *)(record + 0x04) += *(s32 *)(record + 0x08);
            *(s32 *)(record + 0x00) = 0;
            *(s32 *)(record + 0x04) = 0;
            *(s32 *)(record + 0x04) = *(s32 *)(record + 0x00) - (s32)(lbl_802A4570[sub2 + 3] * 4);
            while (*(s32 *)(record + 0x04) < 0) *(s32 *)(record + 0x04) += *(s32 *)(record + 0x08);
        }
        }
        length = lbl_802A4570[channel + 5] + 2;
        record = data + channel * 0x3C;
        size = length * 4;
        *(u32 *)(record + 0x30) = size;
        *(void **)(record + 0x34) = fn_802637A4(size);
        memset(*(void **)(record + 0x34), 0, size);
        *(f32 *)(record + 0x38) = lbl_8036C3A8;
        *(s32 *)(record + 0x2C) = *(s32 *)(record + 0x28) - ((s32)length >> 1) * 4;
        while (*(s32 *)(record + 0x2C) < 0) *(s32 *)(record + 0x2C) += *(s32 *)(record + 0x30);
        *(s32 *)(record + 0x28) = 0;
            *(s32 *)(record + 0x2C) = 0;
        *(s32 *)(record + 0x2C) = *(s32 *)(record + 0x28) - (s32)(lbl_802A4570[channel + 5] * 4);
        while (*(s32 *)(record + 0x2C) < 0) *(s32 *)(record + 0x2C) += *(s32 *)(record + 0x30);
        *(f32 *)(data + channel * 4 + 0x190) = lbl_8036C3A8;
    }
    *(f32 *)(data + 0x168) = arg1;
    *(f32 *)(data + 0x19C) = arg3;
    *(f32 *)(data + 0x1A8) = arg6;
    *(f32 *)(data + 0x1A0) = arg4;
    if (*(f32 *)(data + 0x1A0) < lbl_8036C3C8) {
        *(f32 *)(data + 0x1A0) = lbl_8036C3C8;
    }
    value = lbl_8036C3C8 + lbl_8036C3CC * *(f32 *)(data + 0x1A0);
    *(f32 *)(data + 0x1A0) = lbl_8036C3AC - value;
    if (lbl_8036C3A8 != arg5) {
        value = lbl_8036C3BC * arg5;
        *(u32 *)(data + 0x1A4) = (u32)(s32)value;
        for (channel = 0; channel < 3; channel++) {
            void *buffer = fn_802637A4(*(u32 *)(data + 0x1A4) * 4);
            record = data + channel * 4;
            *(void **)(record + 0x1AC) = buffer;
            memset(*(void **)(record + 0x1AC), 0, *(u32 *)(data + 0x1A4) * 4);
            *(void **)(record + 0x1B8) = *(void **)(record + 0x1AC);
        }
    } else {
        *(u32 *)(data + 0x1A4) = 0;
        *(u32 *)(data + 0x1B8) = 0;
        *(u32 *)(data + 0x1AC) = 0;
        *(u32 *)(data + 0x1BC) = 0;
        *(u32 *)(data + 0x1B0) = 0;
        *(u32 *)(data + 0x1C0) = 0;
        *(u32 *)(data + 0x1B4) = 0;
    }
    return 1;
}

#pragma optimization_level 3
/* Stereo cross-mix over 160 samples (80 pairs, paired-single loop):
   a' = a*c1 + b*c0, b' = a*c0 + b*c1. The asm converts with fctiw, which rounds to
   nearest in the default FPSCR mode, the same as lrintf. */
#ifdef TARGET_PC
#include <math.h>
void fn_8026423C(s32 *a, s32 *b, f32 c0, f32 c1) {
    s32 i;
    f32 x, y;
    for (i = 0; i < 0xA0; i++) {
        x = (f32)a[i];
        y = (f32)b[i];
        a[i] = (s32)lrintf(x * c1 + y * c0);
        b[i] = (s32)lrintf(x * c0 + y * c1);
    }
}
#else
extern f64 lbl_8036C3D8;
asm void fn_8026423C(register s32 *a, register s32 *b, register f32 c0, register f32 c1) {
    nofralloc
    stwu r1, -0x30(r1)
    stfd f14, 0x28(r1)
    lis r5, lbl_8036C3D8@ha
    lfd f0, lbl_8036C3D8@l(r5)
    lis r5, 0x4330
    stw r5, 0x8(r1)
    stw r5, 0x10(r1)
    stw r5, 0x18(r1)
    stw r5, 0x20(r1)
    ps_merge00 f3, f2, f1
    ps_merge00 f4, f1, f2
    li r5, 0x4f
    mtctr r5
    li r10, -0x8
    li r11, -0x4
    lwz r6, 0x0(r3)
    lwz r7, 0x0(r4)
    xoris r6, r6, 0x8000
    lwz r8, 0x4(r3)
    xoris r7, r7, 0x8000
    lwz r9, 0x4(r4)
    xoris r8, r8, 0x8000
    stw r6, 0xc(r1)
    xoris r9, r9, 0x8000
    stw r7, 0x14(r1)
    stw r8, 0x1c(r1)
    stw r9, 0x24(r1)
    lfd f5, 0x8(r1)
    lfd f6, 0x10(r1)
    fsubs f5, f5, f0
    lfd f7, 0x18(r1)
    fsubs f6, f6, f0
    lfd f8, 0x20(r1)
    fsubs f7, f7, f0
    fsubs f8, f8, f0
L_35:
    ps_merge00 f9, f5, f6
    lwzu r6, 0x8(r3)
    ps_merge00 f10, f7, f8
    lwzu r7, 0x8(r4)
    xoris r6, r6, 0x8000
    lwz r8, 0x4(r3)
    ps_mul f11, f9, f3
    xoris r7, r7, 0x8000
    ps_mul f12, f9, f4
    lwz r9, 0x4(r4)
    ps_mul f13, f10, f3
    xoris r8, r8, 0x8000
    ps_mul f14, f10, f4
    stw r6, 0xc(r1)
    ps_sum0 f11, f11, f11, f11
    xoris r9, r9, 0x8000
    ps_sum0 f12, f12, f12, f12
    stw r7, 0x14(r1)
    ps_sum0 f13, f13, f13, f13
    stw r8, 0x1c(r1)
    ps_sum0 f14, f14, f14, f14
    stw r9, 0x24(r1)
    fctiw f11, f11
    lfd f5, 0x8(r1)
    fctiw f12, f12
    lfd f6, 0x10(r1)
    fctiw f13, f13
    fsubs f5, f5, f0
    fctiw f14, f14
    lfd f7, 0x18(r1)
    stfiwx f11, r10, r3
    fsubs f6, f6, f0
    stfiwx f12, r10, r4
    lfd f8, 0x20(r1)
    stfiwx f13, r11, r3
    fsubs f7, f7, f0
    stfiwx f14, r11, r4
    fsubs f8, f8, f0
    bdnz L_35
    ps_merge00 f9, f5, f6
    addi r3, r3, 0x8
    ps_merge00 f10, f7, f8
    addi r4, r4, 0x8
    ps_mul f11, f9, f3
    ps_mul f12, f9, f4
    ps_mul f13, f10, f3
    ps_mul f14, f10, f4
    ps_sum0 f11, f11, f11, f11
    ps_sum0 f12, f12, f12, f12
    ps_sum0 f13, f13, f13, f13
    ps_sum0 f14, f14, f14, f14
    fctiw f11, f11
    fctiw f12, f12
    fctiw f13, f13
    fctiw f14, f14
    stfiwx f11, r10, r3
    stfiwx f12, r10, r4
    stfiwx f13, r11, r3
    stfiwx f14, r11, r4
    lfd f14, 0x28(r1)
    addi r1, r1, 0x30
    blr
}
#endif
#pragma optimization_level reset
#pragma push
void fn_802643C0(s32 *arg0, u8 *arg1, s32 arg2)
{
    extern f32 lbl_8036C3E0;
    extern f32 lbl_8036C3E4;
    extern f64 lbl_8036C3D8;

    union {
        f64 value;
        u32 words[2];
    } conversion;
    register f32 scale, unity, damp, gain, wet, dry;
    register f64 bias;
    register f32 coeff0, coeff1, coeff2;
    register f32 srcVal0, srcVal1, srcVal2;
    register f32 dstVal0, dstVal1, dstVal2;
    register f32 feedback;
    register s32 srcW0, srcR0, srcW1, srcR1, srcW2, srcR2;
    register s32 srcEnd0, srcEnd1, srcEnd2;
    register s32 dstW0, dstR0, dstW1, dstR1, dstW2, dstR2;
    register s32 dstEnd0, dstEnd1, dstEnd2;
    register s32 ringCount, ringLast;
    typedef struct AuxDelay {
        s32 writeIndex;
        s32 readIndex;
        s32 endIndex;
        u8 *buffer;
        f32 value;
    } AuxDelay;
    register AuxDelay *src, *dst;
    register u8 *ring;
    register u8 *srcBuf0, *srcBuf1, *srcBuf2;
    u8 *dstBuf;
    u8 *ringBase, *ringCursor;
    s32 channel3, offset, i, nextInput;
    f32 sample, delayed, sum, stage, out0, out1, out2;
    f32 drySample;
    u8 *ringLimit;
    f32 firstRead;
    s32 output;

    scale = lbl_8036C3E0;
    unity = lbl_8036C3E4;
    bias = lbl_8036C3D8;
    damp = *(f32 *)(arg1 + 0x168);
    gain = *(f32 *)(arg1 + 0x1A0);
    wet = *(f32 *)(arg1 + 0x19C) * unity;
    dry = unity - wet;

    channel3 = (arg2 << 1) + arg2;
    offset = channel3 * 0x14;
    src = (AuxDelay *)(arg1 + 0xB4) + channel3;
    dst = (AuxDelay *)arg1 + channel3;
    coeff0 = *(f32 *)(arg1 + channel3 * 4 + 0x16C);
    coeff1 = *(f32 *)(arg1 + channel3 * 4 + 0x170);
    coeff2 = *(f32 *)(arg1 + channel3 * 4 + 0x174);
    feedback = *(f32 *)(arg1 + arg2 * 4 + 0x190);
    ringCount = *(s32 *)(arg1 + 0x1A4);
    conversion.words[0] = 0x43300000U;
    ringLast = (ringCount - 1) * 4;
    ring = arg1 + arg2 * 4;

    srcW0 = src[0].writeIndex;
    srcR0 = src[0].readIndex;
    srcW1 = src[1].writeIndex;
    srcR1 = src[1].readIndex;
    srcW2 = src[2].writeIndex;
    srcR2 = src[2].readIndex;
    srcVal0 = src[0].value;
    srcVal1 = src[1].value;
    srcVal2 = src[2].value;
    srcEnd0 = src[0].endIndex;
    srcEnd1 = src[1].endIndex;
    srcEnd2 = src[2].endIndex;
    srcBuf0 = src[0].buffer;
    srcBuf1 = src[1].buffer;
    srcBuf2 = src[2].buffer;

    dstW0 = dst[0].writeIndex;
    dstR0 = dst[0].readIndex;
    dstW1 = dst[1].writeIndex;
    dstR1 = dst[1].readIndex;
    dstW2 = dst[2].writeIndex;
    dstR2 = dst[2].readIndex;
    dstVal0 = dst[0].value;
    dstVal1 = dst[1].value;
    dstVal2 = dst[2].value;
    dstEnd0 = dst[0].endIndex;
    dstEnd1 = dst[1].endIndex;

    conversion.words[1] = (u32)*arg0 ^ 0x80000000U;
    sample = (f32)(conversion.value - bias);

    for (i = 0x9F; i != 0; --i) {
        delayed = sample;
        if (ringCount != 0) {
            ringBase = *(u8 **)(ring + 0x1AC);
            ringCursor = *(u8 **)(ring + 0x1B8);
            ringLimit = ringBase + ringLast;
            ringCursor += 4;
            delayed = *(f32 *)(ringCursor - 4);
            *(f32 *)(ringCursor - 4) = sample;
            if (ringCursor == ringLimit) {
                ringCursor = ringBase;
            }
            /* The target stores relative to ringBase, not ring. */
            *(u8 **)(ringBase + 0x1B8) = ringCursor;
        }

        out0 = __fmadds(coeff0, srcVal0, delayed);
        nextInput = *++arg0;
        out1 = __fmadds(coeff1, srcVal1, delayed);
        *(f32 *)(srcBuf0 + srcW0) = out0;
        srcW0 += 4;
        *(f32 *)(srcBuf1 + srcW1) = out1;
        firstRead = *(f32 *)(srcBuf0 + srcR0);
        srcVal0 = firstRead;
        srcR0 += 4;
        srcVal1 = *(f32 *)(srcBuf1 + srcR1);
        srcW1 += 4;
        srcR1 += 4;
        sum = firstRead + srcVal1;
        if (srcW0 == srcEnd0) srcW0 = 0;
        out2 = __fmadds(coeff2, srcVal2, delayed);
        if (srcR0 == srcEnd0) srcR0 = 0;
        *(f32 *)(srcBuf2 + srcW2) = out2;
        srcW2 += 4;
        if (srcW1 == srcEnd1) srcW1 = 0;
        srcVal2 = *(f32 *)(srcBuf2 + srcR2);
        srcR2 += 4;
        if (srcR1 == srcEnd1) srcR1 = 0;
        sum += srcVal2;

        dstBuf = dst[0].buffer;
        out0 = __fmadds(damp, dstVal0, sum);
        if (srcW2 == srcEnd2) srcW2 = 0;
        if (srcR2 == srcEnd2) srcR2 = 0;
        nextInput = (s32)((u32)nextInput ^ 0x80000000U);
        *(f32 *)(dstBuf + dstW0) = out0;
        stage = __fnmsubs(damp, out0, dstVal0);
        dstW0 += 4;
        dstVal0 = *(f32 *)(dstBuf + dstR0);
        dstR0 += 4;
        dstBuf = dst[1].buffer;
        out1 = __fmadds(damp, dstVal1, stage);
        if (dstW0 == dstEnd0) dstW0 = 0;
        conversion.words[1] = (u32)nextInput;
        *(f32 *)(dstBuf + dstW1) = out1;
        stage = __fnmsubs(damp, out1, dstVal1);
        dstW1 += 4;
        if (dstR0 == dstEnd0) dstR0 = 0;
        dstVal1 = *(f32 *)(dstBuf + dstR1);
        stage *= scale;
        dstR1 += 4;
        stage = __fmadds(gain, feedback, stage);
        if (dstW1 == dstEnd1) dstW1 = 0;
        dstBuf = dst[2].buffer;
        out2 = __fmadds(damp, dstVal2, stage);
        feedback = stage;
        if (dstR1 == dstEnd1) dstR1 = 0;
        *(f32 *)(dstBuf + dstW2) = out2;
        stage = __fnmsubs(damp, out2, dstVal2);
        dstEnd2 = dst[2].endIndex;
        drySample = dry * sample;
        dstVal2 = *(f32 *)(dstBuf + dstR2);
        dstW2 += 4;
        dstR2 += 4;
        out0 = __fmadds(wet, stage, drySample);
        output = (s32)out0;
        if (dstW2 == dstEnd2) dstW2 = 0;
        if (dstR2 == dstEnd2) dstR2 = 0;
        sample = (f32)(conversion.value - bias);
        arg0[-1] = output;
    }

    /* Final sample: no speculative read beyond the input block. */
    delayed = sample;
    if (ringCount != 0) {
        ringBase = *(u8 **)(ring + 0x1AC);
        ringCursor = *(u8 **)(ring + 0x1B8);
        ringLimit = ringBase + ringLast;
        ringCursor += 4;
        delayed = *(f32 *)(ringCursor - 4);
        *(f32 *)(ringCursor - 4) = sample;
        if (ringCursor == ringLimit) {
            ringCursor = ringBase;
        }
        /* The target stores relative to ringBase, not ring. */
        *(u8 **)(ringBase + 0x1B8) = ringCursor;
    }

    out0 = __fmadds(coeff0, srcVal0, delayed);
    out1 = __fmadds(coeff1, srcVal1, delayed);
    *(f32 *)(srcBuf0 + srcW0) = out0;
    srcW0 += 4;
    *(f32 *)(srcBuf1 + srcW1) = out1;
    firstRead = *(f32 *)(srcBuf0 + srcR0);
    srcVal0 = firstRead;
    srcR0 += 4;
    srcVal1 = *(f32 *)(srcBuf1 + srcR1);
    srcW1 += 4;
    srcR1 += 4;
    sum = firstRead + srcVal1;
    if (srcW0 == srcEnd0) srcW0 = 0;
    out2 = __fmadds(coeff2, srcVal2, delayed);
    if (srcR0 == srcEnd0) srcR0 = 0;
    *(f32 *)(srcBuf2 + srcW2) = out2;
    srcW2 += 4;
    if (srcW1 == srcEnd1) srcW1 = 0;
    srcVal2 = *(f32 *)(srcBuf2 + srcR2);
    srcR2 += 4;
    if (srcR1 == srcEnd1) srcR1 = 0;
    sum += srcVal2;

    dstBuf = dst[0].buffer;
    out0 = __fmadds(damp, dstVal0, sum);
    if (srcW2 == srcEnd2) srcW2 = 0;
    if (srcR2 == srcEnd2) srcR2 = 0;
    *(f32 *)(dstBuf + dstW0) = out0;
    stage = __fnmsubs(damp, out0, dstVal0);
    dstW0 += 4;
    dstVal0 = *(f32 *)(dstBuf + dstR0);
    dstR0 += 4;
    dstBuf = dst[1].buffer;
    out1 = __fmadds(damp, dstVal1, stage);
    if (dstW0 == dstEnd0) dstW0 = 0;
    *(f32 *)(dstBuf + dstW1) = out1;
    stage = __fnmsubs(damp, out1, dstVal1);
    dstW1 += 4;
    if (dstR0 == dstEnd0) dstR0 = 0;
    dstVal1 = *(f32 *)(dstBuf + dstR1);
    stage *= scale;
    dstR1 += 4;
    stage = __fmadds(gain, feedback, stage);
    if (dstW1 == dstEnd1) dstW1 = 0;
    dstBuf = dst[2].buffer;
    out2 = __fmadds(damp, dstVal2, stage);
    feedback = stage;
    if (dstR1 == dstEnd1) dstR1 = 0;
    *(f32 *)(dstBuf + dstW2) = out2;
    stage = __fnmsubs(damp, out2, dstVal2);
    dstEnd2 = dst[2].endIndex;
    drySample = dry * sample;
    dstVal2 = *(f32 *)(dstBuf + dstR2);
    dstW2 += 4;
    dstR2 += 4;
    out0 = __fmadds(wet, stage, drySample);
    output = (s32)out0;
    if (dstW2 == dstEnd2) dstW2 = 0;
    if (dstR2 == dstEnd2) dstR2 = 0;
    *arg0 = output;

    channel3 = (arg2 << 1) + arg2;
    src = (AuxDelay *)(arg1 + 0xB4) + channel3;
    src[0].writeIndex = srcW0;
    src[0].readIndex = srcR0;
    src[1].writeIndex = srcW1;
    src[1].readIndex = srcR1;
    src[2].writeIndex = srcW2;
    src[2].readIndex = srcR2;
    src[0].value = srcVal0;
    src[1].value = srcVal1;
    src[2].value = srcVal2;
    dst[0].writeIndex = dstW0;
    dst[0].readIndex = dstR0;
    dst[1].writeIndex = dstW1;
    dst[1].readIndex = dstR1;
    dst[2].writeIndex = dstW2;
    dst[2].readIndex = dstR2;
    dst[0].value = dstVal0;
    dst[1].value = dstVal1;
    dst[2].value = dstVal2;
    *(f32 *)(arg1 + arg2 * 4 + 0x190) = feedback;
}
#pragma use_lmw_stmw on
#pragma pop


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
