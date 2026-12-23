#include <nitro/types.h>
#include "w9/ktab.h"

#pragma thumb on

extern u32 strlen(const char *s);
extern u32 Hash_Lookup2(const char *s, u32 len, u32 poly);

s32 ParamRow_GetFixed(W9KTab *t, const char *name, s32 def) {
    u32 key = Hash_Lookup2(name, strlen(name), 0x04c11db7);
    W9KEnt *e = W9KTab_Find(t, key);
    if (e != 0) def = e->value;
    return def;
}

#pragma thumb reset
