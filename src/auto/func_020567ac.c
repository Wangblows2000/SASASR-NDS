/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118b2c[];
s32 func_02038338();
s32 func_0205630c();
extern u8 data_0210a3b4[];
s32 func_020563f4();

void func_020567ac(s32 p0, s32 p1, s32 p2) {
    s32 t0 = *(u8 *)data_02118b2c;
    if (t0 == 0) {
        func_02038338(((s32)p0 * (s32)p1), ((s32)p0 * (s32)p1), p2, t0);
        return;
    }
    if ((s32)p2 == 0) {
        func_0205630c(((s32)p0 * (s32)p1), 4);
        return;
    }
    func_020563f4(((s32)p0 * (s32)p1), *(u16 *)data_0210a3b4);
}

#pragma thumb reset
