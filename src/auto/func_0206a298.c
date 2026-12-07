/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206a150();
s32 func_0206a140();
s32 func_0206c500();

void func_0206a298(s32 p0) {
    s32 t0 = func_0206a150();
    s32 t1 = func_0206a140(p0);
    s32 v2 = t1;
    if (t1 < 0) {
        v2 = 0;
    }
    s32 v3 = 1;
    if ((u32)v2 <= (u32)t0) {
        v3 = 0;
    }
    func_0206c500(p0, v3);
}

#pragma thumb reset
