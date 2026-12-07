/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02038350();

s32 func_0205e4a8(u8 *p0) {
    func_02038350(*(u32 *)((u8 *)p0 + 0x8));
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    return (s32)p0;
}

#pragma thumb reset
