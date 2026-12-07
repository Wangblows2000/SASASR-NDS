/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02043154();
s32 func_02041f9c();

s32 func_02032024(s32 p0) {
    func_02043154(*(u32 *)data_027e018c);
    s32 t0 = func_02041f9c();
    if ((t0 & ~*(u32 *)((u8 *)p0 + 0x7ac)) == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
