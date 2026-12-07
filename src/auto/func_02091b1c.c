/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02099a00();
s32 func_02099838();

s32 func_02091b1c(s32 p0) {
    s32 t0 = func_02099a00();
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = *(u32 *)t0;
    func_02099838(p0);
    return t1;
}

#pragma thumb reset
