/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0200ef1c();

s32 func_020177a8(u8 *p0) {
    func_0200ef1c();
    *(u32 *)((u8 *)p0 + 0x50) = -1;
    *(u32 *)((u8 *)p0 + 0x54) = 0;
    return 1;
}

#pragma thumb reset
