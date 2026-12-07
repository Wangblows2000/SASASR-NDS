/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020c42c4(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x8) = p1;
    *(u32 *)((u8 *)p0 + 0xc) = p2;
}

#pragma thumb reset
