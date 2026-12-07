/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020b0db8(u8 *p0, u8 *p1) {
    s32 t0 = *(u8 *)p0;
    *(u8 *)p0 = *(u8 *)p1;
    *(u8 *)p1 = t0;
}

#pragma thumb reset
