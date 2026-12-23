#include <nitro/types.h>

#pragma thumb on

void G3X_SetClearColor(u32 color, u32 alpha, u16 depth, u32 id, BOOL fog) {
    u32 v = color | (alpha << 16) | (id << 24);
    if (fog) {
        v |= 0x8000;
    }
    *(vu32 *)0x04000350 = v;
    *(vu16 *)0x04000354 = depth;
}

#pragma thumb reset
