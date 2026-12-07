/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020808a0();
s32 func_0207c864();
s32 func_0207c1b4();
s32 func_0207cb70();
s32 func_02089254();
void func_020808f0();
s32 func_0207f11c();

void func_02080874(void) {
    func_020808a0();
    func_0207c864(0x1e);
    func_0207c1b4(0);
    func_0207cb70(1);
    func_02089254(0xb);
    func_0207f11c((u32)func_020808f0);
}

#pragma thumb reset
