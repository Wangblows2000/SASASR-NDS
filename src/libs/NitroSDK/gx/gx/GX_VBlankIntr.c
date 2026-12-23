#include <nitro/types.h>

#pragma thumb on

u32 GX_VBlankIntr(BOOL on) {
    u32 old = *(volatile u16 *)0x04000004 & 8;
    if (on) {
        *(volatile u16 *)0x04000004 = (u16)(*(volatile u16 *)0x04000004 | 8);
    } else {
        *(volatile u16 *)0x04000004 = (u16)(*(volatile u16 *)0x04000004 & 0xfff7);
    }
    return old;
}

#pragma thumb reset
