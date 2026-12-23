/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void MinimapItem_ctor(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u8 *)p0 = 0;
}

#pragma thumb reset
