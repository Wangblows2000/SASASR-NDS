/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02038344();

s32 func_0203d514(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        func_02038344(t0);
        *(u32 *)((u8 *)p0 + 0x8) = 0;
    }
    return (s32)p0;
}

#pragma thumb reset
