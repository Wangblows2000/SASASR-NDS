#include <nitro/types.h>
#include "w9/sub20.h"

#pragma thumb on

s32 ModelData_FindMaterial(W9Obj20 *self, UnkStruct_Handle4 key) {
    u32 i;
    for (i = 0; i < self->sub->count; i++) {
        W9Sub20Ent *e = &self->sub->ents[i];
        if (e->key == key.v) return i;
    }
    return -1;
}

#pragma thumb reset
