/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
s32 func_020d8410();

s32 func_020442bc(s32 p0) {
    s32 t0 = func_020d83fc();
    s32 t1 = *(u8 *)((u8 *)p0 + 0x31b2);
    *(u8 *)((u8 *)p0 + 0x31b2) = 0;
    func_020d8410(t0, 0x31b2, 0);
    return t1;
}

#pragma thumb reset
