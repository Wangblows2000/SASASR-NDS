/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
s32 func_02064b60();
s32 func_02064ac0();

s32 func_020072f8(void) {
    s32 t0 = func_02064b60(data_02118c0c, 0x635df977);
    if (t0 != 0) {
        func_02064ac0(data_02118c0c, 0x635df977, 0xcf96ea4e, 0x6d2f3e6, 0, 1);
        return 1;
    }
    return 0;
}

#pragma thumb reset
