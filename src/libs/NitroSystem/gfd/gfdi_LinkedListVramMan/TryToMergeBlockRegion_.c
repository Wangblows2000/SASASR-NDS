#include <nitro/types.h>
#include "w42/vramblk.h"

#pragma thumb on
BOOL TryToMergeBlockRegion_(W42VBlk **list, W42VBlk **free, W42VRegion *r) {
    W42VBlk *b;
    W42VBlk *next;
    BOOL merged;
    b = *list;
    merged = FALSE;
    while (b != NULL) {
        next = b->next;
        if (b->start == r->end) {
            r->end = b->start + b->size;
            W42VBlk_Unlink(list, b);
            W42VBlk_Push(free, b);
            merged |= TRUE;
        }
        if (b->start + b->size == r->start) {
            r->start = b->start;
            W42VBlk_Unlink(list, b);
            W42VBlk_Push(free, b);
            merged |= TRUE;
        }
        b = next;
    }
    return merged;
}
#pragma thumb reset
