/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];
s32 func_02043154();
s32 func_02041f6c();

s32 func_0204a5ec(s32 p0, s32 p1) {
    s32 t0 = func_02043154(*(u32 *)data_027e018c);
    s32 t1 = func_02041f6c(t0, p1);
    if (t1 != 0) {
        s32 v2 = t1;
        if ((u32)(s32)p1 < (u32)4) {
            v2 = *(u32 *)((u8 *)((s32)p0 + ((s32)p1 * 0xc)) + 0x928);
        } else {
            v2 = 0;
        }
        return (0x7f & *(u8 *)((u8 *)v2 + (s32)p1));
    }
    return 0;
}

#pragma thumb reset
