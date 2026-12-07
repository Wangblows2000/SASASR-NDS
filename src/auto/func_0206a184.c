/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206a160();
s32 func_0206c500();

void func_0206a184(s32 p0) {
    s32 t0 = func_0206a160();
    s32 v1 = 1;
    if (t0 != 0) {
        v1 = 0;
    }
    func_0206c500(p0, v1);
}

#pragma thumb reset
