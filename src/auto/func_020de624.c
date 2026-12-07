/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
s32 func_020de234();
s32 func_020d8410();
s32 func_020de228();

s32 func_020de624(s32 p0) {
    s32 t0 = func_020d83fc();
    s32 t1 = func_020de234();
    if (t1 != 0) {
        func_020d8410(t0);
        return t1;
    }
    s32 t2 = func_020de228(t1);
    *(u32 *)(t2 + 0xc8) = p0;
    func_020d8410(t0);
    return 0;
}

#pragma thumb reset
