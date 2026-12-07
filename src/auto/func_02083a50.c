/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208a074();
s32 func_02089254();
s32 func_0208a04c();
void func_02083a70();
s32 func_0207f11c();

void func_02083a50(void) {
    s32 t0 = func_0208a074();
    if (t0 == 0) {
        func_02089254(6);
        func_0208a04c();
        func_0207f11c((u32)func_02083a70);
    }
}

#pragma thumb reset
