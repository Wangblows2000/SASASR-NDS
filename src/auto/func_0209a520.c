/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120d5c[];
s32 func_0209ad88();
s32 func_0209aa20();
s32 func_0209aacc();

void func_0209a520(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = *(u32 *)data_02120d5c;
    if (t0 != 0) {
        if ((s32)p1 != 0) {
            if ((s32)p2 != 0) {
                func_0209ad88(p0, t0);
                if ((s32)p3 != 0) {
                    func_0209aa20(p0, p1, p2);
                    return;
                }
                func_0209aacc(p0, p1, p2);
            }
        }
    }
}

#pragma thumb reset
