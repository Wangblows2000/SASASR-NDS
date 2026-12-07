/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e0064[];
s32 func_0201506c();
s32 func_02015088();
s32 func_02015dd8();

void func_0204dcb4(s32 p0, s32 p1, s32 p2) {
    if ((u32)(s32)p1 < (u32)0x18) {
        s32 t0 = *(u32 *)data_027e0064;
        s32 t1 = (*(u32 *)data_027e0064 + 0x126);
        if (t1 != 0) {
            if ((s32)p2 != 0) {
                func_0201506c((t0 + 0x174), p1, (t1 + 0x48), (t1 + 0x48));
            } else {
                func_02015088((t0 + 0x174), p1, (t1 + 0x48), (t1 + 0x48));
            }
            func_02015dd8(*(u32 *)data_027e0064);
        }
    }
}

#pragma thumb reset
