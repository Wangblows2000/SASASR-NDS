/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02121c48[];
s32 func_020b895c();

s32 func_020b89bc(s32 p0) {
    s32 t0 = func_020b895c(data_02121c48, p0);
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
