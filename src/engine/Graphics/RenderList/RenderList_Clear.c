#include <nitro/types.h>
#include "w9/rlist.h"

#pragma thumb on

/* self->counts[l], spelled with l scaled by hand: the plain member access
 * colours the inner loop's address and counter registers differently. */
#define COUNT(self, l) (*(s32 *)((u8 *)(self) + (l) * 4 + 0x2004))

void RenderList_Clear(W9RList *self, s32 keep) {
    s32 l;
    s32 i;
    s32 j;
    for (l = 0; l < 4; l++) {
        if (keep == 0) {
            for (i = 0; i < COUNT(self, l); i++) {
                self->lists[l][i]->idx = -1;
            }
        }
        self->counts[l] = 0;
        self->dirty[l] = 1;
    }
    for (j = 0; j < 0x20; j++) {
        self->arr[j] = 1;
    }
    self->unk209c = 0;
    self->unk0 = 0;
}

#pragma thumb reset
