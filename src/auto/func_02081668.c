/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0207c3ac();
void func_02081684();
s32 func_0207f11c();

void func_02081668(void) {
    s32 t0 = func_0207c3ac();
    if (t0 != -2) {
        func_0207f11c((u32)func_02081684, -2);
    }
}

#pragma thumb reset
