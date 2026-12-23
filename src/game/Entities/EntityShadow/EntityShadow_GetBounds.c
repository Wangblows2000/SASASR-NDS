/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 EntityShadow_GetBounds(u8 *p0, u8 *p1, u8 *p2, u8 *p3) {
    *(u32 *)p1 = *(u32 *)((u8 *)p0 + 0x10);
    *(u32 *)((u8 *)p1 + 0x4) = *(u32 *)((u8 *)p0 + 0x14);
    *(u32 *)((u8 *)p1 + 0x8) = *(u32 *)((u8 *)p0 + 0x18);
    *(u32 *)p2 = *(u32 *)((u8 *)p0 + 0x1c);
    *(u32 *)p3 = 0x29;
    return 1;
}

#pragma thumb reset
