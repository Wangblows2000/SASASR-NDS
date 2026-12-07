/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d72bc();
s32 func_0205e970();
s32 func_020d72f8();

s32 func_02053e58(s32 p0, s32 p1) {
    func_020d72bc(((u8 *)p0 + 0x24));
    s32 t0 = func_0205e970(((u8 *)p0 + 0x8), p1);
    func_020d72f8(((u8 *)p0 + 0x24));
    return t0;
}

#pragma thumb reset
