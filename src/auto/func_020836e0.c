/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc0c();
s32 func_0207e0f0();
s32 func_02089254();
void func_02083704();
s32 func_0207f11c();

void func_020836e0(void) {
    s32 t0 = func_0208cc0c(1);
    if (t0 == 0) {
        func_0207e0f0();
        func_02089254(0x15);
        func_0207f11c((u32)func_02083704);
    }
}

#pragma thumb reset
