/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0207cf08();
void func_02082d3c();
s32 func_0207f11c();

void func_02082d24(void) {
    s32 t0 = func_0207cf08();
    if (t0 != 0xff) {
        func_0207f11c((u32)func_02082d3c);
    }
}

#pragma thumb reset
