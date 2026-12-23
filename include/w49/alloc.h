#ifndef W49_ALLOC_H
#define W49_ALLOC_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct W49Cell {
    struct W49Cell *prev; /* 0x00 */
    struct W49Cell *next; /* 0x04 */
    s32 size;             /* 0x08 */
    u8 pad[0x14];
} W49Cell;

typedef struct {
    s32 size;            /* 0x00 */
    W49Cell *free;       /* 0x04 */
    W49Cell *allocated;  /* 0x08 */
} W49HeapDesc;

typedef struct {
    s32 currentHeap;     /* 0x00 */
    s32 numHeaps;        /* 0x04 */
    void *arenaStart;    /* 0x08 */
    void *arenaEnd;      /* 0x0c */
    W49HeapDesc *heapArray; /* 0x10 */
} W49HeapInfo;

extern W49HeapInfo *OSiHeapInfo[];

#define W49_ROUNDUP32(x)   (((u32)(x) + 0x1f) & ~0x1f)
#define W49_ROUNDDOWN32(x) ((u32)(x) & ~0x1f)

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 e);
#ifdef __cplusplus
}
#endif
#endif
