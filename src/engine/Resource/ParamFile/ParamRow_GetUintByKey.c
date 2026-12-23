#include <nitro/types.h>
#include "w9/ktab.h"

#pragma thumb on

s32 ParamRow_GetUintByKey(W9KTab *t, u32 key, s32 def) {
    W9KEnt *e = W9KTab_Find(t, key);
    if (e != 0) return e->value;
    return def;
}

#pragma thumb reset
