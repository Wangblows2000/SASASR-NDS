/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02043154();
s32 func_02041f94();

s32 func_0204a5b8(s32 p0) {
    func_02043154(*(u32 *)data_027e018c);
    s32 t0 = func_02041f94();
    s32 v1;
    if ((u32)t0 < (u32)4) {
        v1 = *(u32 *)((u8 *)((s32)p0 + (t0 * 0xc)) + 0x928);
    } else {
        v1 = 0;
    }
    return (0x7f & *(u8 *)((u8 *)v1 + t0));
}

#pragma thumb reset
