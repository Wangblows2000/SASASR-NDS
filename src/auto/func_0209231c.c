/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02092348();
s32 func_02096e30();
s32 func_020996c0();

s32 func_0209231c(void) {
    s32 t0 = func_02092348();
    s32 v1;
    if (t0 != 0) {
        func_02096e30();
        v1 = 1;
    } else {
        func_020996c0();
        v1 = 0;
    }
    s32 t2 = func_020996c0();
    *(u8 *)((u8 *)t2 + 0x7b5) = 0;
    return v1;
}

#pragma thumb reset
