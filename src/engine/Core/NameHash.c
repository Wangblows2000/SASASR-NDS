#include <nitro/types.h>
#include "engine/Core/NameHash.h"

#pragma thumb on

u32 NameHash_FromString(void *self, const s8 *s) {
    u32 h = 0;
    s32 i;
    if (s[0] == 0) return -1;
    for (i = 0; s[i] != 0; i++) {
        h += s[i];
        h += h << 10;
        h ^= h >> 6;
    }
    h += h << 3;
    h ^= h >> 11;
    h += h << 15;
    return h;
}

void NameHash_FromStringNoCase(u32 *out, const s8 *s) {
    u32 h = 0;
    s32 i;
    if (s[0] == 0) {
        *out = -1;
        return;
    }
    for (i = 0; s[i] != 0; i++) {
        s8 c = s[i];
        if (c >= 'A' && c <= 'Z') c += 0x20;
        h += c;
        h += h << 10;
        h ^= h >> 6;
    }
    h += h << 3;
    h ^= h >> 11;
    h += h << 15;
    *out = h;
}

#pragma thumb reset

