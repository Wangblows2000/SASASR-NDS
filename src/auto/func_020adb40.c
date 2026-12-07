/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ad804();
s32 func_020ace64();

s32 func_020adb40(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xc);
    if (t0 != 1) {
        s32 t1 = func_020ad804(p0, t0);
        if (t1 != 0) {
            return 1;
        }
        return 0;
    }
    *(u32 *)((u8 *)p0 + 0xc) = 5;
    s32 t2 = func_020ace64(p0, 0, 0, 0);
    s32 v3 = 0;
    if (t2 != 0) {
        v3 = 1;
    }
    return v3;
}

#pragma thumb reset
