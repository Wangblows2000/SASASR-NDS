/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0203b000();

s32 func_020114e0(u8 *p0) {
    s32 t0 = func_0203b000();
    *(u32 *)p0 = t0;
    return (s32)p0;
}

#pragma thumb reset
