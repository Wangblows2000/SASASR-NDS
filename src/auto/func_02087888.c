/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120344[];
s32 func_020878b8();
s32 func_0207cae0();
s32 func_0207c864();
s32 func_02089254();
void func_02087908();
s32 func_0207f11c();

void func_02087888(void) {
    *(u8 *)data_02120344 = 0;
    func_020878b8(data_02120344, 0);
    func_0207cae0(8);
    func_0207c864(0x29);
    func_02089254(0x10);
    func_0207f11c((u32)func_02087908);
}

#pragma thumb reset
