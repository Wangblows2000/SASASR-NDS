/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e04ec();

s32 func_020372dc(void) {
    s32 v0 = *(u16 *)0x2fffc40;
    if (*(u16 *)0x2fffc40 == 2) {
        v0 = 1;
    } else {
        v0 = 0;
    }
    if (v0 == 0) {
        s32 t1 = func_020e04ec(v0);
        if (t1 != 0) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset
