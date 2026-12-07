/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020de124();
s32 func_020d5208();
s32 func_020d7510();
s32 func_020d88dc();
extern u8 data_0212b760[];
s32 func_020d712c();

s32 func_020de1e0(s32 p0, s32 p1) {
    s32 t0 = func_020de124();
    if (t0 == 0) {
        return 8;
    }
    func_020d5208(p0, t0, p1);
    func_020d7510(t0, p1);
    s32 t1 = func_020d88dc(0xa, t0, 0);
    func_020d712c(data_0212b760, t0, 1);
    s32 v2 = 8;
    if (t1 >= 0) {
        v2 = 2;
    }
    return v2;
}

#pragma thumb reset
