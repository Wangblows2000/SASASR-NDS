/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
s32 func_020b5490();
s32 func_020d8410();
s32 func_020b5940();

s32 func_020b57b8(s32 p0) {
    s32 t0 = func_020d83fc();
    s32 t1 = func_020b5490();
    if (t1 == 0) {
        func_020d8410(t0);
        return 0;
    }
    s32 t2 = func_020b5940(p0);
    if (t2 == 0) {
        func_020d8410(t0);
        return 0;
    }
    func_020d8410(t0);
    return (t2 + 0x10);
}

#pragma thumb reset
