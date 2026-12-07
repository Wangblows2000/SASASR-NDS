/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void func_020a8578();
s32 func_0209adf8();
extern u8 data_02110bf4[];
s32 func_020abe88();

s32 func_020a8590(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    s32 t1 = func_0209adf8(8, 1, (u32)func_020a8578);
    *(u32 *)((u8 *)t0 + 0x3b4) = t1;
    if (t1 == 0) {
        func_020abe88(p0, data_02110bf4);
        return 1;
    }
    return 0;
}

#pragma thumb reset
