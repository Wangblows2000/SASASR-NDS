/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208a084();
s32 func_0207c400();
s32 func_020882c4();
void func_020820a0();
s32 func_0207f11c();

void func_02082b34(void) {
    s32 t0 = func_0208a084();
    if (t0 == 0) {
        func_0207c400();
        func_020882c4();
        func_0207f11c((u32)func_020820a0);
    }
}

#pragma thumb reset
