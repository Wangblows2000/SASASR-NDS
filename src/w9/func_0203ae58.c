#include <nitro/types.h>
#include "w9/kset.h"

#pragma thumb on

extern u32 func_020e378c(const char *s);
extern u32 func_02060de8(const char *s, u32 len, u32 poly);

static inline W9KObj *W9KSet_Find(W9KSet *s, u32 key) {
    u32 i;
    for (i = 0; i < s->count; i++) {
        W9KObj *o = (W9KObj *)s->objs[i];
        if (key == o->key) return o;
    }
    return 0;
}

W9KObj *func_0203ae58(W9KSet *s, const char *name) {
    return W9KSet_Find(s, func_02060de8(name, func_020e378c(name), 0x04c11db7));
}

#pragma thumb reset
