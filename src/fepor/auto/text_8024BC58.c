// Segment 0x8024bc58-0x8024c5c8 of fepor unit text_8024B94C (tools/carve.py).
// Cut from fepor-decomp unit auto__text_80249DD0.c (tools/cut_fepor.py).
/* Functions from 0x8022CD68 to 0x80267A7C, found by decomp-toolkit. */
#include "common.h"
extern const f32 lbl_8036C228;
extern const f32 lbl_8036C238;
static inline s32 Sound_FindSlotIn(u32 id, u8 *slot) {
 s32 i;
 for(i=0;i<64;i++,slot+=0x68) {
  if(slot[0xC] && id==*(u32 *)(slot+4)) return i;
 }
 return -1;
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
typedef struct SynthStateLink { u8 pad[0xEC]; s32 next; s32 prev; s32 id; void *vid; void *root; u8 pad100[0x458 - 0x100]; } SynthStateLink;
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
#if TARGET_PC /* stream slot: buffer (0x14) and callback (0x10) are 32-bit words */
#define FE9_SBUF(s) ((u8 *)fe9_p32(*(u32 *)((s) + 0x14)))
#define FE9_SCB(s) ((u32 (*)(void *, u32, void *, u32, u32))fe9_p32(*(u32 *)((s) + 0x10)))
#else
#define FE9_SBUF(s) (*(u8 **)((s) + 0x14))
#define FE9_SCB(s) (*(u32 (**)(void *, u32, void *, u32, u32))((s) + 0x10))
#endif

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

void fn_80249DD0(s32 arg0);


void fn_80249E14(void *arg0);
#pragma push
#pragma optimization_level 3
#pragma fp_contract off
void fn_80249E3C(u32 arg0);
#pragma pop
s32 fn_802488C8(u16, u8, u8, s32, u8, s32, s32, u8, s32, s32, s32, s32, s32, s32, s32, s32);
/* Look up a sound by id and start it; 0xFF key/vol/pan use the SoundEntry defaults. */
s32 fn_8024A34C(s32 soundId, s32 key, s32 volume, s32 pan, s32 a4, s32 a5);


s32 fn_8024A430(u16 arg0);


/* Walk a sound handle's voice chain and set a u8 synth control on each matching voice. */
s32 fn_8024A4AC(s32 handle, s32 ctrl, s32 value);


/* Apply a 16-bit MIDI CC (ctrl) to all voices under handle; returns whether any were updated. */
s32 fn_8024A590(s32 handle, s32 ctrl, s32 value);


void fn_8024A674(s32 arg0, s32 arg1);


s32 fn_8024A6F8(u32);


void fn_8024A780(u8 arg0, u16 arg1, u8 arg2, u8 arg3, s32 arg4);


s32 fn_8024ACB0(u8 arg0);


void fn_8024AD04(u8 arg0, u8 arg1);


void fn_80255054(void *arg0);

void fn_80256FF0(Fn80256FF0Arg arg0);

s32 fn_8024AD2C(s32 arg0, s32 arg1);


void fn_8024ADFC(s32 arg0, s32 arg1);


u32 fn_8024B370(u32);


void fn_8024B3A0(s32 arg0);


void fn_8024B3D8(s32 arg0, s32 arg1);


void fn_8024B420(s32 arg0);


void fn_8024B458(s32 arg0, s32 arg1, s32 arg2);


void fn_8024B4B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);


s32 fn_8024B518(s32 arg0, s32 arg1, s32 arg2, s32 arg3, M2C_UNK arg_sp0);


u16 fn_8024B594(s32 arg0, s32 arg1);


s32 fn_8024B5B0(u32 arg0);


s32 fn_8024B654(s32 arg0, s32 arg1, s32 arg2);


s32 fn_8024B6B4(s32 arg0, s32 arg1, s32 arg2);


s32 fn_8024B714(s32 arg0);


s32 fn_8024B754(s32 arg0, s32 arg1, s32 arg2, s32 arg3);


s32 fn_8024B7DC(s32 arg0);


/* Map distance into synth vol param 0x1F (inverted 80..16000 -> 16383..0) and enable flag 0x4F. */
void fn_8024B828(s32 handle, s32 enable, s32 distance);
#pragma dont_inline on


void fn_8024B8EC(s32 arg0, s32 arg1, s32 arg2);
#pragma dont_inline reset
#pragma global_optimizer off
#pragma optimization_level 2
void fn_8024B94C(s32 arg0);
#pragma optimization_level 3
void fn_8024BA38(u8 arg0, u32 arg1, s32 arg2, u8 arg3, u32 arg4, u32 arg5, s32 arg6, u8 arg7, u32 arg8);

void fn_8024BB90(void);
#pragma optimization_level reset
void fn_8024BC58(void *arg0) {
    void fn_80261E6C(s32, s32, s32, s32, f32, f32, f32);
    fn_80261E6C(M2C_FIELD(arg0, s32 *, 0x4C), 0, M2C_FIELD(arg0, u8 *, 0x5A) << 0x10, M2C_FIELD(arg0, u8 *, 0x5B) << 0x10, (lbl_8036C228) * (f32)(u32) M2C_FIELD(arg0, u8 *, 0x59), (lbl_8036C228) * (f32)(u32) M2C_FIELD(arg0, u8 *, 0x5C), (lbl_8036C228) * (f32)(u32) M2C_FIELD(arg0, u8 *, 0x5D));
}

void fn_8024BCE4(void)
{
    void fn_80261730(u32, u16, void *, u32, u32, u32, u32, u32);
    void fn_80261B50(s32, u8);
    void fn_80261B64(s32, s32);
    void fn_80261BC8(s32, s32);
    void fn_80261D90(s32, s32, u16, u16);
    void fn_80261E6C(s32, s32, s32, s32, f32, f32, f32);
    u32 fn_80262154(u32);
    void fn_80262200(void *, u32, u32, u8, u32, u32);
    s32 fn_802622D0(u8);
    extern u8 lbl_8034D4B8[];
    extern u8 lbl_8034C110[];
    extern s32 lbl_803689A8;
    extern u8 lbl_803689CC;
    extern u8 lbl_803689CD;

    u32 sample[8];
    register u8 *data;
    register u32 offset;
    register u32 i;
    register u8 *slot;
    register u32 next;
    u32 cursor;
    u32 readPos;
    u32 written;
    u32 old;
    u32 size;
    u32 mode;
    u32 countdown;

    countdown = lbl_803689CD;
    if (countdown != 0) {
        lbl_803689CD = countdown - 1;
        return;
    }

    lbl_803689CD = lbl_803689CC;
    slot = lbl_8034D4B8;
    data = lbl_8034C110;
    for (i = 0; i < data[0x210]; i++, slot += 0x68) {
        switch ((s32)slot[0xC]) {
        case 1:
            sample[0] = *(u32 *)(slot + 0x54) | 0x40000000U;
            sample[1] = fn_802622D0(slot[0xE]);
            sample[3] = 0;
            sample[4] = *(u32 *)(slot + 0x18);
            sample[5] = 0;
            sample[6] = *(u32 *)(slot + 0x18);
            switch ((s32)slot[0xD]) {
            case 0:
                ((u8 *)sample)[0x1C] = 2;
                break;
            case 1:
                sample[2] = (u32)(slot + 0x24);
                ((u8 *)sample)[0x1C] = 4;
                fn_80261B50(*(s32 *)(slot + 0x4C), slot[0xF]);
                slot[0x27] = slot[0x26] = slot[0xF];
                break;
            }
            fn_80261730(*(u32 *)(slot + 0x4C), 0xFFFF, sample, 1, -1,
                        *(u32 *)((u8 *)lbl_803689A8 + *(u32 *)(slot + 0x4C) * 0x458 + 0xF4),
                        1, 1);
            if (slot[0x61] == 0) {
                fn_80261D90(*(s32 *)(slot + 0x4C), 0, 0, 0);
            } else {
                fn_80261D90(*(s32 *)(slot + 0x4C), 1,
                            *(u16 *)(slot + 0x62), *(u16 *)(slot + 0x64));
            }
            fn_80261BC8(*(s32 *)(slot + 0x4C),
                        (s32)((lbl_8036C238) * ((f32)*(u32 *)(slot + 0x54) /
                                              (f32)*(u32 *)lbl_8034C110)));
            fn_80261E6C(*(s32 *)(slot + 0x4C), 0,
                        (s32)slot[0x5A] << 16, (s32)slot[0x5B] << 16,
                        (lbl_8036C228) * (f32)(u32)slot[0x59],
                        (lbl_8036C228) * (f32)(u32)slot[0x5C],
                        (lbl_8036C228) * (f32)(u32)slot[0x5D]);
            fn_80261B64(*(s32 *)(slot + 0x4C), slot[0x60]);
            slot[0xC] = 2;
            if ((*(u32 *)(slot + 8) & 0x20000U) == 0) {
                fn_80262200((void *)FE9_SBUF(slot), 0,
                            *(u32 *)(slot + 0x1C), slot[0xE], 0, 0);
            }
            break;

        case 2:
            readPos = fn_80262154(*(u32 *)(slot + 0x4C));
            mode = slot[0xD];
            if (mode == 1) {
                readPos = (readPos / 14U) * 14U;
            }
            cursor = *(u32 *)(slot + 0x20);
            if (cursor == readPos) {
                break;
            }

            if (cursor < readPos) {
                switch ((s32)mode) {
                case 0:
                    written = FE9_SCB(slot)(
                        FE9_SBUF(slot) + cursor * 2,
                        readPos - cursor, 0, 0, *(u32 *)(slot + 0x50));
                    if (written != 0 && slot[0xC] == 2) {
                        old = *(u32 *)(slot + 0x20);
                        size = *(u32 *)(slot + 0x18);
                        next = (old + written) % size;
                        if ((*(u32 *)(slot + 8) & 0x20000U) == 0) {
                            if (next != 0) {
                                fn_80262200((void *)FE9_SBUF(slot), old * 2,
                                            (next - old) * 2, slot[0xE], 0, 0);
                            } else {
                                fn_80262200((void *)FE9_SBUF(slot), old * 2,
                                            (size - old) * 2, slot[0xE], 0, 0);
                            }
                        }
                        *(u32 *)(slot + 0x20) = next;
                    }
                    break;
                case 1:
                    offset = ((cursor / 7U) * 4U) & ~7U;
                    written = FE9_SCB(slot)(
                        FE9_SBUF(slot) + offset,
                        readPos - cursor, 0, 0, *(u32 *)(slot + 0x50));
                    if (written != 0 && slot[0xC] == 2) {
                        next = (*(u32 *)(slot + 0x20) + written) % *(u32 *)(slot + 0x18);
                        if ((*(u32 *)(slot + 8) & 0x20000U) == 0) {
                            if (next != 0) {
                                fn_80262200((void *)FE9_SBUF(slot), offset,
                                            ((((next + 13U) / 7U) * 4U) & ~7U) - offset,
                                            slot[0xE], 0, 0);
                            } else {
                                fn_80262200((void *)FE9_SBUF(slot), offset,
                                            *(u32 *)(slot + 0x1C) - offset, slot[0xE], 0, 0);
                            }
                        }
                        *(u32 *)(slot + 0x20) = next;
                    }
                    break;
                }
            } else if (readPos == 0) {
                switch ((s32)mode) {
                case 0:
                    written = FE9_SCB(slot)(
                        FE9_SBUF(slot) + cursor * 2,
                        *(u32 *)(slot + 0x18) - cursor,
                        0, 0, *(u32 *)(slot + 0x50));
                    if (written != 0 && slot[0xC] == 2) {
                        old = *(u32 *)(slot + 0x20);
                        next = (old + written) % *(u32 *)(slot + 0x18);
                        if ((*(u32 *)(slot + 8) & 0x20000U) == 0) {
                            if (next == 0) {
                                fn_80262200((void *)FE9_SBUF(slot), old * 2,
                                            *(u32 *)(slot + 0x1C) - old * 2, slot[0xE], 0, 0);
                            } else {
                                fn_80262200((void *)FE9_SBUF(slot), old * 2,
                                            (next - old) * 2, slot[0xE], 0, 0);
                            }
                        }
                        *(u32 *)(slot + 0x20) = next;
                    }
                    break;
                case 1:
                    offset = ((cursor / 7U) * 4U) & ~7U;
                    written = FE9_SCB(slot)(
                        FE9_SBUF(slot) + offset,
                        *(u32 *)(slot + 0x18) - cursor,
                        0, 0, *(u32 *)(slot + 0x50));
                    if (written != 0 && slot[0xC] == 2) {
                        next = (*(u32 *)(slot + 0x20) + written) % *(u32 *)(slot + 0x18);
                        if ((*(u32 *)(slot + 8) & 0x20000U) == 0) {
                            if (next == 0) {
                                fn_80262200((void *)FE9_SBUF(slot), offset,
                                            *(u32 *)(slot + 0x1C) - offset, slot[0xE], 0, 0);
                            } else {
                                fn_80262200((void *)FE9_SBUF(slot), offset,
                                            ((((next + 13U) / 7U) * 4U) & ~7U) - offset,
                                            slot[0xE], 0, 0);
                            }
                        }
                        *(u32 *)(slot + 0x20) = next;
                    }
                    break;
                }
            } else {
                switch ((s32)mode) {
                case 0:
                    written = FE9_SCB(slot)(
                        FE9_SBUF(slot) + cursor * 2,
                        *(u32 *)(slot + 0x18) - cursor,
                        (void *)FE9_SBUF(slot), readPos, *(u32 *)(slot + 0x50));
                    if (written != 0 && slot[0xC] == 2) {
                        old = *(u32 *)(slot + 0x20);
                        size = *(u32 *)(slot + 0x18);
                        next = (old + written) % size;
                        if ((*(u32 *)(slot + 8) & 0x20000U) == 0) {
                            if (written > size - old) {
                                fn_80262200((void *)FE9_SBUF(slot), old * 2,
                                            *(u32 *)(slot + 0x1C) - old * 2, slot[0xE], 0, 0);
                                fn_80262200((void *)FE9_SBUF(slot), 0,
                                            next * 2, slot[0xE], 0, 0);
                            } else if (next == 0) {
                                fn_80262200((void *)FE9_SBUF(slot), old * 2,
                                            *(u32 *)(slot + 0x1C) - old * 2, slot[0xE], 0, 0);
                            } else {
                                fn_80262200((void *)FE9_SBUF(slot), old * 2,
                                            (next - old) * 2, slot[0xE], 0, 0);
                            }
                        }
                        *(u32 *)(slot + 0x20) = next;
                    }
                    break;
                case 1:
                    next = ((cursor / 7U) * 4U) & ~7U;
                    written = FE9_SCB(slot)(
                        FE9_SBUF(slot) + next,
                        *(u32 *)(slot + 0x18) - cursor,
                        (void *)FE9_SBUF(slot), readPos, *(u32 *)(slot + 0x50));
                    if (written != 0 && slot[0xC] == 2) {
                        old = *(u32 *)(slot + 0x20);
                        size = *(u32 *)(slot + 0x18);
                        offset = (old + written) % size;
                        if ((*(u32 *)(slot + 8) & 0x20000U) == 0) {
                            if (written > size - old) {
                                fn_80262200((void *)FE9_SBUF(slot), next,
                                            *(u32 *)(slot + 0x1C) - next, slot[0xE], 0, 0);
                                fn_80262200((void *)FE9_SBUF(slot), 0,
                                            ((offset / 7U) * 4U) & ~7U, slot[0xE], 0, 0);
                            } else if (offset == 0) {
                                fn_80262200((void *)FE9_SBUF(slot), next,
                                            *(u32 *)(slot + 0x1C) - next, slot[0xE], 0, 0);
                            } else {
                                fn_80262200((void *)FE9_SBUF(slot), next,
                                            ((((offset + 13U) / 7U) * 4U) & ~7U) - next,
                                            slot[0xE], 0, 0);
                            }
                        }
                        *(u32 *)(slot + 0x20) = offset;
                    }
                    break;
                }
            }
            if (slot[0xC] == 2 && (*(u32 *)(slot + 8) & 0x20000U) == 0 && slot[0xD] == 1) {
#if TARGET_PC /* the uncached mirror is the same host memory; first (big-endian) byte */
                slot[0xF] = FE9_SBUF(slot)[0];
#else
                slot[0xF] = (u8)(*(u32 *)(FE9_SBUF(slot) + 0x40000000U) >> 24);
#endif
                fn_80261B50(*(s32 *)(slot + 0x4C), slot[0xF]);
            }
            break;
        }
    }
}

#pragma optimization_level reset
#pragma global_optimizer on
void fn_8024C5C8(void);
#pragma optimization_level 3
void fn_8024C5CC(u32 arg0);
#pragma optimization_level reset
/* Find the index of an active sound slot with the given instance id, or -1. */
s32 fn_8024C664(u32 id);


void fn_8024C7C4(s8 *arg0, s8 *arg1);


void fn_8024C7F8(void *arg0, s8 arg1, s8 arg2, s8 arg3);


void fn_8024C808(void *arg0, u8 arg1, u8 arg2, u8 arg3,
                 u8 arg4, u8 arg5);


void fn_8024C84C(u32 arg0);
#pragma global_optimizer off
static inline u32 Sound_FindFreeIn(u8 *base) {
    u32 index;
    u8 *scan = base;
    for (index = 0; index < 64; scan += 0x68, index++) {
        if (scan[0xC] == 0) break;
    }
    return index;
}
static inline s32 Sound_FindMatchingSlot(u32 id,u8 *scan) { s32 i; for(i=0;i<64;i++,scan+=0x68) if(scan[0xc] && id==*(u32*)(scan+4)) return i; return -1; }
static inline s32 Sound_FindActiveIn(u8 *base, u32 id) {
    s32 i;
    u8 *scan = base;
    for (i = 0; i < 64; scan += 0x68, i++) {
        if (scan[0xC] && id == *(u32 *)(scan + 4)) return i;
    }
    return -1;
}
static inline u32 Sound_FindIdIn(u32 id, u8 *base) {
    u32 j;
    u8 *scan = base;
    for (j = 0; j < 64; scan += 0x68, j++) {
        if (scan[0xC] && id == *(u32 *)(scan + 4)) break;
    }
    return j;
}
u32 fn_8024C97C(s8 a,s32 b,s32 c,s32 d,s8 e,s8 f,s8 g,s8 h,u8 p,u8 q,u32 flags,s32 data,s32 extra,s16 *coef);
#pragma global_optimizer on
s32 fn_8024CE1C(s32 arg0, s32 arg1);
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
void fn_8024CE60(u32 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);
#pragma push
#pragma optimization_level 3
void fn_8024D3C4(u32 arg0, u32 arg1);
#pragma push
#pragma optimization_level 4
#pragma global_optimizer off
void fn_8024DA2C(u32 arg0);
#pragma pop
s32 fn_8024E100(u32 arg0);
#pragma pop
void fn_8024E758(u32 arg0);
#pragma global_optimizer on
s32 fn_8024EE6C(u16 id, s32 data);

s32 fn_8024F05C(u16 id);
#pragma global_optimizer on

#pragma global_optimizer on

#pragma dont_inline reset

/* Insert or bump-ref a sample key in the sorted table; returns 1 if a new entry was added. */
s32 fn_8024F1D8(u16 id, s32 data, s16 type);


s32 fn_8024F420(u16 id);


/* Insert or ref an audio-wave key by id into the sorted table; returns 1 if newly inserted. */
s32 fn_8024F5E4(u16 id, s32 data);


s32 fn_8024F7E8(u16 id);


s32 fn_8024F964(void *entries, s32 data);


s32 fn_8024FACC(void *arg0);
#pragma optimization_level 3
#pragma opt_strength_reduction off
s32 fn_8024FCA8(u16 id, void *arg1);
#pragma opt_strength_reduction reset
#pragma optimization_level reset
s32 fn_8024FD80(u16 id, s32 arg1);


s32 fn_8024FE1C(u16 arg0, void *arg1, u16 arg2);


s32 fn_8024FF5C(u16 arg0);
#pragma opt_strength_reduction off
s32 fn_80250128(u16 id, s32 data);
#pragma opt_strength_reduction off
/* Decrement audio table ref for id; remove the entry when the last ref drops. */
s32 fn_80250414(u16 id);
#pragma opt_strength_reduction on
s32 fn_80250698(void *arg0, void *arg1);


void *fn_802506A8(u32 arg0);


s32 fn_80250734(u16 *arg0, u16 *arg1);


/* Look up an audio group entry by id across lbl_803542B8 and fill out. */
s32 fn_80250744(u16 id, void *out);


s32 fn_80250874(void *arg0, void *arg1);


s32 fn_80250884(u16 id);


s32 fn_802508E0(u16 id);


s32 fn_8025093C(void *arg0, void *arg1);


s32 fn_8025094C(u16 arg0, u16 *arg1);


s32 fn_802509C8(u16 *arg0, u16 *arg1);


int fn_802509D8(int arg0);


void fn_80250A74(s32 arg0, s32 arg1);


int fn_80250B58(void *arg0, u32 *arg1);
#pragma opt_strength_reduction off
s32 fn_80250E48(void *arg0, u32 *arg1);
#pragma scheduling on
void fn_80250F18(void *arg0, u32 *arg1);
#pragma scheduling reset
void fn_8025106C(void *arg0, u32 *arg1);


/* Synth seq cmd: set or add voice volume (0..0x7F), store fine byte, apply if active. */
s32 fn_802511F8(void *voice, u32 *cmd);
#pragma dont_inline on
void fn_802512D0(void *arg0, void *arg1);
#pragma dont_inline reset

#pragma global_optimizer off
void fn_802514D0(u8 *voice, u32 *command);
#pragma global_optimizer reset
void fn_8025164C(void *arg0);
#pragma fp_contract off
void fn_802517EC(void *arg0, u32 *arg1);
#pragma fp_contract on
/* Build ADSR envelope from packed channel params and apply it to the synth voice. */
void fn_80251A44(SynthVoice *sv, u32 *paramsIn);
#pragma push
#pragma opt_lifetimes off
void fn_80251B70(void *arg0, u32 *arg1);
#pragma pop
void fn_80251DEC(Voice *arg0, u32 *arg1);


void fn_80251E88(Voice *arg0, u32 *arg1);
#pragma use_lmw_stmw on
void fn_80251F24(void *arg0, u32 *arg1);
#pragma use_lmw_stmw reset
void fn_80252058(void *arg0, u32 *arg1);


void fn_80252188(void *arg0, u32 *arg1);
#pragma push
#pragma optimization_level 4
void fn_802522C4(void *arg0, u32 *arg1);
#pragma pop
void fn_80252460(void *voice, u32 *step);


void fn_80252564(void *voice, u32 *step);


void fn_80252668(void *voice, u32 *step);


void fn_8025276C(void *voice, u32 *step);


void fn_80252870(void *voice, u32 *step);


void fn_80252974(void *voice, u32 *step);
#pragma optimization_level 4
#pragma global_optimizer on
#pragma use_lmw_stmw on
void fn_80252A78(void *voice, u32 *step);
#pragma use_lmw_stmw reset
#pragma global_optimizer reset
#pragma optimization_level reset
void fn_80252B7C(void *voice, u32 *step);
#pragma global_optimizer on
void fn_80252C80(void *voice, u32 *step);


void fn_80252D84(void *voice, u32 *step);


void fn_80252E88(void *voice, u32 *step);


void fn_80252F8C(void *voice, u32 *step);


void fn_80253090(void *voice, u32 *step);


void fn_80253194(void *voice, u32 *step);


void fn_80253298(void *voice, u32 *step);
#pragma optimization_level 3
#pragma global_optimizer off
#pragma use_lmw_stmw off
void fn_8025339C(void *voice, u32 *step);
#pragma global_optimizer reset
#pragma use_lmw_stmw reset
#pragma optimization_level reset
#pragma optimization_level 3
#pragma global_optimizer off
#pragma use_lmw_stmw off
void fn_80253518(void *voice, u32 *step);
#pragma use_lmw_stmw reset
#pragma global_optimizer reset
#pragma optimization_level reset

void fn_80253694(void *arg0, u32 *cmd);


s16 fn_802537F8(SynthVmState *arg0, u32 arg1, s32 arg2);


static inline s16 fn_80253860_VarGet(SynthVmState *arg0, u32 ctrl, u8 index) {
    u16 fn_80260F18(SynthVmState *, s32);
    extern s32 lbl_8034CB74[];
    s32 val;
    u8 idx;

    if (ctrl != 0) {
        val = (u16)fn_80260F18(arg0, index);
    } else {
        idx = (u8)(index & 0x1F);
        if (idx < 16) {
            val = arg0->regs[idx];
        } else {
            val = lbl_8034CB74[idx - 16];
        }
    }
    return (s16)val;
}

void fn_80253860(SynthVmState *arg0, u32 *arg1, u8 op);
#pragma opt_common_subs off
void fn_80253A80(void *arg0, u32 *arg1, u8 arg2);
#pragma opt_common_subs reset
extern void (*lbl_803689AC)(u32,u32);
#pragma opt_strength_reduction off
void fn_80253BCC(SynthVmState *arg0, void *arg1);
#pragma opt_strength_reduction on
void fn_80253E10(SynthVmState *arg0, u32 *arg1);


void fn_80253E90(u8 *self, u32 *arg1);
#pragma push
#pragma auto_inline off
void fn_80253F6C(void *arg0);
#pragma pop
void fn_80254F00(u32 arg0);


void fn_8025539C(void *arg0);

void fn_80255054(void *arg0);


void fn_80255100(void *arg0);


void fn_802551F0(void *arg0, u32 arg1);


void fn_802552F8(void *arg0);


void fn_8025539C(void *voice);


/* Set synth voice run-state; unlink from idle when leaving 0, clear schedule when entering 2. */
void fn_802554A4(void *voice, s32 newState);


s32 fn_802555A0(
    u16 arg0, u8 arg1, u32 arg2, u32 arg3,
    u32 arg4, u8 arg5, u8 arg6, u8 arg7,
    u8 arg8, u8 arg9, u16 arg10, u16 arg11,
    u8 arg12, u8 arg13, u8 arg14, u32 arg15);


void fn_802559D8(void);


void fn_80255A40(void);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
void fn_80255B20(void *arg0);
#pragma pop
s32 fn_80255E88(void *arg0);


u32 fn_80255E9C(SynthVoice *sv, u32 isMaster);
#pragma opt_peephole off
