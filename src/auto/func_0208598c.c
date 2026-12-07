/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208a074();
s32 func_02089254();
s32 func_0208a04c();
void func_020859ac();
s32 func_0207f11c();

void func_0208598c(void) {
    s32 t0 = func_0208a074();
    if (t0 == 0) {
        func_02089254(6);
        func_0208a04c();
        func_0207f11c((u32)func_020859ac);
    }
}

#pragma thumb reset
