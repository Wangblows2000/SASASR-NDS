/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208a084();
void func_0207fde4();
s32 func_0207f11c();

void func_0207fef8(void) {
    s32 t0 = func_0208a084();
    if (t0 == 0) {
        func_0207f11c((u32)func_0207fde4);
    }
}

#pragma thumb reset
