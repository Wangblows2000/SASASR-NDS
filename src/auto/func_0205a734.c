/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0205999c();
s32 func_020c8334();

s32 func_0205a734(u8 *p0) {
    s32 t0 = func_0205999c();
    if (t0 != 0) {
        return 1;
    }
    func_020c8334(((u8 *)p0 + 0x820c), 0, 0);
    *(u32 *)((u8 *)p0 + 0x7c) = 4;
    return 0;
}

#pragma thumb reset
