/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020996c0();

s32 func_0209998c(void) {
    s32 t0 = func_020996c0();
    s32 t1 = *(u32 *)((u8 *)t0 + 0x50);
    if (t1 >= 1) {
        s32 t2 = func_020996c0(t1);
        return (t2 + 0x54);
    }
    return 0;
}

#pragma thumb reset
