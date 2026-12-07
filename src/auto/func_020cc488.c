/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020ca524();
s32 func_020cb118();

void func_020cc488(s32 p0) {
    s32 t0 = func_020ca524();
    s32 v1 = 5;
    if (t0 == 0) {
        v1 = 0;
    }
    func_020cb118(p0, v1);
}

#pragma thumb reset
