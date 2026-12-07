/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0203d2dc();

void func_0200d360(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x10);
    if (t0 != 0) {
        func_0203d2dc(t0);
    }
}

#pragma thumb reset
