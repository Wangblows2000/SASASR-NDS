#include <nitro/types.h>
#include "w9/kset.h"

#pragma thumb on

W9KObj *ParamTable_FindRowByKey(W9KSet *s, u32 key) {
    u32 i;
    for (i = 0; i < s->count; i++) {
        W9KObj *o = (W9KObj *)s->objs[i];
        if (key == o->key) return o;
    }
    return 0;
}

#pragma thumb reset
