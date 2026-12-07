/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ce1a4();

s32 func_02010300(u8 *p0) {
    s32 t0 = func_020ce1a4(*(u32 *)p0);
    *(u32 *)p0 = t0;
    return (s32)p0;
}

#pragma thumb reset
