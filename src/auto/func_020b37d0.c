/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209adf8();

void func_020b37d0(u8 *p0) {
    s32 t0 = func_0209adf8(4, 0x64, 0);
    *(u32 *)((u8 *)p0 + 0x4) = t0;
    *(u32 *)((u8 *)p0 + 0x7d8) = 0;
}

#pragma thumb reset
