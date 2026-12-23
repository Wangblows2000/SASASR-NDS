#include <nitro/types.h>

#pragma thumb on

extern u16 sDispMode;
extern u16 sIsDispOn;

void GX_SetGraphicsMode(u32 mode, u32 bg, u32 dim) {
    u32 cnt = *(volatile u32 *)0x04000000;
    sDispMode = mode;
    if (sIsDispOn == 0) {
        mode = 0;
    }
    *(volatile u32 *)0x04000000 = ((cnt & 0xfff0fff0) | (mode << 16)) | bg | (dim << 3);
    if (sDispMode == 0) {
        sIsDispOn = 0;
    }
}

#pragma thumb reset
