/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206a140();
s32 func_0206c500();

void func_0206ae3c(s32 p0) {
    s32 t0 = func_0206a140();
    s32 t1 = func_0206a140(p0);
    if (t0 >= 0) {
        func_0206c500(p0, ((s32)t1 >> t0));
        return;
    }
    func_0206c500(p0, (t1 << t0));
}

#pragma thumb reset
