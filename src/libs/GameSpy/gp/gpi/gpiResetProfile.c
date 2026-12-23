/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 gpiResetProfile(s32 p0, u8 *p1) {
    *(u32 *)((u8 *)p1 + 0x8) = 0;
    *(u32 *)((u8 *)p1 + 0xc) = 0;
    *(u32 *)((u8 *)p1 + 0x14) = 0;
    *(u32 *)((u8 *)p1 + 0x18) = 0;
    *(u32 *)((u8 *)p1 + 0x1c) = 0;
    return 1;
}

#pragma thumb reset
