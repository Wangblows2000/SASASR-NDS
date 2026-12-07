/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc0c();
void func_020875e4();
s32 func_0207f11c();

void func_020875cc(void) {
    s32 t0 = func_0208cc0c(0);
    if (t0 == 0) {
        func_0207f11c((u32)func_020875e4);
    }
}

#pragma thumb reset
