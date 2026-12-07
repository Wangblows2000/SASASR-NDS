/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121c14[];
s32 func_020d712c();

void func_020b6fd8(s32 p0) {
    if ((s32)p0 != 0) {
        func_020d712c(data_02121c14, p0, 0);
    }
}

#pragma thumb reset
