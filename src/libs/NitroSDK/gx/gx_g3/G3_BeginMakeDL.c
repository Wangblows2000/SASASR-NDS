/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void G3_BeginMakeDL(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x8) = p1;
    *(u32 *)p0 = p1;
    *(u32 *)((u8 *)p0 + 0x4) = (u32)((u8 *)p1 + 0x4);
    *(u32 *)((u8 *)p0 + 0xc) = p2;
    *(u32 *)((u8 *)p0 + 0x10) = 0;
}

#pragma thumb reset
