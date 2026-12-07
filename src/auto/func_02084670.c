/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208cc0c();
s32 func_0208cc24();
void func_020846a4();
s32 func_0207f11c();

void func_02084670(void) {
    s32 t0 = func_0208cc0c(1);
    if (t0 == 0) {
        func_0208cc24(3, 1, 1, 8);
        func_0208cc24(3, 0, 0x1d, 8);
        func_0207f11c((u32)func_020846a4);
    }
}

#pragma thumb reset
