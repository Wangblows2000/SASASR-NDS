#include <nitro/types.h>
#include "w9/kset.h"

#pragma thumb on

extern u32 strlen(const char *s);
extern u32 Hash_Lookup2(const char *s, u32 len, u32 poly);

static inline W9KObj *W9KSet_Find(W9KSet *s, u32 key) {
    u32 i;
    for (i = 0; i < s->count; i++) {
        W9KObj *o = (W9KObj *)s->objs[i];
        if (key == o->key) return o;
    }
    return 0;
}

W9KObj *ParamTable_FindRow(W9KSet *s, const char *name) {
    return W9KSet_Find(s, Hash_Lookup2(name, strlen(name), 0x04c11db7));
}

#pragma thumb reset
