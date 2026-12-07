/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020599a0();
s32 func_020c8350();

s32 func_0205a75c(u8 *p0) {
    s32 t0 = func_020599a0();
    if (t0 != 0) {
        return 1;
    }
    func_020c8350(((u8 *)p0 + 0x820c), 0);
    *(u32 *)((u8 *)p0 + 0x7c) = 2;
    *(u32 *)((u8 *)p0 + 0x8210) = 0;
    return 0;
}

#pragma thumb reset
