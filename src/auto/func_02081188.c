/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0207c3ac();
s32 func_0207f370();
s32 func_0207c400();
void func_020811b0();
s32 func_0207f11c();

void func_02081188(void) {
    s32 t0 = func_0207c3ac();
    if (t0 != -2) {
        s32 t1 = func_0207f370(t0, -2);
        if (t1 != 0) {
            func_0207c400();
            func_0207f11c((u32)func_020811b0);
        }
    }
}

#pragma thumb reset
