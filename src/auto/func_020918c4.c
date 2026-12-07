/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120454[];
s32 func_02091814();
s32 func_02099a00();

s32 func_020918c4(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)data_02120454 + 0x4);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = func_02091814(t0);
    if ((s32)p0 == t1) {
        return 0;
    }
    s32 t2 = func_02099a00(p0);
    if (t2 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
