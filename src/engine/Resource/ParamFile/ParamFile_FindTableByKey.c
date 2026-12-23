#include <nitro/types.h>
#include "w9/kroot.h"

#pragma thumb on

W9KNamed *ParamFile_FindTableByKey(W9KRoot *self, u32 key) {
    u32 i;
    for (i = 0; i < self->count; i++) {
        W9KNamed *o = (W9KNamed *)self->tab[i];
        if (key == o->key) return o;
    }
    return 0;
}

#pragma thumb reset
