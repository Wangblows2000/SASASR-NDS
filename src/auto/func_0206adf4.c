/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206a140();
s32 func_0206a150();
s32 func_0206c524();

void func_0206adf4(s32 p0) {
    s32 t0 = func_0206a140();
    s32 t1 = func_0206a150(p0);
    if (t0 >= 0) {
        func_0206c524(p0, (t1 << t0));
        return;
    }
    func_0206c524(p0, ((u32)t1 >> t0));
}

#pragma thumb reset
