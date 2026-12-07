/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0207c3ac();
s32 func_020896ac();
s32 func_0207c400();
void func_020866f8();
s32 func_0207f11c();

void func_020866d0(void) {
    s32 t0 = func_0207c3ac();
    if (t0 != -2) {
        s32 t1 = func_020896ac(t0, -2);
        if (t1 != 1) {
            func_0207c400();
            func_0207f11c((u32)func_020866f8);
        }
    }
}

#pragma thumb reset
