#ifndef W42_VRAMBLK_H
#define W42_VRAMBLK_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct W42VBlk {
    u32 start;
    u32 size;
    struct W42VBlk *prev;
    struct W42VBlk *next;
} W42VBlk;

typedef struct {
    u32 start;
    u32 end;
} W42VRegion;

static inline void W42VBlk_Unlink(W42VBlk **list, W42VBlk *b) {
    W42VBlk *prev = b->prev;
    W42VBlk *next = b->next;
    if (prev != NULL)
        prev->next = next;
    else
        *list = next;
    if (next != NULL)
        next->prev = prev;
}

static inline void W42VBlk_Push(W42VBlk **list, W42VBlk *b) {
    if (*list != NULL)
        (*list)->prev = b;
    b->next = *list;
    b->prev = NULL;
    *list = b;
}

BOOL TryToMergeBlockRegion_(W42VBlk **list, W42VBlk **free, W42VRegion *r);

#ifdef __cplusplus
}
#endif

#endif
