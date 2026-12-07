/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020996c0();
s32 func_02096844();

void func_02094464(s32 p0) {
    s32 t0 = func_020996c0();
    if (*(u8 *)((u8 *)t0 + 0x629) != 1) {
        func_02096844(p0, 0x629);
    }
}

#pragma thumb reset
