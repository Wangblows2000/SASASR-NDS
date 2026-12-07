/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02080ba0();
s32 func_0207c864();
void func_02080bdc();
s32 func_0207f11c();

void func_02080b88(void) {
    func_02080ba0();
    func_0207c864(0x1a);
    func_0207f11c((u32)func_02080bdc);
}

#pragma thumb reset
