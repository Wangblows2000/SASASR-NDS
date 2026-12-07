/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206c9c0();

s32 func_0206c5ec(u8 *p0, s32 p1) {
    s32 t0 = func_0206c9c0(p1);
    *(u32 *)p0 = (t0 + 0x2);
    return (s32)p0;
}

#pragma thumb reset
