/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206a150();
s32 func_0206a140();
s32 func_020e8168();
s32 func_0206c524();

void func_0206a9dc(s32 p0) {
    s32 t0 = func_0206a150();
    s32 t1 = func_0206a140(p0);
    s32 t2 = func_020e8168(t1, t0);
    func_0206c524(p0, t2);
}

#pragma thumb reset
