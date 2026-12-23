#include <nitro/types.h>

#pragma thumb on

void *G2_GetBG3CharPtr(void) {
    s32 mode = *(vu32 *)0x04000000 & 7;
    u32 cnt = *(vu16 *)0x0400000e;
    if (mode < 3 || (mode < 6 && !(cnt & 0x80))) {
        return (void *)(0x06000000 + (((*(vu32 *)0x04000000 & 0x07000000) >> 24) << 16) + (((cnt & 0x3c) >> 2) << 14));
    }
    return NULL;
}

#pragma thumb reset
