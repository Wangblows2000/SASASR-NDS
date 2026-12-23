#ifndef W42_EXPHEAD_H
#define W42_EXPHEAD_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct W42MemBlk {
    u16 sig;
    u16 attr;
    u32 size;
    struct W42MemBlk *prev;
    struct W42MemBlk *next;
} W42MemBlk;

typedef struct {
    W42MemBlk *head;
    W42MemBlk *tail;
} W42BlkList;

typedef struct {
    W42BlkList freeList;
    W42BlkList usedList;
    u16 group;
    union {
        u16 word;
        struct {
            u16 mode : 1;
            u16 rest : 15;
        } bits;
    } attr;
} W42ExpHead;

void *AllocUsedBlockFromFreeBlock(W42ExpHead *e, W42MemBlk *blk, void *addr, u32 size, s32 dir);

#ifdef __cplusplus
}
#endif

#endif
