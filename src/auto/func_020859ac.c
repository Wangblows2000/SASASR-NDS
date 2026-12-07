/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208a084();
void func_02085848();
s32 func_0207f11c();

void func_020859ac(void) {
    s32 t0 = func_0208a084();
    if (t0 == 0) {
        func_0207f11c((u32)func_02085848);
    }
}

#pragma thumb reset
