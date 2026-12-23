#include <nitro/types.h>

#pragma thumb on

u16 WM_GetAllowedChannel(void);

u16 WcmWmGetAllowedChannel(void) {
    u16 ch = WM_GetAllowedChannel();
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
