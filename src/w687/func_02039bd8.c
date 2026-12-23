#include <nitro/types.h>
#include "w9/rlist.h"

#pragma thumb on

/* removes o from its render list: the last item of that list takes its place */
void func_02039bd8(W9RList *self, W9RItem *o) {
    s32 idx = o->idx;
    if (idx >= 0) {
        int l = o->list;
        (self->lists[l][idx] = self->lists[l][(u32)(self->counts[l] - 1)])->idx = idx;
        self->counts[l]--;
        o->idx = -1;
    }
}

#pragma thumb reset
