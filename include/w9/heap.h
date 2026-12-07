#ifndef W9_HEAP_H
#define W9_HEAP_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* Simple stack/top allocator around data_02114f5c / data_02114f98 */
#define W9_HEAP_TOP_MAGIC 0x2b3cea12
#define W9_HEAP_BLK_MAGIC 0x1ea7beef

typedef struct W9Blk {
    struct W9Heap *heap;   /* 0x00 */
    struct W9Blk *prev;    /* 0x04 */
    struct W9Blk *next;    /* 0x08 */
    u32 used;              /* 0x0c */
    u32 magic;             /* 0x10 */
} W9Blk;

typedef struct W9TBlk {
    u32 tag;               /* 0x00 */
    struct W9Heap *heap;   /* 0x04 */
    u8 *prev;              /* 0x08 */
    u32 magic;             /* 0x0c */
} W9TBlk;

typedef struct W9Heap {
    u8 *base;              /* 0x00 */
    W9Blk *cur;            /* 0x04 */
    u8 *top;               /* 0x08 */
    u32 size;              /* 0x0c */
} W9Heap;

typedef struct W9HeapState {
    u8 unk0;               /* 0x00 */
    u8 topMode;            /* 0x01 */
    u8 pad2[2];
    s32 sp;                /* 0x04 */
    s32 count;             /* 0x08 */
} W9HeapState;

extern W9HeapState data_02114f5c;
extern s32 data_02114f78[];
extern W9Heap data_02114f98[];
extern W9Heap data_02114fa8;

#ifdef __cplusplus
}
#endif
#endif
