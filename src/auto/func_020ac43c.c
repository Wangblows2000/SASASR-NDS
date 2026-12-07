/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ac3b4();
extern u8 data_02111668[];

s32 func_020ac43c(void) {
    s32 t0 = func_020ac3b4();
    s32 v1 = t0;
    if (t0 == 0) {
        v1 = (s32)data_02111668;
    }
    return v1;
}

#pragma thumb reset
