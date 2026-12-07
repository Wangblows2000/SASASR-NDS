/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc();
s32 func_020d97cc();
s32 func_020d8410();

void func_020d96ac(s32 p0, s32 p1) {
    s32 t0 = func_020d83fc();
    func_020d97cc(p1);
    func_020d8410(t0);
}

#pragma thumb reset
