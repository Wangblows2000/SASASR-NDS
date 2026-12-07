/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020e3954();
s32 func_0208f560();
s32 func_020e378c();

void func_0208f588(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = func_020e3954(p2, 0);
    func_0208f560(p0, p1, t0, p3);
    func_020e378c(p2);
}

#pragma thumb reset
