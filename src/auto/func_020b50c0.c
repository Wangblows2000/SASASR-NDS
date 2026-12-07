/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
extern u8 data_02121b7c[];
s32 func_020d8410();
s32 func_020b5f64();

s32 func_020b50c0(s32 p0, s32 p1, s32 p2) {
    s32 t0 = func_020d83fc();
    s32 t1 = *(u32 *)((u8 *)data_02121b7c + 0x4);
    if (t1 == 0) {
        func_020d8410(t0, t1);
        return 1;
    }
    s32 v2 = (s32)p1;
    if (*(u8 *)((u8 *)t1 + 0x12df) == 1) {
        s32 t3 = func_020b5f64(p0, v2, p2);
        v2 = t3;
    } else {
        v2 = 7;
    }
    func_020d8410(t0);
    return v2;
}

#pragma thumb reset
