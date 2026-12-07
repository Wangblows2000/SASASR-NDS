/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02038328();
s32 func_0200eea4();
extern u8 data_021044fc[];

s32 func_02030160(void) {
    s32 t0 = func_02038328(0x54);
    if (t0 != 0) {
        func_0200eea4();
        *(u32 *)t0 = (u32)data_021044fc;
    }
    return t0;
}

#pragma thumb reset
