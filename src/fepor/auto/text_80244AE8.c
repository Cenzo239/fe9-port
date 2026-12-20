// Segment 0x80244ae8-0x80245014 of fepor unit sound_80243FB8 (tools/carve.py).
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
void fn_80244AE8(s32 arg0) {
 extern SynthVoice *lbl_80368970; extern SynthVoice *lbl_80368974;
 extern SynthVoice lbl_8033F990[]; extern VidList *lbl_80368964;
 void fn_80257224(s32);
 u32 id, vid; SynthVoice *p, *sv; VidList *tail; u32 i; VidList *node; SynthVoice *walk; SynthVoice *walk2; SynthVoice *walk3;
 vid=arg0&0x7FFFFFFF;
 for(p=lbl_80368974;p!=NULL;p=p->next) {
  if(p->vid==vid) {id=p->id|(arg0&0x80000000);goto found;}
 }
 for(p=lbl_80368970;p!=NULL;p=p->next) {
  if(p->vid==vid) {id=p->id|(arg0&0x80000000);goto found;}
 }
 id=-1;
found:
 if((u32)(id+0x10000)!=0xFFFF) {
  if(!(id&0x80000000)) {
   sv=&lbl_8033F990[id];
   if(sv->state==1) {
    if(sv->prev!=NULL) sv->prev->next=sv->next;
    else lbl_80368974=sv->next;
    if(sv->next!=NULL) sv->next->prev=sv->prev;
    sv->next=lbl_80368970;
    if(lbl_80368970!=NULL) lbl_80368970->prev=sv;
    sv->prev=(SynthVoice *)(i=0);
    lbl_80368970=sv;
    sv->state=2;
    for(walk=sv;i<2;i++,walk=(SynthVoice*)((u8*)walk+4)) {
     for(node=walk->lists[0];node!=NULL;node=node->next) fn_80257224(node->vid);
    }
    walk2=(SynthVoice *)sv->listE6C;
    while(walk2!=NULL) {
     fn_80257224(((VidList *)walk2)->vid);
     walk2=(SynthVoice *)((VidList *)walk2)->next;
    }
    for(i=0,walk3=sv;i<2;i++,walk3=(SynthVoice*)((u8*)walk3+4)) {
     tail=walk3->lists[0];
     if(tail!=NULL) {
      while(tail->next!=NULL) tail=tail->next;
      if(lbl_80368964!=NULL) {tail->next=lbl_80368964;lbl_80368964->prev=tail;}
      lbl_80368964=walk3->lists[0]; walk3->lists[0]=NULL;
     }
    }
    tail=sv->listE6C;
    if(tail!=NULL) {
     while(tail->next!=NULL) tail=tail->next;
     if(lbl_80368964!=NULL) {tail->next=lbl_80368964;lbl_80368964->prev=tail;}
     lbl_80368964=sv->listE6C;sv->listE6C=NULL;
    }
   }
  } else {
   sv=&lbl_8033F990[id&0x7FFFFFFF];
   if(sv->state!=0) sv->unkEFA|=8;
  }
 }
}

void fn_80244D64(s32 arg0) {
    extern SynthVoice *lbl_80368970;
    extern SynthVoice *lbl_80368974;
    extern SynthVoice *lbl_8036896C;
    extern SynthVoice lbl_8033F990[];
    extern VidList *lbl_80368964;
    void fn_80257224(u32);
    VidList *node;
    SynthVoice *sv;
    u32 i;
    SynthVoice *walk;
    s32 off;
    VidList *tail;
    VidList **listpp;
    u32 id;
    u32 vid;
    SynthVoice *p;

    vid = arg0 & 0x7FFFFFFF;
    p = lbl_80368974;
    goto loop1_test;
loop1:
    if (p->vid == vid) {
        id = p->id | (arg0 & 0x80000000);
        goto found;
    }
    p = p->next;
loop1_test:
    if (p != NULL) {
        goto loop1;
    }
    p = lbl_80368970;
    goto loop2_test;
loop2:
    if (p->vid == vid) {
        id = p->id | (arg0 & 0x80000000);
        goto found;
    }
    p = p->next;
loop2_test:
    if (p != NULL) {
        goto loop2;
    }
    id = -1;
found:
    if ((u32)(id + 0x10000) != 0xFFFF) {
        if (!(id & 0x80000000)) {
            off = id * 0x1888;
            sv = (SynthVoice *)((u8 *)lbl_8033F990 + off);
            switch (sv->state) {
            case 1:
                if (sv->prev != NULL) {
                    sv->prev->next = sv->next;
                } else {
                    lbl_80368974 = sv->next;
                }
                i = 0;
                walk = sv;
            loop_a:
                node = walk->lists[0];
                goto loop_a_inner_test;
            loop_a_inner:
                fn_80257224(node->vid);
                node = node->next;
            loop_a_inner_test:
                if (node != NULL) {
                    goto loop_a_inner;
                }
                i += 1;
                walk = (SynthVoice *)((u8 *)walk + 4);
                if (i < 2) {
                    goto loop_a;
                }
                off = (s32)lbl_8033F990 + off;
                listpp = (VidList **)(off + 0xE6C);
                node = *listpp;
                goto loop_b_test;
            loop_b:
                fn_80257224(node->vid);
                node = node->next;
            loop_b_test:
                if (node != NULL) {
                    goto loop_b;
                }
                tail = sv->lists[0];
                if (tail != NULL) {
                    goto find_tail1_test;
                find_tail1:
                    tail = tail->next;
                find_tail1_test:
                    if (tail->next != NULL) {
                        goto find_tail1;
                    }
                    if (lbl_80368964 != NULL) {
                        tail->next = lbl_80368964;
                        lbl_80368964->prev = tail;
                    }
                    lbl_80368964 = sv->lists[0];
                    sv->lists[0] = NULL;
                }
                {
                    SynthVoice *sv4 = (SynthVoice *)((u8 *)sv + 4);
                    tail = sv4->lists[0];
                    if (tail != NULL) {
                        goto find_tail2_test;
                    find_tail2:
                        tail = tail->next;
                    find_tail2_test:
                        if (tail->next != NULL) {
                            goto find_tail2;
                        }
                        if (lbl_80368964 != NULL) {
                            tail->next = lbl_80368964;
                            lbl_80368964->prev = tail;
                        }
                        lbl_80368964 = sv4->lists[0];
                        sv4->lists[0] = NULL;
                    }
                }
                tail = *listpp;
                if (tail != NULL) {
                    goto find_tail3_test;
                find_tail3:
                    tail = tail->next;
                find_tail3_test:
                    if (tail->next != NULL) {
                        goto find_tail3;
                    }
                    if (lbl_80368964 != NULL) {
                        tail->next = lbl_80368964;
                        lbl_80368964->prev = tail;
                    }
                    lbl_80368964 = *listpp;
                    *listpp = NULL;
                }
                break;
            case 2:
                if (sv->prev != NULL) {
                    sv->prev->next = sv->next;
                } else {
                    lbl_80368970 = sv->next;
                }
                break;
            }
            if (sv->next != NULL) {
                sv->next->prev = sv->prev;
            }
            sv->state = 0;
            if (lbl_8036896C != NULL) {
                lbl_8036896C->prev = sv;
            }
            sv->next = lbl_8036896C;
            sv->prev = NULL;
            lbl_8036896C = sv;
        } else {
            sv = &lbl_8033F990[id & 0x7FFFFFFF];
            if (sv->state != 0) {
                *(s32 *)((u8 *)sv + 0xEFC) = 0;
            }
        }
    }
}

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
StreamQueueNode *fn_80246288(StreamQueueNode *arg0, u8 arg1, u32 *arg2);
#pragma opt_strength_reduction reset
void fn_80246D48(void);
#pragma dont_inline reset

#pragma opt_strength_reduction off
s32 fn_80246EBC(u8 arg0,u32 arg1);


void fn_80247358(u32 arg0);
#pragma opt_common_subs reset
#pragma opt_loop_invariants reset
#pragma opt_strength_reduction reset
