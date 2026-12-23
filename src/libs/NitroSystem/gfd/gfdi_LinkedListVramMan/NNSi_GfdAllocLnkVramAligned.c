#include <nitro/types.h>
#include "w42/vramblk.h"

#pragma thumb on

static inline W42VBlk *W69VBlk_Pop(W42VBlk **list) {
    W42VBlk *b = *list;
    if (b != NULL) *list = b->next;
    return b;
}

BOOL NNSi_GfdAllocLnkVramAligned(W42VBlk **list, W42VBlk **free, u32 *out, u32 size, u32 align) {
    W42VBlk *found = NULL;
    u32 start;
    u32 need;
    u32 pad;
    W42VBlk *b;
    for (b = *list; b != NULL; b = b->next) {
        if (align > 1) {
            start = (b->start + (align - 1)) & ~(align - 1);
            pad = start - b->start;
            need = size + pad;
        } else {
            start = b->start;
            pad = 0;
            need = size;
        }
        if (b->size >= need) {
            found = b;
            break;
        }
    }
    if (found != NULL) {
        if (pad != 0) {
            W42VBlk *nb = W69VBlk_Pop(free);
            if (nb == NULL) goto fail;
            nb->start = found->start;
            nb->size = pad;
            nb->prev = NULL;
            nb->next = NULL;
            W42VBlk_Push(list, nb);
        }
        found->size -= need;
        found->start += need;
        if (found->size == 0) {
            W42VBlk_Unlink(list, found);
            W42VBlk_Push(free, found);
        }
        *out = start;
        return TRUE;
    }
fail:
    *out = 0;
    return FALSE;
}

#pragma thumb reset
