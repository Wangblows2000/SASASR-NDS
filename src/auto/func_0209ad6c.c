/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02091a04();
s32 func_020ad764();

s32 func_0209ad6c(void) {
    func_02091a04();
    s32 t0 = func_020ad764();
    s32 v1 = (t0 - 0x207);
    if ((t0 - 0x207) <= 0) {
        v1 = 0;
    }
    return v1;
}

#pragma thumb reset
