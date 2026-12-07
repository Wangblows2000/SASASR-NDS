/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120320[];
s32 func_02085cf4();
s32 func_0207cb20();
s32 func_0207c864();
s32 func_02089254();
void func_02085d44();
s32 func_0207f11c();

void func_02085cc8(void) {
    *(u8 *)data_02120320 = 0;
    func_02085cf4(data_02120320, 0);
    func_0207cb20();
    func_0207c864(0x26);
    func_02089254(0x10);
    func_0207f11c((u32)func_02085d44);
}

#pragma thumb reset
