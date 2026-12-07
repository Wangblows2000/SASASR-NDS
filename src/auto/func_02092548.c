/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020996c0();

s32 func_02092548(void) {
    s32 t0 = func_020996c0();
    if (t0 != 0) {
        s32 t1 = func_020996c0();
        return *(u32 *)((u8 *)t1 + 0x61c);
    }
    return 0;
}

#pragma thumb reset
