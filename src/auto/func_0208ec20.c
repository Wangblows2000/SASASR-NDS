/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02075744();
s32 func_020a0efc();

s32 func_0208ec20(void) {
    s32 t0 = func_02075744();
    if (t0 != 0) {
        return 0;
    }
    func_020a0efc(t0);
    return 1;
}

#pragma thumb reset
