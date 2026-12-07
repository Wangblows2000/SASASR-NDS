/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0207c3ac();
s32 func_0207c400();
void func_02087b18();
s32 func_0207f11c();

void func_02087af8(void) {
    s32 t0 = func_0207c3ac();
    if (t0 != -2) {
        func_0207c400(t0, -2);
        func_0207f11c((u32)func_02087b18);
    }
}

#pragma thumb reset
