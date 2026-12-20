// Segment 0x80246288-0x80246d48 of fepor unit text_80246288 (tools/carve.py).
// Segment 0x80246288-0x80247d74 of fepor unit sound_80243FB8 (tools/carve.py).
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

u32 fn_80243F50(u32 arg0);


s32 fn_80243FB8(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, u8 arg5, s16 arg6);


void fn_80244A84(SynthVoice *sv);
#pragma global_optimizer on
void fn_80244AE8(s32 arg0);


void fn_80244D64(s32 arg0);


void fn_80245014(u16 arg0);


void fn_802450A4(u32 vid, u16 value);


/* Key off a synth voice by vid: demote active to keyed list, or clear deferred key-off flag. */
void fn_80245188(s32 vidArg);


void fn_80245290(u32 arg0, s32 arg1, s32 arg2);
#pragma dont_inline on
#pragma opt_common_subs off
void fn_8024534C(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma opt_common_subs reset
#pragma dont_inline reset

void fn_80245518(void *arg0, s32 *arg1, u8 arg2);


void *fn_80246070(u8 arg0);
#pragma opt_strength_reduction off
StreamQueueNode *fn_80246288(StreamQueueNode *arg0, u8 arg1, u32 *arg2)
{
    void fn_80245518(void *, s32 *, u8);
    s32 fn_8024A6F8(u32);
    void fn_8025FA50(u8, u8, u8, u16);
    void fn_8025FB74(u8, u8, u8);
    void fn_8025F534(s32, s32, u8, s32);
    void *fn_80246070(u8);
#if TARGET_PC /* the definition's types: Apple arm64 packs stack arguments (9th on) by type size */
    u32 fn_802488C8(u16, u8, u8, s32, u8, s32, u8, u8,
                    u8, u8, u16, u16, u8, s16, u8, s32);
#else
    u32 fn_802488C8(u16, u8, u8, s32, u8, s32, s32, u8,
                    s32, u8, s32, s32, s32, s32, s32, s32);
#endif

    extern StreamState *lbl_80368968;
    extern u32 lbl_80368960;
    extern u32 lbl_80368964;
    extern u8 lbl_8036895C;
    extern u8 lbl_8034BDD0[];
    extern u8 lbl_8034CB64[];

    struct LocalInst {
        u16 progId;
        u8 vol;
        u8 prio;
        u8 idx;
        u8 pad;
    };
    struct LocalState {
        u8 pad0[0xA];
        u16 unkA;
        u8 padC[4];
        struct LocalInst *instTable;
        u8 instMap[0x80];
        struct LocalInst *drumTable;
        u8 drumMap[0x80];
        u8 *bank;
        u32 trackMask[2];
        u8 pad124[0x200];
        u8 trackPrio[0x40];
        u8 channels[0xB00];
        u8 *activeList[2];
        u8 *freeList;
        struct LocalInst chanInst[16];
        u8 padED0[4];
        u8 unkED4[0x28];
        s32 *unkEFC;
        u8 unkF00;
        u8 unkF01;
    };

    u8 *msg;
    u8 *data;
    u8 *channel;
    u8 *sequence;
    u8 *cursor;
    u8 *bank;
    u8 *seqOff;
    u8 *bankTbl;
    struct LocalState *state;
    u8 *node;
    u8 *next;
    u8 *prev;
    u8 *cur;
    u32 offset;
    u16 value;
    u32 command;
    u8 first;
    u8 second;
    u32 index;
    u8 bankIndex;
    u32 instrument;
    s32 temp;
    s32 key;
    s32 vel;
    u32 i;

    msg = (u8 *)arg0;

    switch (msg[0x14]) {
    case 4:
        data = *(u8 **)(msg + 0xC);
        index = *(u16 *)(data + 8);
        state = (struct LocalState *)lbl_80368968;
        bank = state->bank;
        seqOff = (u8 *)(u32)*(u32 *)(bank + 4);
        sequence = bank + *(u32 *)(seqOff + (u32)bank + (index << 2));
        channel = (u8 *)state + 0x364 + msg[0x15] * 0x2C;

        *(u32 *)(channel + 8) = (u32)(sequence + 0xC);
        *(u32 *)(channel + 0) = 0;
        *(u32 *)(channel + 4) = *(u32 *)data;
        *(u32 *)(channel + 0xC) = (u32)data;

        offset = *(u32 *)(sequence + 4);
        if (offset != 0) {
            cursor = ((struct LocalState *)lbl_80368968)->bank + offset;
            first = cursor[0];
            second = cursor[1];
            if (first == 0x80 && second == 0) {
                cursor = 0;
            } else {
                if (first & 0x80) {
                    value = ((first & 0x7F) << 8) | second;
                    cursor += 2;
                } else {
                    value = first;
                    cursor++;
                }
                first = cursor[0];
                second = cursor[1];
                if (first & 0x80) {
                    temp = (s16)(((first & 0x7F) << 8) | second);
                    cursor += 2;
                    temp |= (temp << 1) & 0x8000;
                    *(s16 *)(channel + 0x16) = temp;
                } else {
                    temp = (s8)(u8)(first | ((first << 1) & 0x80));
                    cursor++;
                    *(s16 *)(channel + 0x16) = temp;
                }
            }
            *(u32 *)(channel + 0x10) = (u32)cursor;
            if (cursor != 0) {
                *(u32 *)(channel + 0x18) = value;
            } else {
                *(u32 *)(channel + 0x18) = 0x7FFFFFFF;
            }
        } else {
            *(u32 *)(channel + 0x18) = 0x7FFFFFFF;
        }
        *(u16 *)(channel + 0x14) = 0x2000;

        offset = *(u32 *)(sequence + 8);
        if (offset != 0) {
            cursor = ((struct LocalState *)lbl_80368968)->bank + offset;
            first = cursor[0];
            second = cursor[1];
            if (first == 0x80 && second == 0) {
                cursor = 0;
            } else {
                if (first & 0x80) {
                    value = ((first & 0x7F) << 8) | second;
                    cursor += 2;
                } else {
                    value = first;
                    cursor++;
                }
                first = cursor[0];
                second = cursor[1];
                if (first & 0x80) {
                    temp = (s16)(((first & 0x7F) << 8) | second);
                    cursor += 2;
                    temp |= (temp << 1) & 0x8000;
                    *(s16 *)(channel + 0x22) = temp;
                } else {
                    temp = (s8)(u8)(first | ((first << 1) & 0x80));
                    cursor++;
                    *(s16 *)(channel + 0x22) = temp;
                }
            }
            *(u32 *)(channel + 0x1C) = (u32)cursor;
            if (cursor != 0) {
                *(u32 *)(channel + 0x24) = value;
            } else {
                *(u32 *)(channel + 0x24) = 0x7FFFFFFF;
            }
        } else {
            *(u32 *)(channel + 0x24) = 0x7FFFFFFF;
        }
        *(u16 *)(channel + 0x20) = 0;

        bank = ((struct LocalState *)lbl_80368968)->bank;
        bankTbl = (u8 *)(u32)*(u32 *)(bank + 8);
        channel[0x28] = *(u8 *)(bankTbl + (u32)bank + msg[0x15]);

        instrument = data[4];
        if (instrument != 0xFF) {
            bankIndex = channel[0x28];
            *(u16 *)(lbl_8034BDD0 + (lbl_80368960 << 5) + bankIndex * 2) = 0xFFFF;
            state = (struct LocalState *)lbl_80368968;
            if (bankIndex != 9) {
                instrument = state->instMap[instrument];
                if (instrument != 0xFF) {
                    state->chanInst[bankIndex].progId = state->instTable[instrument].progId;
                    state->chanInst[bankIndex].vol = state->instTable[instrument].vol;
                    state->chanInst[bankIndex].prio = state->instTable[instrument].prio;
                    state->chanInst[bankIndex].idx = instrument;
                }
            } else {
                instrument = state->drumMap[instrument];
                if (instrument != 0xFF) {
                    state->chanInst[bankIndex].progId = state->drumTable[instrument].progId;
                    state->chanInst[bankIndex].vol = state->drumTable[instrument].vol;
                    state->chanInst[bankIndex].prio = state->drumTable[instrument].prio;
                    state->chanInst[bankIndex].idx = instrument;
                }
            }
        }

        if (data[5] != 0xFF) {
            fn_8025F534(7, channel[0x28], (u8)lbl_80368960, data[5]);
        }
        break;

    case 0:
        data = *(u8 **)(msg + 0xC);
        channel = *(u8 **)(msg + 0x10);
        value = data[2];
        command = data[3];
        bankIndex = channel[0x28];

        if (value & 0x80) {
            switch (command) {
            case 0:
                *(u16 *)(lbl_8034BDD0 + (lbl_80368960 << 5) + bankIndex * 2) = 0xFFFF;
                instrument = value & 0x7F;
                state = (struct LocalState *)lbl_80368968;
                if (bankIndex != 9) {
                    instrument = state->instMap[instrument];
                    if (instrument != 0xFF) {
                        state->chanInst[bankIndex].progId = state->instTable[instrument].progId;
                        state->chanInst[bankIndex].vol = state->instTable[instrument].vol;
                        state->chanInst[bankIndex].prio = state->instTable[instrument].prio;
                        state->chanInst[bankIndex].idx = instrument;
                    }
                } else {
                    instrument = state->drumMap[instrument];
                    if (instrument != 0xFF) {
                        state->chanInst[bankIndex].progId = state->drumTable[instrument].progId;
                        state->chanInst[bankIndex].vol = state->drumTable[instrument].vol;
                        state->chanInst[bankIndex].prio = state->drumTable[instrument].prio;
                        state->chanInst[bankIndex].idx = instrument;
                    }
                }
                break;

            case 1:
                fn_8025F534(0x82, bankIndex, (u8)lbl_80368960, value & 0x7F);
                break;

            default:
                if ((s32)(command & 0x80) == 0x80) {
                    u32 cc = command & 0x7F;
                    switch (cc) {
                    case 0x68:
                        if (((struct LocalState *)lbl_80368968)->unkF00 != 0) {
                            fn_80245518(((struct LocalState *)lbl_80368968)->unkED4, ((struct LocalState *)lbl_80368968)->unkEFC, 1);
                            ((struct LocalState *)lbl_80368968)->unkF00 = 0;
                        }
                        break;

                    case 0x69:
                        *(u16 *)(lbl_8034BDD0 + (lbl_80368960 << 5) + bankIndex * 2) = value & 0x7F;
                        break;

                    case 0x6A:
                        *(u16 *)(lbl_8034BDD0 + (lbl_80368960 << 5) + bankIndex * 2) = (value & 0x7F) + 0x80;
                        break;

                    case 0x79:
                        fn_8025FB74(bankIndex, (u8)lbl_80368960, 0);
                        break;

                    case 0x7B:
                        for (i = 0; i < 2; i++) {
                            node = ((struct LocalState *)lbl_80368968)->activeList[i];
                            while (node != 0) {
                                u8 *n;
                                next = *(u8 **)(node + 0);
                                fn_8024A6F8(*(u32 *)(node + 8));
                                n = *(u8 **)(node + 0);
                                ((struct LocalState *)lbl_80368968)->activeList[i] = n;
                                if (n != 0) {
                                    *(u32 *)(((struct LocalState *)lbl_80368968)->activeList[i] + 4) = 0;
                                }
                                n = ((struct LocalState *)lbl_80368968)->freeList;
                                *(u8 **)(node + 0) = n;
                                if (n != 0) {
                                    *(u8 **)(((struct LocalState *)lbl_80368968)->freeList + 4) = node;
                                }
                                ((struct LocalState *)lbl_80368968)->freeList = node;
                                node = next;
                            }
                        }
                        break;

                    default:
                        fn_8025F534(cc, bankIndex, (u8)lbl_80368960, value & 0x7F);
                        break;
                    }
                }
                break;
            }
        } else {
            state = (struct LocalState *)lbl_80368968;
            if ((state->trackMask[(u32)msg[0x15] >> 5] & (1 << (msg[0x15] & 0x1F))) != 0) {
                u16 progId = state->chanInst[bankIndex].progId;
                if (progId != 0xFFFF) {
                    u8 *chanData = *(u8 **)(channel + 0xC);
                    u32 endTime;
                    key = (s32)value + (s8)chanData[0xA];
                    if (key > 0x7F) {
                        key = 0x7F;
                    } else {
                        key = key < 0 ? 0 : key;
                    }
                    vel = (s32)command + (s8)chanData[0xB];
                    if (vel > 0x7F) {
                        vel = 0x7F;
                    } else {
                        vel = vel < 0 ? 0 : vel;
                    }
                    node = (u8 *)lbl_80368964;
                    endTime = *(u32 *)(msg + 8) + *(u16 *)(data + 4);
                    if (node != 0) {
                        lbl_80368964 = *(u32 *)(node + 0);
                        if (lbl_80368964 != 0) {
                            *(u32 *)((u8 *)lbl_80368964 + 4) = 0;
                        }
                        *(u32 *)(node + 0xC) = endTime;
                        node[0x10] = arg1;
                        node[0x11] = ((u8 *)lbl_80368968 + arg1 * 0x38)[0x1538];
                        prev = 0;
                        cur = *(u8 **)((u8 *)lbl_80368968 + (node[0x11] * 4 + 0xE64));
                        while (cur != 0) {
                            if (*(s32 *)(cur + 0xC) > *(s32 *)(node + 0xC)) {
                                *(u8 **)(node + 0) = cur;
                                *(u8 **)(node + 4) = prev;
                                if (prev != 0) {
                                    *(u8 **)(prev + 0) = node;
                                } else {
                                    *(u8 **)((u8 *)lbl_80368968 + (node[0x11] * 4 + 0xE64)) = node;
                                }
                                *(u8 **)(cur + 4) = node;
                                goto inserted;
                            }
                            prev = cur;
                            cur = *(u8 **)(cur + 0);
                        }
                        *(u8 **)(node + 4) = prev;
                        if (prev != 0) {
                            *(u8 **)(prev + 0) = node;
                        } else {
                            *(u8 **)((u8 *)lbl_80368968 + (node[0x11] * 4 + 0xE64)) = node;
                        }
                        *(u32 *)(node + 0) = 0;
                    }
                inserted:
                    if (node != 0) {
                        u8 track = msg[0x15];
                        u8 unkF01 = ((struct LocalState *)lbl_80368968)->unkF01;
                        u32 handle = fn_802488C8(
                            progId,
                            ((struct LocalState *)lbl_80368968)->chanInst[bankIndex].vol,
                            ((struct LocalState *)lbl_80368968)->chanInst[bankIndex].prio,
                            ((struct LocalState *)lbl_80368968)->unkA | ((u32)((struct LocalState *)lbl_80368968)->chanInst[bankIndex].idx << 16) | ((u32)(bankIndex == 9) << 24),
                            (u8)key,
                            (u8)vel,
                            0x40,
                            bankIndex,
                            (u8)lbl_80368960,
                            arg1,
                            0,
                            track,
                            ((struct LocalState *)lbl_80368968)->trackPrio[track],
                            (s16)(lbl_8036895C != 0 ? -1 : 0),
                            unkF01,
                            lbl_8034CB64[unkF01 * 2]);
                        *(u32 *)(node + 8) = handle;
                        if (handle == 0xFFFFFFFF) {
                            if (*(u8 **)(node + 0) != 0) {
                                *(u8 **)(*(u8 **)(node + 0) + 4) = *(u8 **)(node + 4);
                            }
                            if (*(u8 **)(node + 4) != 0) {
                                *(u8 **)(*(u8 **)(node + 4) + 0) = *(u8 **)(node + 0);
                            } else {
                                *(u8 **)((u8 *)lbl_80368968 + (node[0x11] * 4 + 0xE64)) = *(u8 **)(node + 0);
                            }
                            *(u32 *)(node + 0) = lbl_80368964;
                            if (lbl_80368964 != 0) {
                                *(u8 **)((u8 *)lbl_80368964 + 4) = node;
                            }
                            *(u32 *)(node + 4) = 0;
                            lbl_80368964 = (u32)node;
                        }
                    }
                }
            }
        }
        break;

    case 2:
        channel = *(u8 **)(msg + 0x10);
        *(u16 *)(channel + 0x14) += *(s16 *)(channel + 0x16);
        cursor = *(u8 **)(channel + 0x10);
        if (cursor != 0) {
            first = cursor[0];
            second = cursor[1];
            if (first == 0x80 && second == 0) {
                cursor = 0;
            } else {
                if (first & 0x80) {
                    value = ((first & 0x7F) << 8) | second;
                    cursor += 2;
                } else {
                    value = first;
                    cursor++;
                }
                first = cursor[0];
                second = cursor[1];
                if (first & 0x80) {
                    temp = (s16)(((first & 0x7F) << 8) | second);
                    cursor += 2;
                    temp |= (temp << 1) & 0x8000;
                    *(s16 *)(channel + 0x16) = temp;
                } else {
                    temp = (s8)(u8)(first | ((first << 1) & 0x80));
                    cursor++;
                    *(s16 *)(channel + 0x16) = temp;
                }
            }
            *(u32 *)(channel + 0x10) = (u32)cursor;
            if (cursor != 0) {
                *(u32 *)(channel + 0x18) += value;
            } else {
                *(u32 *)(channel + 0x18) = 0x7FFFFFFF;
            }
        } else {
            *(u32 *)(channel + 0x18) = 0x7FFFFFFF;
        }
        fn_8025FA50(0x80, channel[0x28], (u8)lbl_80368960, *(u16 *)(channel + 0x14));
        break;

    case 1:
        channel = *(u8 **)(msg + 0x10);
        *(u16 *)(channel + 0x20) += *(s16 *)(channel + 0x22);
        cursor = *(u8 **)(channel + 0x1C);
        if (cursor != 0) {
            first = cursor[0];
            second = cursor[1];
            if (first == 0x80 && second == 0) {
                cursor = 0;
            } else {
                if (first & 0x80) {
                    value = ((first & 0x7F) << 8) | second;
                    cursor += 2;
                } else {
                    value = first;
                    cursor++;
                }
                first = cursor[0];
                second = cursor[1];
                if (first & 0x80) {
                    temp = (s16)(((first & 0x7F) << 8) | second);
                    cursor += 2;
                    temp |= (temp << 1) & 0x8000;
                    *(s16 *)(channel + 0x22) = temp;
                } else {
                    temp = (s8)(u8)(first | ((first << 1) & 0x80));
                    cursor++;
                    *(s16 *)(channel + 0x22) = temp;
                }
            }
            *(u32 *)(channel + 0x1C) = (u32)cursor;
            if (cursor != 0) {
                *(u32 *)(channel + 0x24) += value;
            } else {
                *(u32 *)(channel + 0x24) = 0x7FFFFFFF;
            }
        } else {
            *(u32 *)(channel + 0x24) = 0x7FFFFFFF;
        }
        fn_8025FA50(1, channel[0x28], (u8)lbl_80368960, *(u16 *)(channel + 0x20));
        break;

    case 3:
        *arg2 |= 1;
        return 0;
    }

    return (StreamQueueNode *)fn_80246070(msg[0x15]);
}
#pragma opt_strength_reduction reset
#pragma push
#pragma global_optimizer off
void fn_80246D48(void);
#pragma pop

#pragma dont_inline reset

#pragma opt_strength_reduction off
s32 fn_80246EBC(u8 arg0,u32 arg1);


void fn_80247358(u32 arg0);
#pragma opt_common_subs reset
#pragma opt_loop_invariants reset
#pragma opt_strength_reduction reset
