/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02038328();
s32 func_0200eea4();
extern u8 data_02103fa4[];

s32 func_020302b0(void) {
    s32 t0 = func_02038328(0x6c);
    if (t0 != 0) {
        func_0200eea4();
        *(u32 *)t0 = (u32)data_02103fa4;
    }
    return t0;
}

#pragma thumb reset
