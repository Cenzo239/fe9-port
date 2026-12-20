// Segment 0x80253f6c-0x80254f00 of fepor unit text_80253E90 (tools/carve.py).
// Segment 0x80253e90-0x80254f00 of fepor unit text_80249DD0 (tools/carve.py).
/* Functions from 0x8022CD68 to 0x80267A7C, found by decomp-toolkit. */
#include "common.h"
extern const f32 lbl_8036C264;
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

void fn_80249DD0(s32 arg0);


void fn_80249E14(void *arg0);


void fn_80249E3C(s32 arg0);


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
// hoisted
#pragma cplusplus off
void *memset(void *, s32, u32);
#pragma cplusplus reset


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


void fn_8024BA38(u8 arg0,u32 arg1,s32 arg2,u8 arg3,u32 arg4,u32 arg5,s32 arg6,u8 arg7,u32 arg8);
#pragma optimization_level 2
void fn_8024BB90(void);
#pragma optimization_level reset
void fn_8024BC58(void *arg0);


void fn_8024BCE4(void);
#pragma optimization_level reset
#pragma global_optimizer on
void fn_8024C5C8(void);
#pragma optimization_level 3
void fn_8024C5CC(u32 arg0);
#pragma optimization_level reset
/* Find the index of an active sound slot with the given instance id, or -lbl_8036C264 */
s32 fn_8024C664(u32 id);


void fn_8024C7C4(s8 *arg0, s8 *arg1);


void fn_8024C7F8(void *arg0, s8 arg1, s8 arg2, s8 arg3);


void fn_8024C808(void *arg0, u8 arg1, u8 arg2, u8 arg3,
                 u8 arg4, u8 arg5);


void fn_8024C84C(u32 arg0);
#pragma global_optimizer off
u32 fn_8024C97C(s8 a,s32 b,s32 c,s32 d,s8 e,s8 f,s8 g,s8 h,u8 p,u8 q,u32 flags,s32 data,s32 extra,s16 *coef);
#pragma global_optimizer on
s32 fn_8024CE1C(s32 arg0, s32 arg1);
#pragma global_optimizer off
void fn_8024CE60(u32 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);


void fn_8024D3C4(u32 arg1, u32 arg0);
#pragma global_optimizer off
void fn_8024DA2C(u32 arg0);

s32 fn_8024E100(u32 arg0);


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


void fn_80251B70(void *arg0, u32 *arg1);


void fn_80251DEC(Voice *arg0, u32 *arg1);


void fn_80251E88(Voice *arg0, u32 *arg1);
#pragma use_lmw_stmw on
void fn_80251F24(void *arg0, u32 *arg1);
#pragma use_lmw_stmw reset
void fn_80252058(void *arg0, u32 *arg1);


void fn_80252188(void *arg0, u32 *arg1);


void fn_802522C4(void *arg0, u32 *arg1);


void fn_80252460(void *voice, u32 *step);


void fn_80252564(void *voice, u32 *step);


void fn_80252668(void *voice, u32 *step);


void fn_8025276C(void *voice, u32 *step);


void fn_80252870(void *arg0, u32 *arg1);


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


void fn_80253F6C(void *arg0)
{
#ifdef __MWERKS__
#pragma auto_inline off
#endif
    void *fn_8025FF28(u8, u8);
    u8 fn_802601B0(u8, u8);
    void fn_80260174(u8, u8, u8);
    void fn_80257614(void *);
    void fn_802618E4(s32);
    void fn_80260BE4(u8 *);
    void fn_80255B20(void *);
    void fn_802567B0(void *);
    void fn_80255100(void *);
    s32 fn_802607F4(void *);
    u16 fn_802611F8(void);
    void *fn_802506A8(u32);
    int fn_80250B58(void *, u32 *);
    void fn_80250F18(void *, u32 *);
    void fn_8025106C(void *, u32 *);
    void fn_802517EC(void *, u32 *);
    void fn_80251F24(void *, u32 *);
    void fn_80251DEC(Voice *, u32 *);
    void fn_80252058(void *, u32 *);
    void fn_802512D0(void *, void *);
    void fn_80249E14(void *);
    void fn_80252188(void *, u32 *);
    void fn_80251E88(Voice *, u32 *);
    void fn_80251A44(SynthVoice *, u32 *);
    void fn_802522C4(void *, u32 *);
    s32 fn_802511F8(void *, u32 *);
    u32 fn_802575A0(void *);
    void fn_80253694(void *, u32 *);
    void fn_802514D0(u8 *, u32 *);
    u32 fn_802622F8(u32);
    void fn_8025164C(void *);
    void fn_80251B70(void *, u32 *);
    s32 fn_80250E48(void *, u32 *);
    void fn_80253BCC(SynthVmState *, void *);
    void fn_80253E10(SynthVmState *, u32 *);
    void fn_8026171C(s32, s32);
    void fn_80256054(void *, u8);
    void fn_80252460(void *, u32 *);
    void fn_80252564(void *, u32 *);
    void fn_80252668(void *, u32 *);
    void fn_8025276C(void *, u32 *);
    void fn_80252870(void *, u32 *);
    void fn_80252974(void *, u32 *);
    void fn_80252A78(void *, u32 *);
    void fn_80252E88(void *, u32 *);
    void fn_80252F8C(void *, u32 *);
    void fn_80253090(void *, u32 *);
    void fn_80252B7C(void *, u32 *);
    void fn_80252C80(void *, u32 *);
    void fn_80252D84(void *, u32 *);
    void fn_8025339C(void *, u32 *);
    void fn_80253518(void *, u32 *);
    void fn_8026146C(s32 *);
    void fn_80253E90(u8 *, u32 *);
    void fn_80261C40(s32, s32);
    void fn_80261C6C(s32, s32);
    void fn_80253194(void *, u32 *);
    void fn_80253298(void *, u32 *);
    void fn_80253860(SynthVmState *, u32 *, u8);
    void fn_80261014(SynthVmState *, s32, s16);
    void fn_80253A80(void *, u32 *, u8);
    void fn_80249D6C(void *);
    u16 fn_8025FC64(u8, u8, u8);
    extern u32 lbl_80368A20[2];
    extern u32 *lbl_80368A38;
    extern s32 lbl_8034CB74[];
    extern s32 lbl_803689A8;
    extern s32 lbl_80368A28, lbl_80368A2C;
    extern u8 lbl_8034C110[];

    u8 *v = (u8 *)arg0;
    u32 done;
    u8 *sd;
    u32 *cmd;
    u32 i;
    u32 insn;
    u32 *pc;
    u8 *p;
    u8 key;
    u32 id;
    s32 value;
    s32 phase;
    s32 time;

    if (*(u64 *)(v + 0x114) & 3ULL) {
        if (*(u64 *)(v + 0x114) & 1ULL) {
            *(u64 *)(v + 0x114) &= ~1ULL;
            fn_802618E4((u8)*(u32 *)(v + 0xF4));
        }
        *(u32 *)(v + 0x174) = *(u32 *)(v + 0x184) = v[0x215] << 16;
        *(u32 *)(v + 0x178) = *(u32 *)(v + 0x188) = 0;
        *(u32 *)(v + 0x158) = v[0x214] << 16;
        v[0x196] = 0;
        *(u32 *)(v + 0x15C) = *(u32 *)(v + 0x158);
        v[0x121] = v[0x216];
        v[0x122] = v[0x217];
        v[0x123] = v[0x218];
        v[0x120] = v[0x219];
        v[0x197] = v[0x21C];
        v[0x106] = 0;
        *(u16 *)(v + 0x154) = 0;
        *(u16 *)(v + 0x170) = 0;
        fn_80260BE4(v);
        key = fn_802601B0(v[0x121], v[0x122]);
        if (key != 255) {
            v[0x132] = key;
        } else {
            v[0x132] = v[0x131];
        }
        fn_80260174(v[0x121], v[0x122], v[0x131]);
        fn_80257614(v);
        v[0x11E] = v[0x21A];
        v[0x11F] = v[0x21B];
        *(u32 *)(v + 0x140) = 0;
        *(u32 *)(v + 0x138) = 0x6400;
        v[0x133] = 0;
        if (v[0x121] != 255) {
            *(u16 *)(v + 0x134) = fn_8025FC64(0x41, v[0x121], v[0x122]);
        } else {
            *(u16 *)(v + 0x134) = 0;
        }
        p = fn_8025FF28(v[0x121], v[0x122]);
        v[0x1DA] = p[0];
        v[0x1DB] = p[0];
        *(u32 *)(v + 0x1E0) = *(u32 *)(p + 1);
        *(u32 *)(v + 0x1E4) = *(u32 *)(p + 5);
        v[0x194] = 0x80;
        v[0x195] = 0;
        *(u16 *)(v + 0xAA) = 0;
        v[0x1BC] = 0;
        v[0x1BD] = 0;
        *(u32 *)(v + 0x1A4) = 0;
        *(u32 *)(v + 0x1A8) = 0;
        *(u32 *)(v + 0x1C4) = 0;
        *(u16 *)(v + 0x1C8) = 0;
        *(u16 *)(v + 0x1CA) = 0x7FFF;
        *(u32 *)(v + 0x1D0) = 0;
        *(u16 *)(v + 0x1D4) = 0;
        *(u16 *)(v + 0x1D6) = 0x7FFF;
        *(u32 *)(v + 0x50) = 0;
        *(u32 *)(v + 0x54) = 0;
        *(u32 *)(v + 0x58) = 0;
        v[0x68] = 0;
        *(u32 *)(v + 0x124) = -1;
        *(u32 *)(v + 0x128) = -1;
        *(u16 *)(v + 0x12C) = 0xFFFF;
        *(u16 *)(v + 0x1DC) = 0x2000;
        *(u16 *)(v + 0x454) = 0;
        *(u64 *)(v + 0x114) &= 8ULL;
#if TARGET_PC /* synth voice cFlags (u64 at 0x114): its 32-bit halves in host order */
        *(u32 *)(v + 0x118) |= 0x3000;
#else
        *(u32 *)(v + 0x114) |= 0x3000;
#endif
        memset(v + 0xAC, 0, 0x40);
        *(u64 *)(v + 0xA0) = *(u64 *)&lbl_80368A28;
        *(u64 *)(v + 0x90) = *(u64 *)&lbl_80368A28;
        fn_80249D6C(v);
    }

    *(u8 *)&lbl_80368A38 = 0;
    sd = lbl_8034C110;
    cmd = lbl_80368A20;
    do {
        if (++*(u8 *)&lbl_80368A38 > 32) {
            break;
        }
        pc = *(u32 **)(v + 0x38);
        done = 0;
        lbl_80368A20[0] = pc[0];
        cmd[1] = pc[1];
        *(u32 **)(v + 0x38) = pc + 2;
        insn = lbl_80368A20[0];
        switch (insn & 0x7F) {
        case 0x00:
            fn_80255B20(v);
            fn_802567B0(v);
            done = 1;
            break;
        case 0x01:
            fn_80255B20(v);
            fn_802567B0(v);
            done = 1;
            break;
        case 0x02:
            if (*(u16 *)(v + 0x12E) >= (s32)(u8)(insn >> 8)) {
                p = fn_802506A8(insn >> 16);
                if (p != NULL) {
                    *(u8 **)(v + 0x34) = p;
                    *(u8 **)(v + 0x38) = p + (u16)cmd[1] * 8;
                }
            }
            break;
        case 0x03:
            if ((u8)(*(u32 *)(v + 0x158) >> 16) >= (u32)(u8)(insn >> 8)) {
                p = fn_802506A8(insn >> 16);
                if (p != NULL) {
                    *(u8 **)(v + 0x34) = p;
                    *(u8 **)(v + 0x38) = p + (u16)cmd[1] * 8;
                }
            }
            break;
        case 0x04:
            done = fn_80250B58(v, lbl_80368A20);
            break;
        case 0x05:
            fn_80250F18(v, lbl_80368A20);
            break;
        case 0x06:
            p = fn_802506A8(insn >> 16);
            if (p != NULL) {
                *(u8 **)(v + 0x34) = p;
                *(u8 **)(v + 0x38) = p + (u16)cmd[1] * 8;
                value = 0;
            } else {
                fn_80255B20(v);
                fn_802567B0(v);
                value = 1;
            }
            done = value;
            break;
        case 0x07:
#if TARGET_PC /* macro step words are in host order (musyx_data.cpp): byte 6 of the console's step = byte 5 */
            ((u8 *)cmd)[5] = 1;
#else
            ((u8 *)cmd)[6] = 1;
#endif
            done = fn_80250B58(v, lbl_80368A20);
            break;
        case 0x08:
            fn_8025106C(v, lbl_80368A20);
            break;
        case 0x09: {
            u32 high;
            u32 note;
            u8 *voices;
            u32 voiceOffset;

            {
                insn = ((v[0x131] + (u8)(insn >> 8)) << 8) | (insn & 0xFFFF0000);
                for (i = 0; i < sd[0x210]; ++i) {
                    voices = (u8 *)lbl_803689A8;
                    id = insn | i;
                    if (id == *(u32 *)(voices + i * 0x458 + 0xF4) && id != 0xFFFFFFFF) {
                        p = voices + (u8)id * 0x458;
                        if (id == *(u32 *)(p + 0xF4)) {
                            fn_80255100(p);
                        }
                    }
                }
            }
            break;
        }
        case 0x0A:
            if (v[0x121] != 255 && (u8)((u32)fn_802607F4(v) >> 7) >= (u32)(u8)(lbl_80368A20[0] >> 8)) {
                p = fn_802506A8(lbl_80368A20[0] >> 16);
                if (p != NULL) {
                    *(u8 **)(v + 0x34) = p;
                    *(u8 **)(v + 0x38) = p + (u16)cmd[1] * 8;
                }
            }
            break;
        case 0x0B: {
            s32 note;
            u8 center;
            u8 scale;
            s32 pan;
            note = *(u16 *)(v + 0x12E);
            center = (u8)(insn >> 16);
            scale = (u8)(insn >> 8);
            pan = (insn >> 8) & 0xFF0000;
            value = (note - center) << 16;
            value = pan + ((value * (s8)scale) >> 7);
            *(s32 *)(v + 0x174) = *(s32 *)(v + 0x184) = value < 0 ? 0 : value > 0x7F0000 ? 0x7F0000 : value;
            break;
        }
        case 0x0C:
            fn_802517EC(v, lbl_80368A20);
            break;
        case 0x0D:
            fn_80251F24(v, lbl_80368A20);
            break;
        case 0x0E:
            fn_80251DEC((Voice *)v, lbl_80368A20);
            break;
        case 0x0F:
            fn_80252058(v, lbl_80368A20);
            break;
        case 0x10:
            fn_802512D0(v, lbl_80368A20);
            break;
        case 0x11:
            fn_802618E4((u8)*(u32 *)(v + 0xF4));
            break;
        case 0x12:
#if TARGET_PC /* synth voice cFlags (u64 at 0x114): its 32-bit halves in host order */
            *(u32 *)(v + 0x114) |= 0x80;
#else
            *(u32 *)(v + 0x118) |= 0x80;
#endif
            fn_80249E14(v);
            break;
        case 0x13:
            if ((u8)fn_802611F8() >= (u32)(u8)(lbl_80368A20[0] >> 8)) {
                p = fn_802506A8(lbl_80368A20[0] >> 16);
                if (p != NULL) {
                    *(u8 **)(v + 0x34) = p;
                    *(u8 **)(v + 0x38) = p + (u16)cmd[1] * 8;
                }
            }
            break;
        case 0x14:
            fn_80252188(v, lbl_80368A20);
            break;
        case 0x15:
            fn_80251E88((Voice *)v, lbl_80368A20);
            break;
        case 0x16:
            fn_80251A44((SynthVoice *)v, lbl_80368A20);
            break;
        case 0x17:
            fn_802522C4(v, lbl_80368A20);
            break;
        case 0x18:
            done = fn_802511F8(v, lbl_80368A20);
            break;
        case 0x19:
            *(u16 *)(v + 0x12E) = (insn >> 8) & 0x7F;
            *(s8 *)(v + 0x130) = (s8)(lbl_80368A20[0] >> 16);
            if (fn_802575A0(v) != 0) {
                fn_80260174(v[0x121], v[0x122], (u8)*(u16 *)(v + 0x12E));
            }
            lbl_80368A20[0] = 4;
            done = fn_80250B58(v, lbl_80368A20);
            break;
        case 0x1A: {
            u16 volume;
            u16 clamped;
            *(u16 *)(v + 0x12E) = v[0x132] + (s8)(u8)(insn >> 8);
            volume = *(u16 *)(v + 0x12E);
            if ((s16)volume < 0) {
                clamped = 0;
            } else {
                clamped = 0x7F;
                if (volume <= 0x7FU) {
                    clamped = volume;
                }
            }
            *(u16 *)(v + 0x12E) = clamped;
            *(s8 *)(v + 0x130) = (s8)(lbl_80368A20[0] >> 16);
            if (v[0x121] != 255) {
                fn_80260174(v[0x121], v[0x122], (u8)*(u16 *)(v + 0x12E));
            }
            lbl_80368A20[0] = 4;
            done = fn_80250B58(v, lbl_80368A20);
            break;
        }
        case 0x1B:
            fn_80253694(v, lbl_80368A20);
            break;
        case 0x1C:
            fn_802514D0(v, lbl_80368A20);
            break;
        case 0x1D:
            *(u32 *)(v + 0x1A4) = 0;
            v[0x1BC] = (u8)(lbl_80368A20[0] >> 8);
            *(u32 *)(v + 0x1B4) = v[0x1BC] << 16;
            value = (s16)(lbl_80368A20[0] >> 16);
            if (value >= 0) {
                value = fn_802622F8(value);
            } else {
                value = -fn_802622F8(-value);
            }
            *(u32 *)(v + 0x1AC) = (u32)value << 16;
            lbl_80368A20[0] = 0;
            done = fn_80250B58(v, lbl_80368A20);
            break;
        case 0x1E:
            *(u32 *)(v + 0x1A8) = 0;
            v[0x1BD] = (u8)(lbl_80368A20[0] >> 8);
            *(u32 *)(v + 0x1B8) = v[0x1BD] << 16;
            value = (s16)(lbl_80368A20[0] >> 16);
            if (value >= 0) {
                value = fn_802622F8(value);
            } else {
                value = -fn_802622F8(-value);
            }
            *(u32 *)(v + 0x1B0) = (u32)value << 16;
            lbl_80368A20[0] = 0;
            done = fn_80250B58(v, lbl_80368A20);
            break;
        case 0x1F:
            *(u32 *)(v + 0x128) = insn >> 8;
            *(u32 *)(v + 0x128) |= (u8)cmd[1];
            if (*(u32 *)(v + 0x124) != 0xFFFFFFFF) {
                fn_8025164C(v);
            }
            break;
        case 0x20:
            fn_80251B70(v, lbl_80368A20);
            break;
        case 0x21: {
            u32 scale = (u16)(insn >> 8);
            if ((insn >> 24) == 0) {
                *(u32 *)(v + 0x158) = ((*(u32 *)(v + 0x158) >> 5) * scale) >> 7;
            } else {
                *(u32 *)(v + 0x158) = ((*(u32 *)(v + 0x15C) >> 5) * scale) >> 7;
            }
            if (*(u32 *)(v + 0x158) > 0x7F0000) {
                *(u32 *)(v + 0x158) = 0x7F0000;
            }
#if TARGET_PC /* synth voice cFlags (u64 at 0x114): its 32-bit halves in host order */
            *(u32 *)(v + 0x118) |= 0x1000;
#else
            *(u32 *)(v + 0x114) |= 0x1000;
#endif
            break;
        }
        case 0x22:
            *(s16 *)(v + 0x154) = (s8)(insn >> 8) * 256;
            if (*(s16 *)(v + 0x154) >= 0) {
                *(s16 *)(v + 0x154) += ((s8)(lbl_80368A20[0] >> 16) * 256) / 100;
            } else {
                *(s16 *)(v + 0x154) -= ((s8)(lbl_80368A20[0] >> 16) * 256) / 100;
            }
            break;
        case 0x23: {
            u16 scale = (u16)(insn >> 8);
            f32 initial = (lbl_8036C264);
            *(u16 *)(v + 0x170) = scale;
            *(u16 *)(v + 0x172) = (u16)cmd[1];
            *(f32 *)(v + 0x16C) = initial;
            break;
        }
        case 0x24:
            if (v[0x8C] != 0) {
                *(u32 *)(v + 0x34) = *(u32 *)(v + 0x6C + v[0x8D] * 8);
                *(u32 *)(v + 0x38) = *(u32 *)(v + 0x70 + v[0x8D] * 8);
                v[0x8D] = (v[0x8D] - 1) & 3;
                --v[0x8C];
            }
            break;
        case 0x25:
            done = fn_80250E48(v, lbl_80368A20);
            break;
        case 0x28:
            p = fn_802506A8(insn >> 16);
            if (p != NULL) {
                key = (u8)(lbl_80368A20[0] >> 8);
                *(u8 **)(v + 0x50 + key * 4) = p;
                *(u8 **)(v + 0x5C + key * 4) = p + (u16)cmd[1] * 8;
                v[0x68] = 1;
                if (key == 0 && 0x10000000008ULL == (*(u64 *)(v + 0x114) & 0x10000000008ULL)) {
                    *(u64 *)(v + 0x114) |= 0x40000000000ULL;
                }
            }
            break;
        case 0x29:
            *(u32 *)(v + 0x50 + (u8)(insn >> 8) * 4) = 0;
            for (key = 0; key < 3; ++key) {
                if (*(u32 *)(v + 0x50 + key * 4) != 0) {
                    goto next_command;
                }
            }
            v[0x68] = 0;
            break;
        case 0x2A:
            fn_80253BCC((SynthVmState *)v, lbl_80368A20);
            break;
        case 0x2B:
            value = 0;
            if (v[0x440] != 0) {
                u32 idx = v[0x441];
                value = *(s32 *)(v + 0x444 + (u8)idx * 4);
                v[0x441] = (idx + 1) & 3;
                --v[0x440];
            }
            key = (lbl_80368A20[0] >> 8) & 0x1F;
            if (key < 16) {
                *(s32 *)(v + 0xAC + key * 4) = value;
            } else {
                lbl_8034CB74[key - 16] = value;
            }
            break;
        case 0x2C:
            fn_80253E10((SynthVmState *)v, lbl_80368A20);
            break;
        case 0x30:
            value = (*(u32 *)(v + 0x110) >> 15) + (s16)(insn >> 16);
            if (value < 0) {
                *(u32 *)(v + 0x110) = 0;
            } else if (value > 0xFFFF) {
                *(u32 *)(v + 0x110) = 0x7FFF8000;
            } else {
                *(u32 *)(v + 0x110) = value << 15;
            }
            {
                u32 age = *(u32 *)(v + 0x110) >> 15;
                u32 voiceId = *(u32 *)(v + 0xF4);
                fn_8026171C((u8)voiceId, (age & 0x00FFFFFF) | ((u32)v[0x10C] << 24));
            }
            break;
        case 0x31:
            *(u32 *)(v + 0x110) = (u32)(u16)(insn >> 16) << 15;
            {
                u32 age = *(u32 *)(v + 0x110) >> 15;
                u32 voiceId = *(u32 *)(v + 0xF4);
                fn_8026171C((u8)voiceId, (age & 0x00FFFFFF) | ((u32)v[0x10C] << 24));
            }
            break;
        case 0x32:
            lbl_8034CB74[(u8)(insn >> 8)] = (u8)(insn >> 16);
            break;
        case 0x33:
            v[0x1DA] = (u8)(insn >> 16);
            v[0x1DB] = (u8)(lbl_80368A20[0] >> 8);
            break;
        case 0x34:
            v[0x194] = (u8)(insn >> 8);
            v[0x195] = (u8)(lbl_80368A20[0] >> 16);
            break;
        case 0x35:
            *(u64 *)(v + 0x114) |= 0x10000ULL;
            break;
        case 0x36:
            fn_80256054(v, (u8)(insn >> 8));
            break;
        case 0x37:
            value = (s16)(v[0x10C] + (s16)(insn >> 16));
            fn_80256054(v, (u8)(value < 0 ? 0 : value > 255 ? 255 : value));
            break;
        case 0x38:
            if (cmd[1] != 0) {
                *(u16 *)(v + 0x10E) = (*(u32 *)(v + 0x110) >> 8) / cmd[1];
            } else {
                *(u16 *)(v + 0x10E) = 0;
            }
            break;
        case 0x39:
            {
                u32 velocity = *(u32 *)(v + 0x158);
                u32 base = insn >> 16;
                u32 amount = cmd[1];
                u32 age = base + (((u8)(velocity >> 16) * (s32)(u16)amount) >> 7);
                *(u32 *)(v + 0x110) = age > 60000U ? 0x75300000U : age << 15;
            }
            {
                u32 age = *(u32 *)(v + 0x110) >> 15;
                u32 voiceId = *(u32 *)(v + 0xF4);
                fn_8026171C((u8)voiceId, (age & 0x00FFFFFF) | ((u32)v[0x10C] << 24));
            }
            break;
        case 0x40:
            fn_80252460(v, lbl_80368A20);
            break;
        case 0x41:
            fn_80252564(v, lbl_80368A20);
            break;
        case 0x42:
            fn_80252668(v, lbl_80368A20);
            break;
        case 0x43:
            fn_8025276C(v, lbl_80368A20);
            break;
        case 0x44:
            fn_80252870(v, lbl_80368A20);
            break;
        case 0x45:
            fn_80252974(v, lbl_80368A20);
            break;
        case 0x46:
            fn_80252A78(v, lbl_80368A20);
            break;
        case 0x47:
            fn_80252E88(v, lbl_80368A20);
            break;
        case 0x48:
            fn_80252F8C(v, lbl_80368A20);
            break;
        case 0x49:
            fn_80253090(v, lbl_80368A20);
            break;
        case 0x4A:
            fn_80252B7C(v, lbl_80368A20);
            break;
        case 0x4B:
            fn_80252C80(v, lbl_80368A20);
            break;
        case 0x4C:
            fn_80252D84(v, lbl_80368A20);
            break;
        case 0x4D:
            fn_8025339C(v, lbl_80368A20);
            break;
        case 0x4E:
            fn_80253518(v, lbl_80368A20);
            break;
        case 0x50:
            time = insn >> 16;
            fn_8026146C(&time);
            p = v + (u8)(insn >> 8) * 12;
            if (*(u32 *)(p + 0x1C4) != 0) {
                phase = (u16)cmd[1];
                fn_8026146C(&phase);
                *(u32 *)(p + 0x1C0) = phase;
            }
            *(u32 *)(p + 0x1C4) = time;
            break;
        case 0x58:
            v[0x196] = (u8)(insn >> 8) != 0;
            v[0x197] = (u8)(lbl_80368A20[0] >> 16) == 0;
            break;
        case 0x59:
            fn_80253E90(v, lbl_80368A20);
            break;
        case 0x5A:
            fn_80261C40((u8)*(u32 *)(v + 0xF4), (u8)(insn >> 8));
            fn_80261C6C((u8)*(u32 *)(v + 0xF4), (u8)(lbl_80368A20[0] >> 16));
#if TARGET_PC /* synth voice cFlags (u64 at 0x114): its 32-bit halves in host order */
            *(u32 *)(v + 0x118) |= 0x800;
#else
            *(u32 *)(v + 0x114) |= 0x800;
#endif
            break;
        case 0x5E:
            fn_80253194(v, lbl_80368A20);
            break;
        case 0x5F:
            fn_80253298(v, lbl_80368A20);
            break;
        case 0x60:
            fn_80253860((SynthVmState *)v, lbl_80368A20, 0);
            break;
        case 0x61:
            fn_80253860((SynthVmState *)v, lbl_80368A20, 1);
            break;
        case 0x62:
            fn_80253860((SynthVmState *)v, lbl_80368A20, 2);
            break;
        case 0x63:
            fn_80253860((SynthVmState *)v, lbl_80368A20, 3);
            break;
        case 0x64:
            fn_80253860((SynthVmState *)v, lbl_80368A20, 4);
            break;
        case 0x65:
            value = (s16)cmd[1];
            key = (u8)(insn >> 16);
            if ((u8)(insn >> 8) != 0) {
                fn_80261014((SynthVmState *)v, key, (s16)value);
            } else {
                key &= 0x1F;
                if (key < 16) {
                    *(s32 *)(v + 0xAC + key * 4) = value;
                } else {
                    lbl_8034CB74[key - 16] = value;
                }
            }
            break;
        case 0x70:
            fn_80253A80(v, lbl_80368A20, 0);
            break;
        case 0x71:
            fn_80253A80(v, lbl_80368A20, 1);
            break;
        }
    next_command:
        ;
    } while (done == 0);
#ifdef __MWERKS__
#pragma auto_inline reset
#endif
}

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


void fn_80255B20(void *arg0);


s32 fn_80255E88(void *arg0);


u32 fn_80255E9C(SynthVoice *sv, u32 isMaster);
#pragma opt_peephole off
