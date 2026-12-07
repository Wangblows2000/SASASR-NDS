#include <nitro/types.h>
#include "w9/sub20.h"

#pragma thumb on

void func_020386ec(W9Obj20 *self, s32 i, W9Blob40 *src) {
    W9Sub20 *sub = self->sub;
    s32 off = sub->ents[i].off2;
    if (off != -1) {
        *(W9Blob40 *)(sub->data + off) = *src;
    }
}

#pragma thumb reset
