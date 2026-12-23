#include <nitro/types.h>

#pragma thumb on

int gpGetNumBuddies(u8 **p, u32 *out) {
    u8 *o;
    if (p == 0 || (o = *p) == 0)
        return 2;
    if (*(u32 *)(o + 0x108) != 0) {
        *out = 0;
        return 0;
    }
    *out = *(u32 *)(o + 0x5d0);
    return 0;
}

#pragma thumb reset
