#include <nitro/types.h>
#include "w9/ktab.h"

#pragma thumb on

extern u32 func_020e378c(const char *s);
extern u32 func_02060de8(const char *s, u32 len, u32 poly);

s32 func_0203ade4(W9KTab *t, const char *name, s32 def) {
    u32 key = func_02060de8(name, func_020e378c(name), 0x04c11db7);
    W9KEnt *e = W9KTab_Find(t, key);
    if (e != 0) def = e->value;
    return def;
}

#pragma thumb reset
