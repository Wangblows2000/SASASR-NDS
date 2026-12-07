/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d6da8();

void func_020d6f38(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    *(u32 *)p0 = 0;
    *(u32 *)(t0 + 0xb0) = 0;
    func_020d6da8(t0, 0, t0);
}

#pragma thumb reset
