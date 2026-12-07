/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02038328();
s32 func_02032424();

void func_02030060(void) {
    s32 t0 = func_02038328(0x2724);
    if (t0 != 0) {
        func_02032424();
    }
}

#pragma thumb reset
