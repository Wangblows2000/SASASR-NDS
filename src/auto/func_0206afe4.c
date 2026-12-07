/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0206a150();
s32 func_0206c500();

void func_0206afe4(s32 p0) {
    s32 t0 = func_0206a150();
    s32 t1 = func_0206a150(p0);
    s32 v2 = 1;
    if ((u32)t1 <= (u32)t0) {
        v2 = 0;
    }
    func_0206c500(p0, v2);
}

#pragma thumb reset
