/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
s32 func_020d69b0();
s32 func_020d8410();

void func_020d6da8(u8 *p0) {
    s32 t0 = func_020d83fc();
    *(u32 *)((u8 *)p0 + 0x64) = 1;
    func_020d69b0(1);
    func_020d8410(t0);
}

#pragma thumb reset
