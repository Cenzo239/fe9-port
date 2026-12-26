// Segment 0x8025a3a4-0x8025c99c of fepor unit text_80259E40 (tools/carve.py).
// Cut from fepor-decomp unit auto__text_80256000.c (tools/cut_fepor.py).
/* Functions from 0x8022CD68 to 0x80267A7C, found by decomp-toolkit. */
#include "common.h"

static inline void Sound_InitDelayAt(u8 *record, s32 offset, s32 samples) {
    void *fn_802637A4(s32);
    void *memset(void *, s32, u32);
    extern const f32 lbl_8036C3A8;
    s32 length = samples + 2;
    s32 size = length * 4;
    *(s32 *)(record + offset + 8) = size;
    *(void **)(record + offset + 12) = fn_802637A4(size);
    memset(*(void **)(record + offset + 12), 0, size);
    *(f32 *)(record + offset + 16) = lbl_8036C3A8;
    *(s32 *)(record + offset + 4) = *(s32 *)(record + offset) - (length >> 1) * 4;
    while (*(s32 *)(record + offset + 4) < 0)
        *(s32 *)(record + offset + 4) += *(s32 *)(record + offset + 8);
}

static inline s32 Sound_ClampMix(s32 value) {
    if (value > 0x7FFFFF) return 0x7FFFFF;
    if (value < -0x7FFFFF) return -0x7FFFFF;
    return value;
}
static inline void Sound_SetPanPair(u8 *entry, u16 left, u16 right) {
    *(u16 *)(entry + 0xD0) = left;
    *(u16 *)(entry + 0xD2) = right;
    *(u32 *)(entry + 0x24) |= 0x200;
}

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
    typedef struct { u8 prev, next; u16 one; } FreeNode;
    typedef struct { u16 pad, val; } ZeroNode;
    typedef struct {
        u8 p0[0x800];
        ZeroNode zeros[0x40];
        u8 p1[0x100];
        u8 p2[0x400];
        FreeNode nodes[0x100];
    } SoundBuf;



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

typedef struct SoundVoiceParams { u32 words[8]; } SoundVoiceParams;
typedef struct SoundHwVoice { u8 pad0[0x18]; u32 field18, field1C, field20; u32 flags[19]; u16 field70, field72; SoundVoiceParams params; u8 pad94[0x10]; u8 fieldA4; u8 padA5[0x13]; u32 fieldB8, fieldBC; u16 fieldC0, fieldC2; u32 fieldC4; u8 padC8[0x20]; u8 fieldE8, fieldE9, fieldEA, fieldEB; u8 padEC[8]; u32 fieldF4; } SoundHwVoice;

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

/* The structure being used in functions in this file - assumed based on offset 0xF4*/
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
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
s32 fn_802562A0(u8 arg0, u8 arg1, s32 arg2, u8 arg3);
#pragma pop
s32 fn_80256628(u8 a,u8 b,s32 c,u8 d);
#pragma global_optimizer on
s32 fn_80256738(u8 arg0, u8 arg1, s32 arg2, u8 arg3, s32 *out);
#pragma push
#pragma dont_inline on
#pragma global_optimizer off
void fn_802567B0(void *arg0);
#pragma pop
#pragma global_optimizer reset
#pragma dont_inline reset
static inline void Sound_InitSlotLists(SoundBuf *base, u8 *sound) {
    extern u16 lbl_80368A4C;
    extern u8 lbl_80368A4E, lbl_80368A4F, lbl_80368A50, lbl_80368A51;
    u32 i;
    

    for (i = 0; i < sound[0x210]; i++) {
        base->nodes[i].prev = (u8)(i - 1);
        base->nodes[i].next = (u8)(i + 1);
        base->nodes[i].one = 1;
    }
    base->nodes[0].prev = 0xFF;
    lbl_80368A51 = 0;
    base->nodes[sound[0x210] - 1].next = 0xFF;
    lbl_80368A50 = (u8)(sound[0x210] - 1);
    for (i = 0; i < sound[0x210]; i++) base->zeros[i].val = 0;
    for (i = 0; i < 256; i++) base->p1[i] = 0xFF;
    lbl_80368A4F = 0;
    lbl_80368A4C = 0xFFFF;
    lbl_80368A4E = 0;
}

void fn_80256974(void);
#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
s32 fn_80256C14(u8 arg0);
#pragma pop
#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
#pragma dont_inline on
#pragma global_optimizer off
void fn_80256DD8(int arg0);
#pragma pop

#pragma push
#pragma global_optimizer off
#pragma opt_lifetimes off
void fn_80256FF0(Fn80256FF0Arg arg0);
#pragma pop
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
#pragma push
#pragma optimization_level 3
s32 fn_802590E0(void);
#pragma pop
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
#pragma push
#pragma optimization_level 4
void fn_80259E40(void *arg0, void *arg1);
#pragma push
#pragma optimization_level 4
void fn_8025A14C(void **arr, s32 lo, s32 hi);
#pragma pop
#pragma use_lmw_stmw off
/* DSP ADPCM address of sample s: 8-byte frames of 14 samples, two header nibbles per frame */
#define FN_8025A3A4_ADPCM_NIBBLE(s) (((s) / 14) * 16 + 2 + (s) % 14)

#if TARGET_PC
extern "C" void fe9_musyx_check_voices(void); /* musyx_fx.cpp */
#endif
void fn_8025A3A4(void *arg0, u32 arg1)
{
    void fn_80259E40(void *, void *);
    s32 fn_8025C99C(void *, s32);
    void fn_8025CA80(void *);
    void DCStoreRangeNoSync(void *, u32);
    s32 fn_80257C04(void *);
    void fn_80257D7C(void *);
    void fn_80257C2C(void*, u32);
    void fn_80259CD8(void *, void *, u16);
    s32 fn_80259BE4(void *, void *, void *, u16, u16 *, u32);
    s32 fn_80257EE4(void *, u16 *, u16 *);
    void fn_80259D20(void *);
    void fn_80259D94(void *, void *, void *);
    void fn_8025A14C(void *, s32, s32);
    void DCFlushRange(void *, u32);
    void DCFlushRangeNoSync(void *, u32);
    void *memset(void *, s32, u32);

    extern u8 *lbl_80368A88;
    extern u8 lbl_8035B838[];
    extern u8 lbl_80368AD1;
    extern u8 lbl_80368AD3;
    extern u8 lbl_80368AD4;
    extern u8 lbl_8035BE18[];
    extern u16 lbl_80283088[];
    extern u16 lbl_80283068[];
    extern u16 lbl_802A1BC0[];
    extern u8 lbl_802A0180[];
    extern u32 lbl_80368A6C;
    extern u8 *lbl_80368A80;
    extern u8 *lbl_80368A78;
    extern u8 *lbl_80368A7C;
    extern void *lbl_80368A70;
    extern u16 lbl_80368A74;
    extern u16 lbl_80368A84;
    extern u32 lbl_80368A8C;
    extern u32 lbl_80368A90;
    extern u32 lbl_80368A98;
    extern u32 lbl_80368A68;

    u8 * volatile studioBase;
    u8 *studio;
    u8 *voice;
    u8 *next;
    u8 *dsp;
    u8 *aux;
    u8 *info;
    u8 *data;
    u8 *cmd;
    u8 *savedVoice;
    u8 **sortedEnd;
    u8 *otherStudio;
    u8 *otherVoice;
    u8 *otherNext;
    u32 otherIdx;
    u32 tick;
    u32 tmp;
    u32 len;
    u32 flags;
    u32 addr;
    u32 addr2;
    u32 count;
    u32 i;
    u32 j;
    u32 k;
    u32 rate;
    u32 sampleLength;
    u32 sampleOffset;
    s32 value;
    s32 changed;
    s32 result;
    volatile u32 needMore;
    volatile u32 hasDspCommands;
    u8 *previousDsp;
    u16 steps[5];
    u16 adsrB;
    u16 adsrA;
    u16 lastB;
    volatile u8 studioIdx;
    u32 loopStart;
    u32 loopEnd;
    u8 stage;
    u8 bit;

#if TARGET_PC
    fe9_musyx_check_voices();
#endif
    aux = lbl_80368A88;
    lbl_80368A6C = 0;
    lbl_80368A80 = aux;
    lbl_80368A78 = aux;
    lbl_80368A7C = aux + 0x180;
    if (arg1 < 0xC8) {
        tick = 0x28BE;
    } else {
        tick = (arg1 - 0xC8) * ((*(volatile u32 *)0x800000F8 / 400) / 5000) + 0x28BE;
    }
    if (lbl_80368A90 != 0) tick += 0xAFC8;
    if (lbl_80368A8C != 0) tick += 0xBB8;
    steps[0] = 0;
    studioBase = lbl_8035B838;

    for (studioIdx = 0; studioIdx < lbl_80368AD1; ++studioIdx) {
        studio = studioBase + (u32)studioIdx * 0xBC;
        if (studio[0x50] != 1) continue;
        dsp = *(u8 **)studio;

        voice = *(u8 **)(studio + 0x48);
        while (voice != 0) {
            next = *(u8 **)(voice + 0xC);
            if (voice[0xF1] != 0 || (*(u32 *)(voice + 0x24) & 0x20) != 0) {
                fn_80259E40(studio, voice);
                if ((u32)(*(u32 *)(voice + 0xEC) + 0x10000) != 0xFFFFU)
                    fn_8025C99C(voice, 3);
                if (voice[0xF0] != 1 || voice[0xF2] != 0) {
                    fn_8025CA80(voice);
                    voice[0xF2] = 0;
                }
            }
            voice = next;
        }
        for (voice = *(u8 **)(studio + 0x4C); voice != 0; voice = *(u8 **)(voice + 0x14)) {
            fn_80259E40(studio, voice);
        }
        *(u32 *)(studio + 0x4C) = 0;
if ((u32)(lbl_80368A80 + 6) > (u32)(lbl_80368A7C - 8)) {
    *(u16 *)lbl_80368A80 = 0xD;
    *(u16 *)(lbl_80368A80 + 2) = (u16)((u32)lbl_80368A7C >> 16);
    *(u16 *)(lbl_80368A80 + 4) = (u16)(u32)lbl_80368A7C;
    len = ((u32)(lbl_80368A80 + 8) - (u32)lbl_80368A78 + 3) & 0xFFFCU;
    if (lbl_80368A6C != 0) {
        *(u16 *)(u32)(lbl_80368A6C + 6) = (u16)len;
        DCStoreRangeNoSync(lbl_80368A70, lbl_80368A74);
    } else {
        lbl_80368A84 = (u16)len;
    }
    lbl_80368A6C = (u32)lbl_80368A80;
    lbl_80368A74 = (u16)len;
    lbl_80368A70 = lbl_80368A78;
    lbl_80368A80 = lbl_80368A7C;
    lbl_80368A78 = lbl_80368A7C;
    lbl_80368A7C += 0x180;
}
*(u16 *)lbl_80368A80 = 0;
*(u16 *)(lbl_80368A80 + 2) = (u16)(*(u32 *)studio >> 16);
*(u16 *)(lbl_80368A80 + 4) = (u16)*(u32 *)studio;
lbl_80368A80 += 6;
tick += 0x2C62;
for (i = 0; i < studio[0x52]; ++i) {
if ((u32)(lbl_80368A80 + 12) > (u32)(lbl_80368A7C - 8)) {
    *(u16 *)lbl_80368A80 = 0xD;
    *(u16 *)(lbl_80368A80 + 2) = (u16)((u32)lbl_80368A7C >> 16);
    *(u16 *)(lbl_80368A80 + 4) = (u16)(u32)lbl_80368A7C;
    len = ((u32)(lbl_80368A80 + 8) - (u32)lbl_80368A78 + 3) & 0xFFFCU;
    if (lbl_80368A6C != 0) {
        *(u16 *)(u32)(lbl_80368A6C + 6) = (u16)len;
        DCStoreRangeNoSync(lbl_80368A70, lbl_80368A74);
    } else {
        lbl_80368A84 = (u16)len;
    }
    lbl_80368A6C = (u32)lbl_80368A80;
    lbl_80368A74 = (u16)len;
    lbl_80368A70 = lbl_80368A78;
    lbl_80368A80 = lbl_80368A7C;
    lbl_80368A78 = lbl_80368A7C;
    lbl_80368A7C += 0x180;
}
    *(u16 *)lbl_80368A80 = 1;
    *(u16 *)(lbl_80368A80 + 2) = (u16)(*(u32 *)(lbl_8035B838 + studio[0x58 + i * 12] * 0xBC + 0x28 + ((lbl_80368AD4 ^ 1) << 2)) >> 16);
    *(u16 *)(lbl_80368A80 + 4) = (u16)*(u32 *)(lbl_8035B838 + studio[0x58 + i * 12] * 0xBC + 0x28 + ((lbl_80368AD4 ^ 1) << 2));
    *(u16 *)(lbl_80368A80 + 6) = *(u16 *)(studio + 0x5A + i * 12);
    *(u16 *)(lbl_80368A80 + 8) = *(u16 *)(studio + 0x5C + i * 12);
    *(u16 *)(lbl_80368A80 + 10) = *(u16 *)(studio + 0x5E + i * 12);
    lbl_80368A80 += 12;
    tick += 0x294D;
}

count = 0;
voice = *(u8 **)(studio + 0x48);
while (voice != 0) {
    ((void **)lbl_8035BE18)[count++] = voice;
    voice = *(u8 **)(voice + 0xC);
}
#if TARGET_PC
/* draft: (arr, lo, hi) like the console call (r4 = 0, r5 = count - 1) */
fn_8025A14C(lbl_8035BE18, 0, (s32)count - 1);
#else
fn_8025A14C(lbl_8035BE18, (s32)count - 1, 0);
#endif
hasDspCommands = 0;
previousDsp = 0;
sortedEnd = (u8 **)lbl_8035BE18 + count;
while (count != 0) {
    voice = sortedEnd[-1];
    if (voice[0xF0] == 0) goto nextSortedVoice;
    dsp = *(u8 **)voice;
    steps[1] = 0;
    steps[2] = 0;
    steps[3] = 0;
    steps[4] = 0;

    if (voice[0xF0] == 1) {
        *(u32 *)(voice + 0xEC) = (u32)-1;
        *(u16 *)(dsp + 0x66) = 0x8000;
        if (fn_80257C04(voice + 0xA4) != 0) {
            fn_8025C99C(voice, 0);
            fn_8025CA80(voice);
            goto nextSortedVoice;
        }
        *(u32 *)(voice + 0xEC) = (u32)-1;
        if (voice[0x90] >= 5 && voice[0x90] < 7) {
            *(u32 *)(voice + 0x98) = 0;
            *(u32 *)(voice + 0xEC) = (u32)fn_8025C99C(voice, 2);
            if (*(u32 *)(voice + 0x98) == 0) {
                fn_8025C99C(voice, 1);
                fn_8025CA80(voice);
                goto nextSortedVoice;
            }
        }
    *(u16 *)(dsp + 0xAA) = 0;
    *(u16 *)(dsp + 0xAC) = 0;
    *(u16 *)(dsp + 0xAE) = 0;
    *(u16 *)(dsp + 0xB0) = 0;
    *(u16 *)(dsp + 0xB2) = 0;
    if ((*(u32 *)(voice + 0xF4) & 0x80000000U) != 0) {
        memset(*(void **)(voice + 8), 0, 0x40);
        DCFlushRange(*(void **)(voice + 8), 0x40);
        *(u16 *)(dsp + 0x40) = *(u16 *)(voice + 0xD0);
        *(u16 *)(dsp + 0x3C) = *(u16 *)(voice + 0xD0);
        *(u16 *)(dsp + 0x42) = *(u16 *)(voice + 0xD2);
        *(u16 *)(dsp + 0x3E) = *(u16 *)(voice + 0xD2);
        *(u16 *)(dsp + 0x36) = 1;
    } else {
        *(u16 *)(dsp + 0x36) = 0;
    }
/* DSP voice sample-format setup. */
switch (voice[0x90]) {
case 0:
case 4:
case 5:
    *(u16 *)(dsp + 0x70) = 0;
    *(u16 *)(dsp + 0x9E) = 0;
    *(u16 *)(dsp + 0xA4) = 0;
    *(u16 *)(dsp + 0xA2) = 0;
    data = *(u8 **)(voice + 0x7C);
    *(u16 *)(dsp + 0xA0) = data[2];
        *(u16 *)(dsp + 0x7E) = *(s16 *)(data + 0x8);
    *(u16 *)(dsp + 0x80) = *(s16 *)(data + 0xA);
    *(u16 *)(dsp + 0x82) = *(s16 *)(data + 0xC);
    *(u16 *)(dsp + 0x84) = *(s16 *)(data + 0xE);
    *(u16 *)(dsp + 0x86) = *(s16 *)(data + 0x10);
    *(u16 *)(dsp + 0x88) = *(s16 *)(data + 0x12);
    *(u16 *)(dsp + 0x8A) = *(s16 *)(data + 0x14);
    *(u16 *)(dsp + 0x8C) = *(s16 *)(data + 0x16);
    *(u16 *)(dsp + 0x8E) = *(s16 *)(data + 0x18);
    *(u16 *)(dsp + 0x90) = *(s16 *)(data + 0x1A);
    *(u16 *)(dsp + 0x92) = *(s16 *)(data + 0x1C);
    *(u16 *)(dsp + 0x94) = *(s16 *)(data + 0x1E);
    *(u16 *)(dsp + 0x96) = *(s16 *)(data + 0x20);
    *(u16 *)(dsp + 0x98) = *(s16 *)(data + 0x22);
    *(u16 *)(dsp + 0x9A) = *(s16 *)(data + 0x24);
    *(u16 *)(dsp + 0x9C) = *(s16 *)(data + 0x26);
    *(u32 *)(voice + 0xE0) = 0;
    *(u32 *)(voice + 0xDC) = 0;
    sampleOffset = *(u32 *)(voice + 0x78) * 2;
    sampleLength = sampleOffset + 2;
    if (voice[0x90] == 4 || voice[0x90] == 5) {
        *(u16 *)(dsp + 0x10) = 1;
    } else {
        *(u16 *)(dsp + 0xB8) = *(s16 *)(data + 4);
        *(u16 *)(dsp + 0xB6) = *(s16 *)(data + 6);
        *(u16 *)(dsp + 0xB4) = data[3];
        *(u16 *)(dsp + 0x10) = 0;
    }
    break;
case 1:
    *(u16 *)(dsp + 0x70) = 0;
    *(u16 *)(dsp + 0x9E) = 0;
    data = *(u8 **)(voice + 0x7C);
    value = *(u32 *)(voice + 0x80) + 13;
    j = (u32)value / 14;
    sampleLength = (j << 4) + 2;
    *(u16 *)(dsp + 0xA4) = *(s16 *)(data + 0x28 + j * 6);
    *(u16 *)(dsp + 0xA2) = *(s16 *)(data + 0x2A + j * 6);
    *(u16 *)(dsp + 0xA0) = data[0x2C + j * 6];
    *(u16 *)(dsp + 0xB8) = *(s16 *)(data + 4);
    *(u16 *)(dsp + 0xB6) = *(s16 *)(data + 6);
    *(u16 *)(dsp + 0xB4) = data[3];
        *(u16 *)(dsp + 0x7E) = *(s16 *)(data + 0x8);
    *(u16 *)(dsp + 0x80) = *(s16 *)(data + 0xA);
    *(u16 *)(dsp + 0x82) = *(s16 *)(data + 0xC);
    *(u16 *)(dsp + 0x84) = *(s16 *)(data + 0xE);
    *(u16 *)(dsp + 0x86) = *(s16 *)(data + 0x10);
    *(u16 *)(dsp + 0x88) = *(s16 *)(data + 0x12);
    *(u16 *)(dsp + 0x8A) = *(s16 *)(data + 0x14);
    *(u16 *)(dsp + 0x8C) = *(s16 *)(data + 0x16);
    *(u16 *)(dsp + 0x8E) = *(s16 *)(data + 0x18);
    *(u16 *)(dsp + 0x90) = *(s16 *)(data + 0x1A);
    *(u16 *)(dsp + 0x92) = *(s16 *)(data + 0x1C);
    *(u16 *)(dsp + 0x94) = *(s16 *)(data + 0x1E);
    *(u16 *)(dsp + 0x96) = *(s16 *)(data + 0x20);
    *(u16 *)(dsp + 0x98) = *(s16 *)(data + 0x22);
    *(u16 *)(dsp + 0x9A) = *(s16 *)(data + 0x24);
    *(u16 *)(dsp + 0x9C) = *(s16 *)(data + 0x26);
    *(u32 *)(voice + 0xDC) = j * 14;
    sampleOffset = *(u32 *)(voice + 0x78) << 1;
    sampleLength += sampleOffset;
    *(u32 *)(voice + 0xE0) = 0;
    break;
case 3:
    *(u16 *)(dsp + 0x70) = 0x19;
    *(u16 *)(dsp + 0x9E) = 0x100;
        *(u16 *)(dsp + 0x7E) = 0;
    *(u16 *)(dsp + 0x80) = 0;
    *(u16 *)(dsp + 0x82) = 0;
    *(u16 *)(dsp + 0x84) = 0;
    *(u16 *)(dsp + 0x86) = 0;
    *(u16 *)(dsp + 0x88) = 0;
    *(u16 *)(dsp + 0x8A) = 0;
    *(u16 *)(dsp + 0x8C) = 0;
    *(u16 *)(dsp + 0x8E) = 0;
    *(u16 *)(dsp + 0x90) = 0;
    *(u16 *)(dsp + 0x92) = 0;
    *(u16 *)(dsp + 0x94) = 0;
    *(u16 *)(dsp + 0x96) = 0;
    *(u16 *)(dsp + 0x98) = 0;
    *(u16 *)(dsp + 0x9A) = 0;
    *(u16 *)(dsp + 0x9C) = 0;
    sampleOffset = *(u32 *)(voice + 0x78);
    sampleLength = *(u32 *)(voice + 0x80) + sampleOffset;
    *(u32 *)(voice + 0xDC) = *(u32 *)(voice + 0x80);
    *(u32 *)(voice + 0xE0) = 0;
    break;
case 2:
case 6:
    *(u16 *)(dsp + 0x70) = 0xA;
    *(u16 *)(dsp + 0x9E) = 0x800;
        *(u16 *)(dsp + 0x7E) = 0;
    *(u16 *)(dsp + 0x80) = 0;
    *(u16 *)(dsp + 0x82) = 0;
    *(u16 *)(dsp + 0x84) = 0;
    *(u16 *)(dsp + 0x86) = 0;
    *(u16 *)(dsp + 0x88) = 0;
    *(u16 *)(dsp + 0x8A) = 0;
    *(u16 *)(dsp + 0x8C) = 0;
    *(u16 *)(dsp + 0x8E) = 0;
    *(u16 *)(dsp + 0x90) = 0;
    *(u16 *)(dsp + 0x92) = 0;
    *(u16 *)(dsp + 0x94) = 0;
    *(u16 *)(dsp + 0x96) = 0;
    *(u16 *)(dsp + 0x98) = 0;
    *(u16 *)(dsp + 0x9A) = 0;
    *(u16 *)(dsp + 0x9C) = 0;
    sampleOffset = *(u32 *)(voice + 0x78) >> 1;
    sampleLength = *(u32 *)(voice + 0x80) + sampleOffset;
    *(u32 *)(voice + 0xDC) = *(u32 *)(voice + 0x80);
    *(u32 *)(voice + 0xE0) = 0;
    if (voice[0x90] == 6) *(u16 *)(dsp + 0x10) = 1;
    break;
default:
    sampleOffset = 0;
    sampleLength = 0;
    break;
}
*(u16 *)(dsp + 0x7A) = (u16)(sampleLength >> 16);
*(u16 *)(dsp + 0x7C) = (u16)sampleLength;
*(u32 *)(voice + 0x20) = sampleLength;
if (*(u32 *)(voice + 0x8C) != 0) {
    /* looped sample: loop start / end addresses (ADPCM in nibbles, PCM8 in bytes, PCM16 in samples) */
    *(u16 *)(dsp + 0x6E) = 1;
    switch (voice[0x90]) {
    case 0:
    case 1:
    case 4:
        loopStart = sampleOffset + FN_8025A3A4_ADPCM_NIBBLE(*(u32 *)(voice + 0x88));
        loopEnd = sampleOffset + FN_8025A3A4_ADPCM_NIBBLE(*(u32 *)(voice + 0x88) + *(u32 *)(voice + 0x8C) - 1);
        break;
    case 5:
        tmp = *(u32 *)(voice + 0x88) + *(u32 *)(voice + 0x8C) - 1;
        voice[0x9C] = 0;
        loopStart = (*(u32 *)(voice + 0x94) << 1) + 2;
        loopEnd = sampleOffset + FN_8025A3A4_ADPCM_NIBBLE(tmp);
        break;
    case 6:
        loopEnd = *(u32 *)(voice + 0x88) + (*(u32 *)(voice + 0x8C) + sampleOffset - 1);
        loopStart = *(u32 *)(voice + 0x94) >> 1;
        voice[0x9C] = 0;
        break;
    default:
        loopStart = sampleOffset + *(u32 *)(voice + 0x88);
        loopEnd = *(u32 *)(voice + 0x8C) + (loopStart - 1);
        break;
    }
    *(u16 *)(dsp + 0x72) = (u16)(loopStart >> 16);
    *(u16 *)(dsp + 0x74) = (u16)loopStart;
    *(u16 *)(dsp + 0x76) = (u16)(loopEnd >> 16);
    *(u16 *)(dsp + 0x78) = (u16)loopEnd;
    *(u16 *)(dsp + 0xC2) = 0;
} else {
    /* one-shot sample: the loop points the DSP needs anyway (start from lbl_80368A68, end = last sample) */
    *(u16 *)(dsp + 0x6E) = 0;
    switch (voice[0x90]) {
    case 0:
    case 1:
    case 4:
    case 5:
        loopStart = (lbl_80368A68 << 1) + 2;
        loopEnd = sampleOffset + FN_8025A3A4_ADPCM_NIBBLE(*(u32 *)(voice + 0x84) - 1);
        break;
    case 3:
        loopStart = lbl_80368A68;
        loopEnd = sampleOffset + (*(u32 *)(voice + 0x84) - 1);
        break;
    case 2:
    case 6:
        loopEnd = sampleOffset + (*(u32 *)(voice + 0x84) - 1);
        loopStart = lbl_80368A68 >> 1;
        break;
    }
    /* formats above 6 do not occur; the original writes whatever the registers hold */
    *(u16 *)(dsp + 0x72) = (u16)(loopStart >> 16);
    *(u16 *)(dsp + 0x74) = (u16)loopStart;
    *(u16 *)(dsp + 0x76) = (u16)(loopEnd >> 16);
    *(u16 *)(dsp + 0x78) = (u16)loopEnd;
}
*(u16 *)(dsp + 8) = *(u16 *)(voice + 0xCC);
*(u16 *)(dsp + 10) = *(u16 *)(voice + 0xCE);
*(u16 *)(dsp + 0xBA) = (u16)(voice[0xD4] != 0);
if (voice[0xD4] != 0) {
    *(u16 *)(dsp + 0xBE) = *(u16 *)(voice + 0xD6);
    *(u16 *)(dsp + 0xC0) = *(u16 *)(voice + 0xD8);
    *(u16 *)(dsp + 0xBC) = 0;
}
stage = voice[0xDA];
*(u16 *)(dsp + 0xE) = (u16)(stage == 0);
*(u16 *)(voice + 0x5E) = *(u16 *)(voice + 0x4C);
*(u16 *)(dsp + 0x12) = *(u16 *)(voice + 0x4C);
*(u16 *)(voice + 0x60) = *(u16 *)(voice + 0x4E);
*(u16 *)(dsp + 0x16) = *(u16 *)(voice + 0x4E);
*(u16 *)(voice + 0x62) = *(u16 *)(voice + 0x50);
*(u16 *)(dsp + 0x2E) = *(u16 *)(voice + 0x50);
*(u16 *)(voice + 0x64) = *(u16 *)(voice + 0x52);
*(u16 *)(dsp + 0x1A) = *(u16 *)(voice + 0x52);
*(u16 *)(voice + 0x66) = *(u16 *)(voice + 0x54);
*(u16 *)(dsp + 0x1E) = *(u16 *)(voice + 0x54);
*(u16 *)(voice + 0x68) = *(u16 *)(voice + 0x56);
*(u16 *)(dsp + 0x32) = *(u16 *)(voice + 0x56);
*(u16 *)(dsp + 0xC) = 0;
if ((*(u16 *)(dsp + 0x12) | *(u16 *)(dsp + 0x16)) != 0)
    *(u16 *)(dsp + 0xC) |= 3;
if ((*(u16 *)(dsp + 0x1A) | *(u16 *)(dsp + 0x1E)) != 0)
    *(u16 *)(dsp + 0xC) |= 0x30;
if (*(u16 *)(dsp + 0x32) != 0)
    *(u16 *)(dsp + 0xC) |= 0x80;
*(u16 *)(voice + 0x6A) = *(u16 *)(voice + 0x58);
*(u16 *)(dsp + 0x22) = *(u16 *)(voice + 0x58);
*(u16 *)(voice + 0x6C) = *(u16 *)(voice + 0x5A);
*(u16 *)(dsp + 0x26) = *(u16 *)(voice + 0x5A);
*(u16 *)(voice + 0x6E) = *(u16 *)(voice + 0x5C);
*(u16 *)(dsp + 0x2A) = *(u16 *)(voice + 0x5C);
*(u16 *)(dsp + 0x14) = 0;
*(u16 *)(dsp + 0x18) = 0;
*(u16 *)(dsp + 0x30) = 0;
*(u16 *)(dsp + 0x1C) = 0;
*(u16 *)(dsp + 0x20) = 0;
*(u16 *)(dsp + 0x34) = 0;
*(u16 *)(dsp + 0x24) = 0;
*(u16 *)(dsp + 0x28) = 0;
*(u16 *)(dsp + 0x2C) = 0;
if (*(u32 *)(studio + 0x54) == 0) {
    if ((*(u16 *)(dsp + 0x22) | *(u16 *)(dsp + 0x26)) != 0)
        *(u16 *)(dsp + 0xC) |= 0x600;
    if (*(u16 *)(dsp + 0x2E) != 0)
        *(u16 *)(dsp + 0xC) |= 4;
    if (*(u16 *)(dsp + 0x32) != 0)
        *(u16 *)(dsp + 0xC) |= 0x80;
    if (*(u16 *)(dsp + 0x2A) != 0)
        *(u16 *)(dsp + 0xC) |= 0x1000;
} else {
    *(u16 *)(dsp + 0xC) |= 0x4000;
    if ((*(u16 *)(dsp + 0x22) | *(u16 *)(dsp + 0x26)) != 0)
        *(u16 *)(dsp + 0xC) |= 0x600;
    if (*(u16 *)(dsp + 0x32) != 0)
        *(u16 *)(dsp + 0xC) |= 0x80;
}
voice[0xF0] = 2;
needMore = 1;
    } else {
/* Update an already-started hardware voice. */
if (voice[0x90] == 4 || voice[0x90] == 5) {
    *(u16 *)(dsp + 0xB4) = voice[0xA0];
    if (voice[0x90] == 5 && voice[0x9C] == 0 && *(u16 *)(dsp + 0xC2) != 0) {
        tmp = *(u32 *)(voice + 0x98) - 1;
        *(u32 *)(voice + 0x78) = *(u32 *)(voice + 0x94);
        addr = (*(u32 *)(voice + 0x94) << 1) + FN_8025A3A4_ADPCM_NIBBLE(tmp);
        *(u16 *)(dsp + 0x76) = (u16)(addr >> 16);
        *(u16 *)(dsp + 0x78) = (u16)addr;
        voice[0x9C] = 1;
    }
} else if (voice[0x90] == 6 && voice[0x9C] == 0 && *(u16 *)(dsp + 0xC2) != 0) {
    addr = *(u32 *)(voice + 0x98) + (*(u32 *)(voice + 0x94) >> 1) - 1;
    *(u32 *)(voice + 0x78) = *(u32 *)(voice + 0x94);
    *(u16 *)(dsp + 0x76) = (u16)(addr >> 16);
    *(u16 *)(dsp + 0x78) = (u16)addr;
    voice[0x9C] = 1;
}
if (*(u32 *)(voice + 0x8C) == 0 && *(u32 *)(voice + 0xDC) >= *(u32 *)(voice + 0x84)) {
    fn_8025C99C(voice, 0);
    fn_8025CA80(voice);
    goto nextSortedVoice;
}
if ((*(u32 *)(voice + 0x24) & 0x10) != 0 && fn_80257C04(voice + 0xA4) != 0) {
    fn_8025C99C(voice, 0);
    fn_8025CA80(voice);
    goto nextSortedVoice;
}
if ((*(u32 *)(voice + 0x24) & 1) != 0) {
    fn_80259CD8(dsp + 0x14, voice + 0x5E, *(u16 *)(voice + 0x4C));
    fn_80259CD8(dsp + 0x18, voice + 0x60, *(u16 *)(voice + 0x4E));
    fn_80259CD8(dsp + 0x30, voice + 0x62, *(u16 *)(voice + 0x50));
    if ((*(u16 *)(dsp + 0x14) | *(u16 *)(dsp + 0x18)) != 0)
        *(u16 *)(dsp + 0xC) |= 0xB;
    else if ((*(u16 *)(dsp + 0x12) | *(u16 *)(dsp + 0x16)) != 0)
        *(u16 *)(dsp + 0xC) |= 3;
    else
        *(u16 *)(dsp + 0xC) &= ~3;
    if (*(u32 *)(studio + 0x54) == 0) {
        if (*(u16 *)(dsp + 0x30) != 0)
            *(u16 *)(dsp + 0xC) |= 0xC;
        else if (*(u16 *)(dsp + 0x2E) != 0)
            *(u16 *)(dsp + 0xC) |= 4;
        else
            *(u16 *)(dsp + 0xC) &= ~4;
    } else {
        *(u16 *)(dsp + 0xC) &= ~4;
    }
} else {
    if ((*(u16 *)(dsp + 0xC) & 3) != 0) {
        changed = fn_80259BE4(dsp + 0x12, dsp + 0x14, voice + 0x5E,
                                       *(u16 *)(voice + 0x4C), steps, 1);
        changed |= fn_80259BE4(dsp + 0x16, dsp + 0x18, voice + 0x60,
                                        *(u16 *)(voice + 0x4E), steps, 2);
        if ((changed | *(u16 *)(dsp + 0x12) | *(u16 *)(dsp + 0x16)) == 0)
            *(u16 *)(dsp + 0xC) &= ~3;
        else
            *(u16 *)(dsp + 0xC) |= 8;
    } else {
        *(u16 *)(dsp + 0x14) = 0;
        *(u16 *)(dsp + 0x18) = 0;
    }
    if ((*(u16 *)(dsp + 0xC) & 4) != 0) {
        if (*(u32 *)(studio + 0x54) == 0) {
            changed = fn_80259BE4(dsp + 0x2E, dsp + 0x30, voice + 0x62,
                                           *(u16 *)(voice + 0x50), steps, 4);
            if ((changed | *(u16 *)(dsp + 0x2E)) == 0)
                *(u16 *)(dsp + 0xC) &= ~4;
            else
                *(u16 *)(dsp + 0xC) |= 8;
        } else {
            *(u16 *)(dsp + 0xC) &= ~4;
        }
    } else {
        *(u16 *)(dsp + 0x30) = 0;
    }
}
if ((*(u32 *)(voice + 0x24) & 2) != 0) {
    fn_80259CD8(dsp + 0x1C, voice + 0x64, *(u16 *)(voice + 0x52));
    fn_80259CD8(dsp + 0x20, voice + 0x66, *(u16 *)(voice + 0x54));
    fn_80259CD8(dsp + 0x34, voice + 0x68, *(u16 *)(voice + 0x56));
    if ((*(u16 *)(dsp + 0x1C) | *(u16 *)(dsp + 0x20)) != 0)
        *(u16 *)(dsp + 0xC) |= 0x70;
    else if ((*(u16 *)(dsp + 0x1A) | *(u16 *)(dsp + 0x1E)) != 0)
        *(u16 *)(dsp + 0xC) |= 0x30;
    else
        *(u16 *)(dsp + 0xC) &= ~0x30;
    if (*(u16 *)(dsp + 0x34) != 0)
        *(u16 *)(dsp + 0xC) |= 0x180;
    else if (*(u16 *)(dsp + 0x32) != 0)
        *(u16 *)(dsp + 0xC) |= 0x80;
    else
        *(u16 *)(dsp + 0xC) &= ~0x80;
} else {
    if ((*(u16 *)(dsp + 0xC) & 0x30) != 0) {
        changed = fn_80259BE4(dsp + 0x1A, dsp + 0x1C, voice + 0x64,
                                       *(u16 *)(voice + 0x52), steps, 8);
        changed |= fn_80259BE4(dsp + 0x1E, dsp + 0x20, voice + 0x66,
                                        *(u16 *)(voice + 0x54), steps, 0x10);
        if ((changed | *(u16 *)(dsp + 0x1A) | *(u16 *)(dsp + 0x1E)) == 0)
            *(u16 *)(dsp + 0xC) &= ~0x30;
        else
            *(u16 *)(dsp + 0xC) |= 0x40;
    } else {
        *(u16 *)(dsp + 0x1C) = 0;
        *(u16 *)(dsp + 0x20) = 0;
    }
    if ((*(u16 *)(dsp + 0xC) & 0x80) != 0) {
        changed = fn_80259BE4(dsp + 0x32, dsp + 0x34, voice + 0x68,
                                       *(u16 *)(voice + 0x56), steps, 0x20);
        if ((changed | *(u16 *)(dsp + 0x32)) == 0)
            *(u16 *)(dsp + 0xC) &= ~0x80;
        else
            *(u16 *)(dsp + 0xC) |= 0x100;
    } else {
        *(u16 *)(dsp + 0x34) = 0;
    }
}
if ((*(u32 *)(voice + 0x24) & 4) != 0) {
    if (*(u32 *)(studio + 0x54) == 0) {
        fn_80259CD8(dsp + 0x24, voice + 0x6A, *(u16 *)(voice + 0x58));
        fn_80259CD8(dsp + 0x28, voice + 0x6C, *(u16 *)(voice + 0x5A));
        fn_80259CD8(dsp + 0x2C, voice + 0x6E, *(u16 *)(voice + 0x5C));
        if ((*(u16 *)(dsp + 0x24) | *(u16 *)(dsp + 0x28)) != 0)
            *(u16 *)(dsp + 0xC) |= 0xE00;
        else if ((*(u16 *)(dsp + 0x22) | *(u16 *)(dsp + 0x26)) != 0)
            *(u16 *)(dsp + 0xC) |= 0x600;
        else
            *(u16 *)(dsp + 0xC) &= ~0x600;
        if (*(u16 *)(dsp + 0x2C) != 0)
            *(u16 *)(dsp + 0xC) |= 0x3000;
        else if (*(u16 *)(dsp + 0x2A) != 0)
            *(u16 *)(dsp + 0xC) |= 0x1000;
        else
            *(u16 *)(dsp + 0xC) &= ~0x1000;
    } else {
        fn_80259CD8(dsp + 0x24, voice + 0x6A, *(u16 *)(voice + 0x58));
        fn_80259CD8(dsp + 0x28, voice + 0x6C, *(u16 *)(voice + 0x5A));
        if ((*(u16 *)(dsp + 0x24) | *(u16 *)(dsp + 0x28)) != 0)
            *(u16 *)(dsp + 0xC) |= 0x4E00;
        else if ((*(u16 *)(dsp + 0x22) | *(u16 *)(dsp + 0x26) |
                  *(u16 *)(dsp + 0x32) | *(u16 *)(dsp + 0x34)) != 0)
            *(u16 *)(dsp + 0xC) |= 0x4600;
        else
            *(u16 *)(dsp + 0xC) &= ~0x4600;
    }
} else {
    if (*(u32 *)(studio + 0x54) == 0) {
        if ((*(u16 *)(dsp + 0xC) & 0x600) != 0) {
            changed = fn_80259BE4(dsp + 0x22, dsp + 0x24, voice + 0x6A,
                                           *(u16 *)(voice + 0x58), steps, 0x40);
            changed |= fn_80259BE4(dsp + 0x26, dsp + 0x28, voice + 0x6C,
                                            *(u16 *)(voice + 0x5A), steps, 0x80);
            if ((changed | *(u16 *)(dsp + 0x22) | *(u16 *)(dsp + 0x26)) == 0)
                *(u16 *)(dsp + 0xC) &= ~0x600;
            else
                *(u16 *)(dsp + 0xC) |= 0x800;
        } else {
            *(u16 *)(dsp + 0x24) = 0;
            *(u16 *)(dsp + 0x28) = 0;
        }
        if ((*(u16 *)(dsp + 0xC) & 0x1000) != 0) {
            changed = fn_80259BE4(dsp + 0x2A, dsp + 0x2C, voice + 0x6E,
                                           *(u16 *)(voice + 0x5C), steps, 0x100);
            if ((changed | *(u16 *)(dsp + 0x2A)) == 0)
                *(u16 *)(dsp + 0xC) &= ~0x1000;
            else
                *(u16 *)(dsp + 0xC) |= 0x2000;
        } else {
            *(u16 *)(dsp + 0x2C) = 0;
        }
    } else if ((*(u16 *)(dsp + 0xC) & 0x4600) != 0) {
        changed = fn_80259BE4(dsp + 0x22, dsp + 0x24, voice + 0x6A,
                                       *(u16 *)(voice + 0x58), steps, 0x40);
        changed |= fn_80259BE4(dsp + 0x26, dsp + 0x28, voice + 0x6C,
                                        *(u16 *)(voice + 0x5A), steps, 0x80);
        if ((changed | *(u16 *)(dsp + 0x22) | *(u16 *)(dsp + 0x26)) == 0)
            *(u16 *)(dsp + 0xC) &= ~0x4600;
        else
            *(u16 *)(dsp + 0xC) |= 0x800;
    } else {
        *(u16 *)(dsp + 0x24) = 0;
        *(u16 *)(dsp + 0x28) = 0;
        *(u16 *)(dsp + 0xC) |= 0x4600;
    }
}
if ((*(u32 *)(voice + 0x24) & 0x200) != 0) {
    *(u16 *)(dsp + 0x40) = *(u16 *)(voice + 0xD0);
    *(u16 *)(dsp + 0x42) = *(u16 *)(voice + 0xD2);
}
if ((*(u32 *)(voice + 0x24) & 0x100) != 0)
    *(u16 *)(dsp + 8) = *(u16 *)(voice + 0xCC);
if ((*(u32 *)(voice + 0x24) & 0x80) != 0)
    *(u16 *)(dsp + 10) = *(u16 *)(voice + 0xCE);
if ((*(u32 *)(voice + 0x24) & 0x400) != 0) {
    *(u16 *)(dsp + 0xBA) = (u16)(voice[0xD4] != 0);
    *(u16 *)(dsp + 0xBC) = 0;
}
if ((*(u32 *)(voice + 0x24) & 0x800) != 0 && voice[0xD4] != 0) {
    *(u16 *)(dsp + 0xBE) = *(u16 *)(voice + 0xD6);
    *(u16 *)(dsp + 0xC0) = *(u16 *)(voice + 0xD8);
}
*(u32 *)(voice + 0x20) = ((u32)*(u16 *)(dsp + 0x7A) << 16) | *(u16 *)(dsp + 0x7C);
        needMore = 0;
        stage = 0;
    }
    /* Five DSP volume/envelope stages; a new voice starts at stage voice[0xDA]. */
    if ((*(u32 *)(voice + 0x24 + stage * 4) & 0x40) != 0) fn_80257D7C(voice + 0xA4);
    if ((*(u32 *)(voice + 0x24 + stage * 4) & 8) != 0) {
        *(u16 *)(dsp + 0xA6) = (u16)(*(u32 *)(voice + 0x38 + stage * 4) >> 16);
        *(u16 *)(dsp + 0xA8) = (u16)*(u32 *)(voice + 0x38 + stage * 4);
        *(u32 *)(voice + 0xE4) = *(u32 *)(voice + 0x38 + stage * 4);
    }
    result = fn_80257EE4(voice + 0xA4, (u16 *)(dsp + 0x64), (u16 *)(dsp + 0x66));
    lastB = *(u16 *)(dsp + 0x66);
    *(u16 *)(dsp + 0x44) = 0;
    *(u16 *)(dsp + 0x46) = 0;
    *(u16 *)(dsp + 0x48) = 0;
    *(u16 *)(dsp + 0x4A) = 0;
    *(u16 *)(dsp + 0x4C) = 0;
    cmd = *(u8 **)(voice + 4);
    if (stage != 0) {
        *(u16 *)(cmd + 0) = 7;
        *(u16 *)(cmd + 2) = 1;
        cmd += 4;
        ++*(u16 *)(dsp + 0x44 + stage * 2);
    }
    fn_80259D20(voice);
    for (++stage; stage < 5; ++stage) {
        if (result != 0) {
            *(u16 *)(cmd + 0) = 7;
            *(u16 *)(cmd + 2) = 0;
            cmd += 4;
            ++*(u16 *)(dsp + 0x44 + stage * 2);
            fn_8025C99C(voice, 0);
            fn_8025CA80(voice);
            break;
        } else {
            /* Emit the enabled parameter update commands. */
            if (steps[stage] != 0) {
                for (bit = 0; bit < 9; ++bit) {
                    if ((steps[stage] & (1U << bit)) != 0) {
                        *(u16 *)(cmd + 0) = lbl_80283088[bit];
                        *(u16 *)(cmd + 2) = 0;
                        cmd += 4;
                        ++*(u16 *)(dsp + 0x44 + stage * 2);
                    }
                }
            }
            tmp = *(u32 *)(voice + 0x24 + stage * 4);
            if ((tmp & 0x20) != 0) {
                fn_80257C2C(voice + 0xA4, 10);
                voice[0xF1] = 1;
            } else if (voice[0xF1] == 0) {
                if ((tmp & 0x40) != 0) fn_80257D7C(voice + 0xA4);
                if ((tmp & 8) != 0) {
                    *(u16 *)(cmd + 0) = 0x53;
                    *(u16 *)(cmd + 2) = (u16)(*(u32 *)(voice + 0x38 + stage * 4) >> 16);
                    *(u16 *)(cmd + 4) = 0x54;
                    *(u16 *)(cmd + 6) = (u16)*(u32 *)(voice + 0x38 + stage * 4);
                    cmd += 8;
                    *(u16 *)(dsp + 0x44 + stage * 2) += 2;
                    *(u32 *)(voice + 0xE4) = *(u32 *)(voice + 0x38 + stage * 4);
                }
            }
            value = *(u32 *)(voice + 0xB4);
            result = fn_80257EE4(voice + 0xA4, &adsrA, &adsrB);
            if (lastB == adsrB) {
                if (value != 0) {
                    *(u16 *)(cmd + 0) = 0x32;
                    *(u16 *)(cmd + 2) = adsrA;
                    cmd += 4;
                    ++*(u16 *)(dsp + 0x44 + stage * 2);
                }
            } else {
                *(u16 *)(cmd + 0) = 0x32;
                *(u16 *)(cmd + 2) = adsrA;
                *(u16 *)(cmd + 4) = 0x33;
                *(u16 *)(cmd + 6) = adsrB;
                cmd += 8;
                *(u16 *)(dsp + 0x44 + stage * 2) += 2;
                lastB = adsrB;
            }
            fn_80259D20(voice);
        }
    }
    if (result != 0) {
        fn_8025C99C(voice, 0);
        fn_8025CA80(voice);
    }
    DCStoreRangeNoSync(*(u8 **)(voice + 4), (u32)cmd - (u32)*(u8 **)(voice + 4));

    flags = *(u16 *)(dsp + 0xC);
    tick += 0x4FE;
    tick += lbl_80283068[flags & 0xF];
#if TARGET_PC /* entry 31 lies in the byte array lbl_802830A0: 0x007F on the console, not swapped here */
    tick += ((flags >> 4) & 0x1F) == 0x1F ? 0x7F : lbl_80283068[(flags >> 4) & 0x1F];
    tick += ((flags >> 9) & 0x1F) == 0x1F ? 0x7F : lbl_80283068[(flags >> 9) & 0x1F];
#else
    tick += lbl_80283068[(flags >> 4) & 0x1F];
    tick += lbl_80283068[(flags >> 9) & 0x1F];
#endif
    if (*(u16 *)(dsp + 0xBA) == 1) tick += 0x229;
    i = *(u16 *)(dsp + 0xA6);
    if (i < 2)
        tick += *(u16 *)((u8 *)lbl_802A1BC0 + i * 6 + (*(u16 *)(dsp + 8) << 1));
    else
        tick += lbl_802A1BC0[6 + *(u16 *)(dsp + 8)];
    tick += (u32)*(u16 *)(dsp + 0x44) << 2;
    tick += (u32)*(u16 *)(dsp + 0x46) << 2;
    tick += (u32)*(u16 *)(dsp + 0x48) << 2;
    tick += (u32)*(u16 *)(dsp + 0x4A) << 2;
    tick += (u32)*(u16 *)(dsp + 0x4C) << 2;

#if TARGET_PC /* OS low memory (bus clock) in the window: no fault rebase per voice */
    rate = *(volatile u32 *)fe9_i2p(0x800000F8) / 400;
#else
    rate = *(volatile u32 *)0x800000F8 / 400;
#endif
    if (tick > rate) {
        /* out of DSP time: drop this voice and every voice still queued after it */
        if (needMore == 0 && result == 0)
            fn_80259E40(studio, voice);
        fn_8025CA80(voice);
        fn_8025C99C(voice, 1);
        {
            --sortedEnd;
            --count;
            while (count != 0) {
                if (sortedEnd[-1][0xF0] == 2)
                    fn_80259E40(studio, sortedEnd[-1]);
                fn_8025CA80(sortedEnd[-1]);
                fn_8025C99C(sortedEnd[-1], 1);
                --sortedEnd;
                --count;
            }
            /* Target also clears active queued voices in the later studios. */
            otherIdx = (u8)(studioIdx + 1);
            while (otherIdx < lbl_80368AD1) {
                otherStudio = lbl_8035B838 + (u8)otherIdx * 0xBC;
                if (otherStudio[0x50] == 1) {
                    otherVoice = *(u8 **)(otherStudio + 0x48);
                    while (otherVoice != 0) {
                        otherNext = *(u8 **)(otherVoice + 0xC);
                        if (otherVoice[0xF0] == 2)
                            fn_80259E40(otherStudio, otherVoice);
                        fn_8025CA80(otherVoice);
                        fn_8025C99C(otherVoice, 1);
                        otherVoice = otherNext;
                    }
                }
                ++otherIdx;
            }
            break;
        }
    }

if (previousDsp == 0) {
if ((u32)(lbl_80368A80 + 6) > (u32)(lbl_80368A7C - 8)) {
    *(u16 *)lbl_80368A80 = 0xD;
    *(u16 *)(lbl_80368A80 + 2) = (u16)((u32)lbl_80368A7C >> 16);
    *(u16 *)(lbl_80368A80 + 4) = (u16)(u32)lbl_80368A7C;
    len = ((u32)(lbl_80368A80 + 8) - (u32)lbl_80368A78 + 3) & 0xFFFCU;
    if (lbl_80368A6C != 0) {
        *(u16 *)(u32)(lbl_80368A6C + 6) = (u16)len;
        DCStoreRangeNoSync(lbl_80368A70, lbl_80368A74);
    } else {
        lbl_80368A84 = (u16)len;
    }
    lbl_80368A6C = (u32)lbl_80368A80;
    lbl_80368A74 = (u16)len;
    lbl_80368A70 = lbl_80368A78;
    lbl_80368A80 = lbl_80368A7C;
    lbl_80368A78 = lbl_80368A7C;
    lbl_80368A7C += 0x180;
}
    *(u16 *)lbl_80368A80 = 2;
    *(u16 *)(lbl_80368A80 + 2) = (u16)((u32)dsp >> 16);
    *(u16 *)(lbl_80368A80 + 4) = (u16)(u32)dsp;
    lbl_80368A80 += 6;
} else {
    *(u16 *)previousDsp = (u16)((u32)dsp >> 16);
    *(u16 *)(previousDsp + 2) = (u16)(u32)dsp;
    DCFlushRangeNoSync(previousDsp, 0xC4);
}
hasDspCommands = 1;
previousDsp = dsp;
nextSortedVoice:
    --sortedEnd;
    --count;
}
/* Append DSP parameter and studio master-voice setup. */
if (hasDspCommands != 0) {
if ((u32)(lbl_80368A80 + 2) > (u32)(lbl_80368A7C - 8)) {
    *(u16 *)lbl_80368A80 = 0xD;
    *(u16 *)(lbl_80368A80 + 2) = (u16)((u32)lbl_80368A7C >> 16);
    *(u16 *)(lbl_80368A80 + 4) = (u16)(u32)lbl_80368A7C;
    len = ((u32)(lbl_80368A80 + 8) - (u32)lbl_80368A78 + 3) & 0xFFFCU;
    if (lbl_80368A6C != 0) {
        *(u16 *)(u32)(lbl_80368A6C + 6) = (u16)len;
        DCStoreRangeNoSync(lbl_80368A70, lbl_80368A74);
    } else {
        lbl_80368A84 = (u16)len;
    }
    lbl_80368A6C = (u32)lbl_80368A80;
    lbl_80368A74 = (u16)len;
    lbl_80368A70 = lbl_80368A78;
    lbl_80368A80 = lbl_80368A7C;
    lbl_80368A78 = lbl_80368A7C;
    lbl_80368A7C += 0x180;
}
*(u16 *)lbl_80368A80 = 3;
lbl_80368A80 += 2;
}
if (previousDsp != 0) {
    *(u16 *)previousDsp = 0;
    *(u16 *)(previousDsp + 2) = 0;
    DCFlushRangeNoSync(previousDsp, 0xC4);
}
i = (lbl_80368AD3 + 1) % 3;
if (*(u32 *)(studio + 0xAC) != 0) {
if ((u32)(lbl_80368A80 + 10) > (u32)(lbl_80368A7C - 8)) {
    *(u16 *)lbl_80368A80 = 0xD;
    *(u16 *)(lbl_80368A80 + 2) = (u16)((u32)lbl_80368A7C >> 16);
    *(u16 *)(lbl_80368A80 + 4) = (u16)(u32)lbl_80368A7C;
    len = ((u32)(lbl_80368A80 + 8) - (u32)lbl_80368A78 + 3) & 0xFFFCU;
    if (lbl_80368A6C != 0) {
        *(u16 *)(u32)(lbl_80368A6C + 6) = (u16)len;
        DCStoreRangeNoSync(lbl_80368A70, lbl_80368A74);
    } else {
        lbl_80368A84 = (u16)len;
    }
    lbl_80368A6C = (u32)lbl_80368A80;
    lbl_80368A74 = (u16)len;
    lbl_80368A70 = lbl_80368A78;
    lbl_80368A80 = lbl_80368A7C;
    lbl_80368A78 = lbl_80368A7C;
    lbl_80368A7C += 0x180;
}
    *(u16 *)(lbl_80368A80 + 0) = 4;
    *(u16 *)(lbl_80368A80 + 2) = (u16)(*(u32 *)(studio + 0x30 + lbl_80368AD3 * 4) >> 16);
    *(u16 *)(lbl_80368A80 + 4) = (u16)*(u32 *)(studio + 0x30 + lbl_80368AD3 * 4);
    *(u16 *)(lbl_80368A80 + 6) = (u16)(*(u32 *)(studio + 0x30 + i * 4) >> 16);
    *(u16 *)(lbl_80368A80 + 8) = (u16)*(u32 *)(studio + 0x30 + i * 4);
    lbl_80368A80 += 10;
}
if (*(u32 *)(studio + 0x54) == 0) {
    if (*(u32 *)(studio + 0xB0) != 0) {
if ((u32)(lbl_80368A80 + 10) > (u32)(lbl_80368A7C - 8)) {
    *(u16 *)lbl_80368A80 = 0xD;
    *(u16 *)(lbl_80368A80 + 2) = (u16)((u32)lbl_80368A7C >> 16);
    *(u16 *)(lbl_80368A80 + 4) = (u16)(u32)lbl_80368A7C;
    len = ((u32)(lbl_80368A80 + 8) - (u32)lbl_80368A78 + 3) & 0xFFFCU;
    if (lbl_80368A6C != 0) {
        *(u16 *)(u32)(lbl_80368A6C + 6) = (u16)len;
        DCStoreRangeNoSync(lbl_80368A70, lbl_80368A74);
    } else {
        lbl_80368A84 = (u16)len;
    }
    lbl_80368A6C = (u32)lbl_80368A80;
    lbl_80368A74 = (u16)len;
    lbl_80368A70 = lbl_80368A78;
    lbl_80368A80 = lbl_80368A7C;
    lbl_80368A78 = lbl_80368A7C;
    lbl_80368A7C += 0x180;
}
        *(u16 *)(lbl_80368A80 + 0) = 5;
        *(u16 *)(lbl_80368A80 + 2) = (u16)(*(u32 *)(studio + 0x3C + lbl_80368AD3 * 4) >> 16);
        *(u16 *)(lbl_80368A80 + 4) = (u16)*(u32 *)(studio + 0x3C + lbl_80368AD3 * 4);
        *(u16 *)(lbl_80368A80 + 6) = (u16)(*(u32 *)(studio + 0x3C + i * 4) >> 16);
        *(u16 *)(lbl_80368A80 + 8) = (u16)*(u32 *)(studio + 0x3C + i * 4);
        lbl_80368A80 += 10;
    }
} else {
if ((u32)(lbl_80368A80 + 10) > (u32)(lbl_80368A7C - 8)) {
    *(u16 *)lbl_80368A80 = 0xD;
    *(u16 *)(lbl_80368A80 + 2) = (u16)((u32)lbl_80368A7C >> 16);
    *(u16 *)(lbl_80368A80 + 4) = (u16)(u32)lbl_80368A7C;
    len = ((u32)(lbl_80368A80 + 8) - (u32)lbl_80368A78 + 3) & 0xFFFCU;
    if (lbl_80368A6C != 0) {
        *(u16 *)(u32)(lbl_80368A6C + 6) = (u16)len;
        DCStoreRangeNoSync(lbl_80368A70, lbl_80368A74);
    } else {
        lbl_80368A84 = (u16)len;
    }
    lbl_80368A6C = (u32)lbl_80368A80;
    lbl_80368A74 = (u16)len;
    lbl_80368A70 = lbl_80368A78;
    lbl_80368A80 = lbl_80368A7C;
    lbl_80368A78 = lbl_80368A7C;
    lbl_80368A7C += 0x180;
}
    *(u16 *)(lbl_80368A80 + 0) = 0x10;
    *(u16 *)(lbl_80368A80 + 2) = (u16)(*(u32 *)(studio + 0x3C + lbl_80368AD4 * 4) >> 16);
    *(u16 *)(lbl_80368A80 + 4) = (u16)*(u32 *)(studio + 0x3C + lbl_80368AD4 * 4);
    *(u16 *)(lbl_80368A80 + 6) = (u16)(*(u32 *)(studio + 0x3C + (lbl_80368AD4 ^ 1) * 4) >> 16);
    *(u16 *)(lbl_80368A80 + 8) = (u16)*(u32 *)(studio + 0x3C + (lbl_80368AD4 ^ 1) * 4);
    lbl_80368A80 += 10;
}
if ((u32)(lbl_80368A80 + 6) > (u32)(lbl_80368A7C - 8)) {
    *(u16 *)lbl_80368A80 = 0xD;
    *(u16 *)(lbl_80368A80 + 2) = (u16)((u32)lbl_80368A7C >> 16);
    *(u16 *)(lbl_80368A80 + 4) = (u16)(u32)lbl_80368A7C;
    len = ((u32)(lbl_80368A80 + 8) - (u32)lbl_80368A78 + 3) & 0xFFFCU;
    if (lbl_80368A6C != 0) {
        *(u16 *)(u32)(lbl_80368A6C + 6) = (u16)len;
        DCStoreRangeNoSync(lbl_80368A70, lbl_80368A74);
    } else {
        lbl_80368A84 = (u16)len;
    }
    lbl_80368A6C = (u32)lbl_80368A80;
    lbl_80368A74 = (u16)len;
    lbl_80368A70 = lbl_80368A78;
    lbl_80368A80 = lbl_80368A7C;
    lbl_80368A78 = lbl_80368A7C;
    lbl_80368A7C += 0x180;
}
    *(u16 *)lbl_80368A80 = 6;
    *(u16 *)(lbl_80368A80 + 2) = (u16)(*(u32 *)(studio + 0x28 + lbl_80368AD4 * 4) >> 16);
    *(u16 *)(lbl_80368A80 + 4) = (u16)*(u32 *)(studio + 0x28 + lbl_80368AD4 * 4);
    lbl_80368A80 += 6;
    info = *(u8 **)studio;
    fn_80259D94(info, info + 4, studio + 4);
    fn_80259D94(info + 6, info + 10, studio + 8);
    fn_80259D94(info + 12, info + 16, studio + 12);
    fn_80259D94(info + 18, info + 22, studio + 16);
    fn_80259D94(info + 24, info + 28, studio + 20);
    fn_80259D94(info + 30, info + 34, studio + 24);
    fn_80259D94(info + 36, info + 40, studio + 28);
    fn_80259D94(info + 42, info + 46, studio + 32);
    fn_80259D94(info + 48, info + 52, studio + 36);
    DCFlushRangeNoSync(info, 0x36);
}
if ((u32)(lbl_80368A80 + 6) > (u32)(lbl_80368A7C - 8)) {
    *(u16 *)lbl_80368A80 = 0xD;
    *(u16 *)(lbl_80368A80 + 2) = (u16)((u32)lbl_80368A7C >> 16);
    *(u16 *)(lbl_80368A80 + 4) = (u16)(u32)lbl_80368A7C;
    len = ((u32)(lbl_80368A80 + 8) - (u32)lbl_80368A78 + 3) & 0xFFFCU;
    if (lbl_80368A6C != 0) {
        *(u16 *)(u32)(lbl_80368A6C + 6) = (u16)len;
        DCStoreRangeNoSync(lbl_80368A70, lbl_80368A74);
    } else {
        lbl_80368A84 = (u16)len;
    }
    lbl_80368A6C = (u32)lbl_80368A80;
    lbl_80368A74 = (u16)len;
    lbl_80368A70 = lbl_80368A78;
    lbl_80368A80 = lbl_80368A7C;
    lbl_80368A78 = lbl_80368A7C;
    lbl_80368A7C += 0x180;
}
*(u16 *)lbl_80368A80 = 0x11;
*(u16 *)(lbl_80368A80 + 2) = (u16)(lbl_80368A98 >> 16);
*(u16 *)(lbl_80368A80 + 4) = (u16)lbl_80368A98;
lbl_80368A80 += 6;
for (i = 0; i < lbl_80368AD1; ++i) {
    studio = lbl_8035B838 + i * 0xBC;
    if (studio[0x50] == 1 && studio[0x51] != 0) {
if ((u32)(lbl_80368A80 + 6) > (u32)(lbl_80368A7C - 8)) {
    *(u16 *)lbl_80368A80 = 0xD;
    *(u16 *)(lbl_80368A80 + 2) = (u16)((u32)lbl_80368A7C >> 16);
    *(u16 *)(lbl_80368A80 + 4) = (u16)(u32)lbl_80368A7C;
    len = ((u32)(lbl_80368A80 + 8) - (u32)lbl_80368A78 + 3) & 0xFFFCU;
    if (lbl_80368A6C != 0) {
        *(u16 *)(u32)(lbl_80368A6C + 6) = (u16)len;
        DCStoreRangeNoSync(lbl_80368A70, lbl_80368A74);
    } else {
        lbl_80368A84 = (u16)len;
    }
    lbl_80368A6C = (u32)lbl_80368A80;
    lbl_80368A74 = (u16)len;
    lbl_80368A70 = lbl_80368A78;
    lbl_80368A80 = lbl_80368A7C;
    lbl_80368A78 = lbl_80368A7C;
    lbl_80368A7C += 0x180;
}
        *(u16 *)(lbl_80368A80 + 0) = 9;
        *(u16 *)(lbl_80368A80 + 2) = (u16)(*(u32 *)(studio + 0x28 + lbl_80368AD4 * 4) >> 16);
        *(u16 *)(lbl_80368A80 + 4) = (u16)*(u32 *)(studio + 0x28 + lbl_80368AD4 * 4);
        lbl_80368A80 += 6;
    }
}
if (lbl_80368A8C != 0) {
if ((u32)(lbl_80368A80 + 10) > (u32)(lbl_80368A7C - 8)) {
    *(u16 *)lbl_80368A80 = 0xD;
    *(u16 *)(lbl_80368A80 + 2) = (u16)((u32)lbl_80368A7C >> 16);
    *(u16 *)(lbl_80368A80 + 4) = (u16)(u32)lbl_80368A7C;
    len = ((u32)(lbl_80368A80 + 8) - (u32)lbl_80368A78 + 3) & 0xFFFCU;
    if (lbl_80368A6C != 0) {
        *(u16 *)(u32)(lbl_80368A6C + 6) = (u16)len;
        DCStoreRangeNoSync(lbl_80368A70, lbl_80368A74);
    } else {
        lbl_80368A84 = (u16)len;
    }
    lbl_80368A6C = (u32)lbl_80368A80;
    lbl_80368A74 = (u16)len;
    lbl_80368A70 = lbl_80368A78;
    lbl_80368A80 = lbl_80368A7C;
    lbl_80368A78 = lbl_80368A7C;
    lbl_80368A7C += 0x180;
}
    *(u16 *)(lbl_80368A80 + 0) = 0x12;
    *(u16 *)(lbl_80368A80 + 2) = 0x8000;
    *(u16 *)(lbl_80368A80 + 4) = 0xA;
    *(u16 *)(lbl_80368A80 + 6) = (u16)((u32)lbl_802A0180 >> 16);
    *(u16 *)(lbl_80368A80 + 8) = (u16)(u32)lbl_802A0180;
    lbl_80368A80 += 10;
}
if ((u32)(lbl_80368A80 + 10) > (u32)(lbl_80368A7C - 8)) {
    *(u16 *)lbl_80368A80 = 0xD;
    *(u16 *)(lbl_80368A80 + 2) = (u16)((u32)lbl_80368A7C >> 16);
    *(u16 *)(lbl_80368A80 + 4) = (u16)(u32)lbl_80368A7C;
    len = ((u32)(lbl_80368A80 + 8) - (u32)lbl_80368A78 + 3) & 0xFFFCU;
    if (lbl_80368A6C != 0) {
        *(u16 *)(u32)(lbl_80368A6C + 6) = (u16)len;
        DCStoreRangeNoSync(lbl_80368A70, lbl_80368A74);
    } else {
        lbl_80368A84 = (u16)len;
    }
    lbl_80368A6C = (u32)lbl_80368A80;
    lbl_80368A74 = (u16)len;
    lbl_80368A70 = lbl_80368A78;
    lbl_80368A80 = lbl_80368A7C;
    lbl_80368A78 = lbl_80368A7C;
    lbl_80368A7C += 0x180;
}
    *(u16 *)(lbl_80368A80 + 0) = 0xE;
    *(u16 *)(lbl_80368A80 + 2) = (u16)(lbl_80368A98 >> 16);
    *(u16 *)(lbl_80368A80 + 4) = (u16)lbl_80368A98;
    *(u16 *)(lbl_80368A80 + 6) = (u16)((u32)arg0 >> 16);
    *(u16 *)(lbl_80368A80 + 8) = (u16)(u32)arg0;
    lbl_80368A80 += 10;
    *(u16 *)lbl_80368A80 = 0xF;
    lbl_80368A80 += 2;
    len = ((u32)lbl_80368A80 - (u32)lbl_80368A78 + 3) & 0xFFFCU;
    if (lbl_80368A6C != 0) {
        *(u16 *)(u32)(lbl_80368A6C + 6) = (u16)len;
        DCStoreRangeNoSync(lbl_80368A70, lbl_80368A74);
    } else {
        lbl_80368A84 = (u16)len;
    }
    DCStoreRangeNoSync(lbl_80368A78, (u32)lbl_80368A80 - (u32)lbl_80368A78);
}

s32 fn_8025C99C(void *arg0, s32 arg1);
#pragma use_lmw_stmw reset
void fn_8025C9E0(void *arg0, u8 arg1);


void fn_8025CA80(void *arg0);


void fn_8025CAE0(void);


f64 fn_802387A8(f64, f64);
#pragma push
#pragma optimization_level 4
#pragma fp_contract off
#pragma opt_strength_reduction off
void fn_8025CC38(u8 arg0, f32 *out, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 fx, f32 fy, f32 fz);
#pragma pop
#pragma push
#pragma optimization_level 4
#pragma fp_contract off
#pragma opt_common_subs off
#pragma global_optimizer off
void fn_8025D328(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 *arg5, f32 *arg6);
#pragma pop
void fn_8025D9A4(u16 *arg0, u32 arg1);
#pragma push
#pragma optimization_level 3
u32 fn_8025DAA0(
    void *arg0,
    f32 arg1,
    f32 arg2,
    f32 arg3,
    f32 arg4,
    f32 arg5,
    f32 arg6);


static inline u8 Sound_FindVel_8025DBF4(u8 *list) {
    if (list == NULL) {
        return 0xFF;
    } else {
        u8 n = 0;
        u8 *cmd = *(u8 **)(list + 4);
        while (n < *list) {
            if (*(u16 *)cmd == 0x8000) {
                return cmd[2];
            }
            cmd += 4;
            n++;
        }
        return 0xFF;
    }
}

static inline u32 Sound_ClampU8_8025DBF4(s32 x) {
    return (u8)x <= 0x7F ? (u32)x : 0x7FU;
}

static inline void Sound_ApplyVoiceParams_8025DBF4(u8 *voice, f32 fvol, f32 fpan, f32 fspan, f32 fvar, f32 ftime) {
    void fn_8024A4AC(s32, u8, u32);
    void fn_8024A590(s32, u8, u32);
    extern const f32 lbl_8036C2E0;
    extern const f32 lbl_8036C2E4;
    extern const f32 lbl_8036C310;
    extern const f32 lbl_8036C314;
    extern const f32 lbl_8036C318;
    extern const f32 lbl_8036C31C;
    s32 handle;
    u32 v;
    f32 ft;
    u8 *list;
    u8 n;
    u8 *cmd;
    u16 w;

    handle = *(s32 *)(voice + 0x38);
    if (*(u32 *)(voice + 0xC) & 0x100000) {
        fn_8024A4AC(handle, 7, Sound_ClampU8_8025DBF4((s32)(lbl_8036C314 * (*(f32 *)(voice + 0x48) * fvol))));
    } else {
        v = 0x7F;
        ft = lbl_8036C314 * fvol;
        if ((u8)ft <= 0x7F) v = (s32)ft;
        fn_8024A4AC(handle, 7, v);
    }
    v = 0x7F;
    ft = lbl_8036C318 * (lbl_8036C2E4 + fpan);
    if ((u8)ft <= 0x7F) v = (s32)ft;
    fn_8024A4AC(handle, 0xA, v);
    v = 0x7F;
    ft = lbl_8036C318 * (lbl_8036C2E4 - fspan);
    if ((u8)ft <= 0x7F) v = (s32)ft;
    fn_8024A4AC(handle, 0x83, v);
    ft = lbl_8036C31C * fvar;
    fn_8024A590(handle, 0x84, ft > lbl_8036C310 ? 0x3FFF : (s32)ft);
    if (*(u32 *)(voice + 0xC) & 0x180) {
        if (lbl_8036C2E0 != ftime) {
            ft = lbl_8036C310 * ftime;
            fn_8024A590(handle, 0x1F, ft > lbl_8036C310 ? 0x3FFF : (s32)ft);
            fn_8024A4AC(handle, 0x4F, 0x7F);
        } else {
            fn_8024A4AC(handle, 0x4F, 0);
        }
    }
    list = *(u8 **)(voice + 8);
    if (list != NULL) {
        cmd = *(u8 **)(list + 4);
        n = 0;
        while (n < **(u8 **)(voice + 8)) {
            w = *(u16 *)cmd;
            if (!(w & 0xFF00)) {
                if (w < 0x40 || w == 0x80 || w == 0x84) {
                    fn_8024A590(handle, (u8)w, *(u16 *)(cmd + 2));
                } else {
                    fn_8024A4AC(handle, (u8)w, cmd[2]);
                }
            }
            cmd += 4;
            n++;
        }
    }
}

#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void fn_8025DBF4(void);
#pragma cplusplus off
s32 fn_8024A34C(u16, u8, s32, s32, u8, s32);
#pragma cplusplus reset
#pragma pop
void fn_8025E4E8(void);
#pragma pop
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
#pragma push
#pragma optimization_level 3
void fn_8025EF0C(u8 arg0, u8 arg1, u8 arg2);
#pragma pop
#pragma push
#pragma optimization_level 3
#pragma opt_common_subs off
void fn_8025F0EC(u8 arg0, u8 arg1);
#pragma pop
#pragma push
#pragma optimization_level 3
#pragma opt_common_subs off
void fn_8025F310(u8 arg0, u8 arg1);
#pragma pop
int fn_8025F534();


int fn_8025FA50(u8 op, u8 channel, u8 group, u16 value);
#pragma optimization_level 3
void fn_8025FB74(u32 arg0, u32 arg1, u32 arg2);
#pragma optimization_level reset
/* Read channel param `op` from group/channel tables as a 14-bit value (0 if channel is 255). */
u16 fn_8025FC64(u8 op,u8 channel,u8 group);


void *fn_8025FF28(u8 arg0, u8 arg1);


void fn_8025FF6C(u8 arg0, u8 arg1);


void fn_8025FFC8(void *arg0, u8 arg1, s32 arg2, u8 arg3, u32 arg4, u8 arg5);


void fn_80260060(u8 op, void *a, void *b);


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
#pragma push
#pragma optimization_level 4
void fn_80261014(SynthVmState *arg0, s32 arg1, s32 arg2);
#pragma pop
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
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void fn_80261730(u32 arg0, u16 arg1, void *arg2, u32 arg3,
                 u32 arg4, u32 arg5, u32 arg6, u32 arg7);
#pragma pop
void fn_802618E4(s32 arg0);
#pragma push
#pragma optimization_level 4
void fn_80261934(u32 arg0, void *arg1, s32 arg2);
#pragma pop
#pragma optimization_level 4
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
#pragma global_optimizer on
#pragma push
#pragma opt_common_subs off
void fn_80261E6C(s32 arg0, s32 arg1, s32 arg2, s32 arg6,
                 f32 arg3, f32 arg4, f32 arg5);
#pragma pop
#pragma global_optimizer on
#pragma opt_common_subs on
void fn_8026212C(u8 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);


static inline u8 *fn_80262154_Entry(u32 arg0, u8 *voices) {
    return voices + arg0 * 0xF8;
}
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


/* Queue an MRAM→ARAM DMA on the low or high sound queue and post it to ARQ. */
void fn_802625F8(s32 mramAddr, s32 aramAddr, s32 length, s32 useHiQueue, s32 userCb, s32 userArg);


void fn_802627D4(void);


void fn_802627EC(u32 arg0);


u32 fn_80262AD0(void);


s32 fn_80262AF0(void);


s32 fn_80262B14(s32 arg0);


void fn_80262B1C(s32 arg0, s32 arg1);
#pragma push
#pragma optimization_level 4
u32 fn_80262B74(void *arg0, u32 size, void *arg2);
#pragma pop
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
#pragma push
#pragma optimization_level 3
#pragma global_optimizer off
#pragma opt_propagation off
s32 fn_8026386C(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
#pragma opt_propagation off
#pragma pop
void fn_80263C94(u8 arg0, void *arg1, void *arg2);


void fn_80263CF0(void *arg0);
#pragma push
#pragma optimization_level 4
s32 fn_80263D30(
    void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6
);
#pragma pop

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