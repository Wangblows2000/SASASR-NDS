/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0207587c();
s32 func_02075084();

void func_020751e4(s32 p0) {
    s32 t0 = func_0207587c();
    func_02075084(p0, t0);
}

#pragma thumb reset
