#ifndef ENGINE_MEMORY_HEAP_H
#define ENGINE_MEMORY_HEAP_H

#include <nitro/types.h>
#include "base.h"

typedef struct Heap Heap;
typedef struct HeapBlock HeapBlock;
typedef struct HeapState HeapState;
typedef struct W9HeapState W9HeapState;

struct Heap {
    /* 000 */ u8 *base;
    /* 004 */ HeapBlock *cur;  /* last block: free header where the next allocation starts */
    /* 008 */ u8 *tempTop;  /* lowest temporary block, base + size when there is none */
    /* 00c */ u32 size;
};

struct HeapBlock {
    /* 000 */ struct Heap *heap;
    /* 004 */ struct HeapBlock *prev;
    /* 008 */ struct HeapBlock *next;
    /* 00c */ s32 tag;  /* HeapTag, 0 = free */
    /* 010 */ u32 magic;  /* HEAP_MAGIC */
};

struct HeapState {
    /* 000 */ u8 isInitialised;
    /* 001 */ u8 useTemp;  /* gHeapUseTemp: Heap_Alloc and Heap_Free use the temporary area */
    /* 002 */ u8 pad_2[0x2];
    /* 004 */ s32 stackDepth;
    /* 008 */ s32 numTempBlocks;
    /* 00c */ u8 *base;  /* one block of HEAP_TOTAL_SIZE from the OS heap */
    /* 010 */ u32 sizes[3];  /* gHeapSizes; start f5800, 1bd000, 20; front end 89800, 12c000; race 1bd000, 0 */
    /* 01c */ s32 stack[8];  /* gHeapStack: heap ids */
    /* 03c */ Heap heaps[3];  /* gHeaps; gTempHeap = &heaps[1] */
};

struct W9HeapState {
    u8 unk0;               /* 0x00 */
    u8 topMode;            /* 0x01 */
    u8 pad2[2];
    s32 sp;                /* 0x04 */
    s32 count;             /* 0x08 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern W9HeapState gHeapState;
extern u8 gHeapSizes[];
extern s32 gHeapStack[];
extern Heap gHeaps[];
extern Heap gTempHeap;
extern s32 sOsHeap;

void Heap_Init(void);
void Heap_SetSize(s32 p0, s32 p1);
void Heap_Push(s32 p0);
s32 Heap_Pop(void);
void Heap_unk_02038008(void);
void Heap_Reset(s32 i);
void *Heap_Alloc(u32 tag, u32 size);
void Heap_Free(void *self, void *ptr);
void Heap_ApplySizes(void);
void *Heap_AllocTemp(u32 tag, u32 size);
void Heap_FreeTemp(void *self, void *ptr);
void Heap_ResetTemp(void);
void NitroStartUp(void);
void *Heap_AllocFromOs(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_MEMORY_HEAP_H */
