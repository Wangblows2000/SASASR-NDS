/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209c69c();

s32 func_0209c134(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x4);
    func_0209c69c();
    return t0;
}

#pragma thumb reset
