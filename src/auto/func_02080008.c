/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0207c3ac();
s32 func_02089254();
void func_02080024();
s32 func_0207f11c();

void func_02080008(void) {
    s32 t0 = func_0207c3ac();
    if (t0 == 0) {
        func_02089254(6);
        func_0207f11c((u32)func_02080024);
    }
}

#pragma thumb reset
