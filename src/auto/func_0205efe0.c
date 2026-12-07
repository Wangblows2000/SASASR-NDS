/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0205e478();
s32 func_020585f8();

void func_0205efe0(void) {
    s32 t0 = func_0205e478();
    func_020585f8(t0, 1);
}

#pragma thumb reset
