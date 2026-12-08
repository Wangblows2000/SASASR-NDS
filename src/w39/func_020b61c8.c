#include <nitro/types.h>

#pragma thumb on

u16 func_020de874(void);

u16 func_020b61c8(void) {
    u16 ch = func_020de874();
    u16 lo = 1;
    u16 hi = 0x8000;
    if (ch == 0) {
        return 0;
    }
    while (!(hi & ch)) {
        hi = (hi >> 1) | 0x8000;
    }
    while (!(lo & ch)) {
        lo = (lo << 1) | 1;
    }
    return ~((u16)(hi << 1) | ((u32)lo >> 1));
}

#pragma thumb reset
