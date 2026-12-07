/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212b748[];

void func_020de114(s32 p0, s32 p1) {
    *(u32 *)((u8 *)(*(u32 *)((u8 *)data_0212b748 + 0x4) + ((s32)p0 << 2)) + 0x18) = p1;
}

#pragma thumb reset
