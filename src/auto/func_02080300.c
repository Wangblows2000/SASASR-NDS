/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0207c3ac();
s32 func_02089254();
void func_0208031c();
s32 func_0207f11c();

void func_02080300(void) {
    s32 t0 = func_0207c3ac();
    if (t0 == 0) {
        func_02089254(7);
        func_0207f11c((u32)func_0208031c);
    }
}

#pragma thumb reset
