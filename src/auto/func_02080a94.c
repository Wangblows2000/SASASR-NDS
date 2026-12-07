/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc0c();
s32 func_0207c844();
void func_02080ab4();
s32 func_0207f11c();

void func_02080a94(void) {
    s32 t0 = func_0208cc0c(0);
    if (t0 == 0) {
        func_0207c844(5);
        func_0207f11c((u32)func_02080ab4);
    }
}

#pragma thumb reset
