/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208d608();
s32 func_020d5174();

s32 func_0208d638(s32 p0) {
    s32 t0 = func_0208d608();
    func_020d5174(t0, 0, p0);
    return t0;
}

#pragma thumb reset
