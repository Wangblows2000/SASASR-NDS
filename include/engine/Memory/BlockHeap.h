#ifndef ENGINE_MEMORY_BLOCKHEAP_H
#define ENGINE_MEMORY_BLOCKHEAP_H

#include <nitro/types.h>
#include "base.h"

typedef struct BlockHeap BlockHeap;
typedef struct BlockHeapBlock BlockHeapBlock;
typedef struct BlockHeapStats BlockHeapStats;
typedef struct BlockHeapVisitor BlockHeapVisitor;
typedef struct BlockInfo BlockInfo;
typedef struct UnkHeap_0205e744 UnkHeap_0205e744;
typedef struct UnkObj_0205e880 UnkObj_0205e880;
typedef struct UnkVisitor_0205e8b0 UnkVisitor_0205e8b0;
typedef struct W18Blk W18Blk;
typedef struct W18BlkHeap W18BlkHeap;

#define BLOCK_FREE 1

struct BlockHeap {
    /* 000 */ void **vtable;  /* 0 GetStats, 4 Walk, 8 Check, c dtor (02053b74, seg18), 10 deletingDtor */
    /* 004 */ u32 unk_4;
    /* 008 */ const char *name;  /* "cScriptHeap" */
    /* 00c */ const char *group;  /* (raw) "Main" */
    /* 010 */ BlockHeapBlock *sentinel;  /* at the end of the memory, head of both lists */
    /* 014 */ void *base;
    /* 018 */ u32 size;  /* bytes between first block and sentinel */
};

struct BlockHeapBlock {
    /* 000 */ BlockHeapBlock *next;
    /* 004 */ u32 prevAndFree;  /* previous block, bit 0 = free */
    /* 008 */ BlockHeapBlock *nextFree;  /* only while free */
    /* 00c */ BlockHeapBlock *prevFree;  /* only while free */
};

struct BlockHeapStats {
    /* 000 */ u32 usedBytes;
    /* 004 */ u32 freeBytes;
    /* 008 */ u32 largestFree;
    /* 00c */ u32 usedCount;
    /* 010 */ u32 unk_10;  /* always 0 */
    /* 014 */ u32 unk_14;  /* same value as +c */
};

struct BlockHeapVisitor {
    /* 000 */ u8 pad_0[0x1];
};

struct BlockInfo {
    /* 000 */ BlockHeapBlock *block;
    /* 004 */ void *data;
    /* 008 */ u32 unk_8;  /* 0 */
    /* 00c */ u32 size;
    /* 010 */ u8 isUsed;
    /* 011 */ u8 unk_11;  /* 0 */
    /* 012 */ u8 pad_12[0x2];
    /* 014 */ char *text;  /* "F 0x..,sz n" free, "A 0x..,sz n" allocated */
    /* 018 */ u32 unk_18;  /* 0 */
    /* 01c */ u32 unk_1c;
    /* 020 */ u32 unk_20;
};

struct UnkHeap_0205e744 {
    u8 pad0[0x10];
    BlockHeapBlock *sent;
    u8 *base;
    u32 size;
};

struct W18Blk {
    struct W18Blk *next;
    u32 prev;
    struct W18Blk *fnext;
    struct W18Blk *fprev;
};

struct W18BlkHeap {
    u8 pad0[0x10];
    W18Blk *sentinel;
    u32 base;
    u32 size;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 BlockHeapVisitor_vtable[];
extern char data_0210a4f4[];
extern char data_0210a4fc[];
extern char data_0210a50c[];

void BlockHeapVisitor_dtor(void);
void BlockHeapVisitor_OnStats(void);
s32 BlockHeapVisitor_VisitBlock(void);
s32 BlockHeapVisitor_unk_0205e594(void);
s32 BlockHeapVisitor_deletingDtor(s32 p0);
void BlockHeap_Init(BlockHeap *p, u32 start, u32 size);
void *BlockHeap_Alloc(BlockHeap *h, u32 size);
void *BlockHeap_unk_0205e660(BlockHeap *h, u32 size);
void *BlockHeap_unk_0205e668(BlockHeap *h, u32 size);
void *BlockHeap_unk_0205e670(BlockHeap *h, u32 size);
void *BlockHeap_unk_0205e678(BlockHeap *h, u32 size);
void *BlockHeap_unk_0205e680(BlockHeap *h, u32 size);
void BlockHeap_Free(BlockHeap *h, void *ptr);
s32 BlockHeap_Realloc(s32 p0, s32 p1);
BOOL BlockHeap_Check(UnkHeap_0205e744 *h);
void BlockHeap_Dump(UnkObj_0205e880 *o);
BOOL BlockHeap_Walk(W18BlkHeap *h, UnkVisitor_0205e8b0 *v);
BOOL BlockHeap_GetBlockSize(void *o, u8 *p, s32 *out);
s32 BlockHeap_Contains(u8 *p0, s32 p1);
void BlockHeap_GetStats(BlockHeap *h, BlockHeapStats *out);
s32 BlockHeap_deletingDtor(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_MEMORY_BLOCKHEAP_H */
