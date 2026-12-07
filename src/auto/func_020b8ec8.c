/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020b8ec8(s32 p0, u8 *p1) {
    *(u8 *)p1 = ((u32)(s32)p0 >> 0x18);
    *(u8 *)((u8 *)p1 + 0x1) = ((u32)(s32)p0 >> 0x10);
    *(u8 *)((u8 *)p1 + 0x2) = ((u32)(s32)p0 >> 8);
    *(u8 *)((u8 *)p1 + 0x3) = p0;
}

#pragma thumb reset
