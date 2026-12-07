/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc0c();
void func_02087414();
s32 func_0207f11c();

void func_020873f0(void) {
    s32 t0 = func_0208cc0c(1);
    if (t0 == 0) {
        s32 t1 = func_0208cc0c(0);
        if (t1 == 0) {
            func_0207f11c((u32)func_02087414);
        }
    }
}

#pragma thumb reset
