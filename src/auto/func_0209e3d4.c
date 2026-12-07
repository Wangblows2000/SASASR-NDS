/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0209dd6c();

s32 func_0209e3d4(void) {
    s32 t0 = func_0209dd6c();
    return *(u32 *)((u8 *)t0 + 0xc);
}

#pragma thumb reset
