#include <nitro/types.h>

#pragma thumb on

u8 *func_020bc4d8(u8 *p) {
    u32 n;
    while ((n = *p++) != 0) {
        if ((n & 0xc0) == 0xc0) return p + 1;
        p += n;
    }
    return p;
}

#pragma thumb reset
