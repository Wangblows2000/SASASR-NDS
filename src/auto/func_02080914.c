/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc0c();
void func_020809d0();
s32 func_0207f384();
void func_02080938();
s32 func_0207f11c();

void func_02080914(void) {
    s32 t0 = func_0208cc0c(0);
    if (t0 == 0) {
        func_0207f384((u32)func_020809d0);
        func_0207f11c((u32)func_02080938);
    }
}

#pragma thumb reset
