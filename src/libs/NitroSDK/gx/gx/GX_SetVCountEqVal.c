#include <nitro/types.h>

#pragma thumb on

void GX_SetVCountEqVal(s32 v) {
    *(volatile u16 *)0x04000004 = (u16)((*(volatile u16 *)0x04000004 & 0x3f) | ((v & 0xff) << 8) | ((v & 0x100) >> 1));
}

#pragma thumb reset
