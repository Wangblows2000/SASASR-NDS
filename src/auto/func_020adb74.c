/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ad804();
s32 func_020ad468();
s32 func_020aeaf4();
s32 func_020ace64();

s32 func_020adb74(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xc);
    if (t0 != 1) {
        s32 t1 = func_020ad804(p0, t0);
        if (t1 != 0) {
            return 1;
        }
        return 0;
    }
    func_020ad468(p0);
    s32 t2 = func_020aeaf4(p0);
    if (t2 == 0) {
        return 0;
    }
    s32 t3 = func_020ace64(p0, 2, p1, p2);
    if (t3 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
