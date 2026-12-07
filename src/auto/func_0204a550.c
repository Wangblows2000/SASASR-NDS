/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02043154();
s32 func_02041f64();

s32 func_0204a550(void) {
    s32 t0 = func_02043154(*(u32 *)data_027e018c);
    if (t0 != 0) {
        func_02043154(*(u32 *)data_027e018c);
        s32 t1 = func_02041f64();
        return t1;
    }
    return 0;
}

#pragma thumb reset
