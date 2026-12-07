/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206a140();
s32 func_020e7f5c();
s32 func_0206c500();

void func_0206a9fc(s32 p0) {
    s32 t0 = func_0206a140();
    s32 t1 = func_0206a140(p0);
    func_020e7f5c(t1, t0);
    func_0206c500(p0);
}

#pragma thumb reset
