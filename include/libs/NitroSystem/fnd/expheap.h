#ifndef LIBS_NITROSYSTEM_FND_EXPHEAP_H
#define LIBS_NITROSYSTEM_FND_EXPHEAP_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSystem/fnd/list.h"

typedef struct NNSiFndExpHeapHead NNSiFndExpHeapHead;
typedef struct NNSiFndExpHeapMBlockHead NNSiFndExpHeapMBlockHead;
typedef struct NNSiFndExpMBlockList NNSiFndExpMBlockList;
typedef struct NNSiMemRegion NNSiMemRegion;
typedef struct UnkExpHead_020c0444 UnkExpHead_020c0444;
typedef struct UnkExpHeap_020c0444 UnkExpHeap_020c0444;
typedef struct W42ExpHead W42ExpHead;
typedef struct W42HeapHead_InitExpHeap W42HeapHead_InitExpHeap;
typedef struct W42Link W42Link;
typedef struct W42List W42List;

#define EXPHEAP_SIGNATURE     0x45585048   /* "EXPH" */

struct NNSiFndExpHeapHead {
    /* 000 */ NNSiFndExpMBlockList mbFreeList;  /* sorted by address */
    /* 008 */ NNSiFndExpMBlockList mbUsedList;
    /* 010 */ u16 groupID;  /* given to new blocks; the network heap of the game stores a tag here */
    /* 012 */ u16 feature;  /* bit 0: allocation mode */
};

struct NNSiFndExpHeapMBlockHead {
    /* 000 */ u16 signature;  /* FR or UD */
    /* 002 */ u16 attribute;  /* bits 0..7 group id, 8..14 alignment padding before the head, 15 direction (1 = from tail) */
    /* 004 */ u32 blockSize;  /* without this head */
    /* 008 */ struct NNSiFndExpHeapMBlockHead *pMBHeadPrev;
    /* 00c */ struct NNSiFndExpHeapMBlockHead *pMBHeadNext;
};

struct NNSiMemRegion {
    /* 000 */ void *start;
    /* 004 */ void *end;
};

struct W42ExpHead {
    NNSiFndExpMBlockList freeList;
    NNSiFndExpMBlockList usedList;
    u16 group;
    union {
        u16 word;
        struct {
            u16 mode : 1;
            u16 rest : 15;
        } bits;
    } attr;
};

struct W42Link {
    void *prev;
    void *next;
};

struct W42HeapHead_InitExpHeap {
    u32 sig;
    W42Link link;
    W42List children;
    u32 start;
    u32 end;
    union {
        u32 word;
        struct {
            u32 opt : 8;
            u32 rest : 24;
        } bits;
    } attr;
};

struct UnkExpHead_020c0444 {
    NNSiFndExpMBlockList freeList;
    NNSiFndExpMBlockList usedList;
    u16 group;
    union {
        u16 word;
        struct {
            u16 mode : 1;
            u16 rest : 15;
        } bits;
    } attr;
};

struct UnkExpHeap_020c0444 {
    W42HeapHead_InitExpHeap head;
    UnkExpHead_020c0444 exp;
};

#ifdef __cplusplus
extern "C" {
#endif

void GetRegionOfMBlock(NNSiMemRegion *out, NNSiFndExpHeapMBlockHead *h);
s32 RemoveMBlock(u8 *p0, u8 *p1);
s32 InsertMBlock(u8 *p0, u8 *p1, u8 *p2);
NNSiFndExpHeapMBlockHead *InitMBlock(const NNSiMemRegion *r, u16 v);
UnkExpHeap_020c0444 *InitExpHeap(UnkExpHeap_020c0444 *h, u32 end, u16 opt);
void *AllocUsedBlockFromFreeBlock(NNSiFndExpHeapHead *e, NNSiFndExpHeapMBlockHead *blk, void *addr, u32 size, u16 dir);
void *AllocFromHead_expheap(W42ExpHead *heap, u32 size, s32 align);
void *AllocFromTail_expheap(W42ExpHead *e, u32 size, s32 align);
BOOL RecycleRegion(NNSiFndExpHeapHead *e, const NNSiMemRegion *r);
void *NNS_FndCreateExpHeapEx(void *start, u32 size, u16 opt);
void NNS_FndDestroyExpHeap(s32 p0);
void *NNS_FndAllocFromExpHeapEx(void *heap, u32 size, s32 align);
void NNS_FndFreeToExpHeap(void *heap, void *mem);
u16 NNS_FndSetGroupIDForExpHeap(void *heap, u16 id);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_FND_EXPHEAP_H */
