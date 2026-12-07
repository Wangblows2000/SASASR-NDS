/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020dac5c();
extern u8 data_02115168[];
s32 func_0203b3e8();
s32 func_020dad80();

void func_02006d90(s32 p0, s32 p1) {
    func_020dac5c(p1, p0, p0);
    s32 t0 = func_0203b3e8(*(u32 *)data_02115168);
    func_020dad80(p1, t0);
}

#pragma thumb reset
