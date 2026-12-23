#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

u8 MBi_GetAttribute(void) {
    u8 *w = sWork_mb_wm.work;
    u32 b1 = *(u16 *)(w + 0x12) != 0 ? 2 : 0;
    u32 b0 = *(u16 *)(w + 0xe) != 0 ? 1 : 0;
    u32 b2 = *(u16 *)(w + 0x14) != 0 ? 4 : 0;
    u32 b3 = *(u16 *)(w + 0x16) != 0 ? 8 : 0;
    return (u8)(b0 | b1 | b2 | b3);
}

#pragma thumb reset
