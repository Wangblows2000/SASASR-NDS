#include <nitro/types.h>

#pragma thumb on

u32 PaletteSlots_AllocWithin(u32 *mask, u32 n, u32 allow) {
    u32 count = 0;
    u32 bits = 0;
    u32 avail = *mask & allow;
    u32 bit = 1;
    for (; count < n && bit != 0x10000; bit <<= 1) {
        if (avail & bit) {
            bits |= bit;
            count++;
        }
    }
    if (count != n) {
        return 0;
    }
    *mask &= ~bits;
    return bits;
}

#pragma thumb reset
