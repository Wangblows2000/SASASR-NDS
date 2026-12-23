#include <nitro/types.h>
#include "w42/vramblk.h"

#pragma thumb on
BOOL NNSi_GfdFreeLnkVram(W42VBlk **list, W42VBlk **free, u32 start, u32 size) {
    W42VRegion r;
    W42VBlk *b;
    r.start = start;
    r.end = start + size;
    TryToMergeBlockRegion_(list, free, &r);
    b = *free;
    if (b != NULL)
        *free = b->next;
    if (b == NULL)
        return FALSE;
    b->start = r.start;
    b->size = r.end - r.start;
    b->prev = NULL;
    b->next = NULL;
    W42VBlk_Push(list, b);
    return TRUE;
}
#pragma thumb reset
