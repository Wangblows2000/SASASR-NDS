/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_02015dd8();

s32 func_0204dc7c(s32 p0, s32 p1, s32 p2) {
    if ((u32)(s32)p1 >= (u32)0x18) {
        return 0;
    }
    if ((s32)p2 >= 0x14) {
        return 0;
    }
    s32 t0 = (*(u32 *)data_027e0064 + 0x126);
    if (t0 == 0) {
        return 0;
    }
    *(u8 *)((t0 + (s32)p1) + 0x30) = p2;
    func_02015dd8(*(u32 *)data_027e0064, p1, p2, data_027e0064);
    return 1;
}

#pragma thumb reset
