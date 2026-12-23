#include <nitro/types.h>
#include "w9/kroot.h"

#pragma thumb on

static inline W9KNamed *W9KRoot_Find(W9KRoot *self, u32 key) {
    u32 i;
    for (i = 0; i < self->count; i++) {
        W9KNamed *o = (W9KNamed *)self->tab[i];
        if (key == o->key) return o;
    }
    return 0;
}

W9KNamed *ParamFile_FindTable(W9KRoot *self, const char *name) {
    return W9KRoot_Find(self, W9_HashName(name));
}

#pragma thumb reset
