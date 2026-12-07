/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020434ac();

s32 func_0204316c(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x28);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = func_020434ac(t0);
    return t1;
}

#pragma thumb reset
