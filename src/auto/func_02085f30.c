/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc0c();
s32 func_0207f538();
s32 func_0207c844();
void func_02085f60();
s32 func_0207f11c();

void func_02085f30(void) {
    s32 t0 = func_0208cc0c(1);
    if (t0 == 0) {
        s32 t1 = func_0208cc0c(0);
        if (t1 == 0) {
            func_0207f538();
            func_0207c844(1);
            func_0207f11c((u32)func_02085f60);
        }
    }
}

#pragma thumb reset
