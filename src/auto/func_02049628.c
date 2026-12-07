/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02038350();

s32 func_02049628(s32 p0) {
    func_02038350(*(u32 *)((u8 *)p0 + 0xb4));
    *(u32 *)((u8 *)p0 + 0xb4) = 0;
    return (s32)p0;
}

#pragma thumb reset
