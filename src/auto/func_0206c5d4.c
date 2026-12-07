/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02053c04();

void func_0206c5d4(u8 *p0) {
    *(u16 *)p0 = (*(u16 *)p0 - 0x1);
    s32 t0 = *(u16 *)p0;
    if (t0 == 0) {
        func_02053c04(p0, t0);
    }
}

#pragma thumb reset
