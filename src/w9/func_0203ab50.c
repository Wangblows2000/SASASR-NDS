#include <nitro/types.h>
#include "w9/dict.h"

#pragma thumb on

s32 func_0203ab50(W9Dict *dict, const s8 *str) {
    W9DictEnt *e = &dict->first;
    u32 i;
    for (i = 0; i < dict->count1; i++) {
        e = (W9DictEnt *)((u8 *)(e + 1) + e->size);
    }
    for (i = 0; i < dict->count2; i++) {
        if (func_0203ab08(e->name, str)) return e->value;
        e = (W9DictEnt *)((u8 *)(e + 1) + e->size);
    }
    return -1;
}

#pragma thumb reset
