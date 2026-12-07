/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208dde0();
s32 func_0208ca74();

s32 func_0208cac0(s32 p0, s32 p1) {
    s32 t0 = func_0208dde0();
    func_0208ca74(p0, p1, t0);
    return t0;
}

#pragma thumb reset
