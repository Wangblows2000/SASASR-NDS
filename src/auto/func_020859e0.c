/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212031c[];
s32 func_02085a0c();
s32 func_0207cb20();
s32 func_0207c864();
s32 func_0207c1b4();
void func_02085a5c();
s32 func_0207f11c();

void func_020859e0(void) {
    *(u8 *)data_0212031c = 0;
    func_02085a0c(data_0212031c, 0);
    func_0207cb20();
    func_0207c864(0x2a);
    func_0207c1b4(2);
    func_0207f11c((u32)func_02085a5c);
}

#pragma thumb reset
