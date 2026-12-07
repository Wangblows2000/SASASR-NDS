#ifndef W18_BLKHEAP_H
#define W18_BLKHEAP_H
/* Simple first-fit block heap (0x0205e5a4..0x0205e73c).
 * Block header 0x10 bytes: next physical block, prev physical block | free bit,
 * free-list next/prev. Heap object: sentinel block at +0x10, base +0x14, size +0x18. */
#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct W18Blk {
    struct W18Blk *next;
    u32 prev;
    struct W18Blk *fnext;
    struct W18Blk *fprev;
} W18Blk;

typedef struct {
    u8 pad0[0x10];
    W18Blk *sentinel;
    u32 base;
    u32 size;
} W18BlkHeap;

#ifdef __cplusplus
}
#endif

#endif
