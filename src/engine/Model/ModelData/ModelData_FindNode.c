#include <nitro/types.h>
#include "w9/sub20.h"

#pragma thumb on

s32 ModelData_FindNode(W9Obj20 *self, UnkStruct_Handle4 key) {
    s32 i;
    for (i = 0; i < self->sub->count2; i++) {
        u32 *e = &self->sub->keys2[i];
        if (*e == key.v) return i;
    }
    return -1;
}

#pragma thumb reset
