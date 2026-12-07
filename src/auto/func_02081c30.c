/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021202f4[];
s32 func_02081c5c();
s32 func_0207cb20();
s32 func_0207c864();
s32 func_02089254();
void func_02081ca4();
s32 func_0207f11c();

void func_02081c30(void) {
    *(u8 *)data_021202f4 = 0;
    func_02081c5c(data_021202f4, 0);
    func_0207cb20();
    func_0207c864(0x23);
    func_02089254(0x10);
    func_0207f11c((u32)func_02081ca4);
}

#pragma thumb reset
