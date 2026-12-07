/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020589b0();

void func_0205a274(s32 p0) {
    func_020589b0();
    *(u16 *)((u8 *)p0 + 0x96) = 0x40;
    *(u16 *)((u8 *)p0 + 0x98) = 0x64;
}

#pragma thumb reset
