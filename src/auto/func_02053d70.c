/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d72bc();
s32 func_0205e688();
s32 func_020d72f8();

void func_02053d70(s32 p0, s32 p1) {
    func_020d72bc(((u8 *)p0 + 0x24));
    func_0205e688(((u8 *)p0 + 0x8), p1);
    func_020d72f8(((u8 *)p0 + 0x24));
}

#pragma thumb reset
