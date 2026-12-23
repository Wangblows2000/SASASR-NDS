#include <nitro/types.h>
#include "w9/rlist.h"

#pragma thumb on

/* Swap-remove: the last item of the list takes the slot of `item`. */
void RenderList_RemoveUnchecked(W9RList *self, W9RItem *item) {
    s32 l = item->list;
    s32 idx = item->idx;
    s32 n = self->counts[l] - 1;
    self->lists[l][idx] = self->lists[l][n];
    self->lists[l][idx]->idx = idx; /* re-read: a `last` local reorders the row address */
    self->counts[l]--;
    item->idx = -1;
}

#pragma thumb reset
