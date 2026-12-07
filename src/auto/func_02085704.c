/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120318[];
s32 func_02085730();
s32 func_0207cb20();
s32 func_0207c864();
s32 func_0207c1b4();
void func_02085780();
s32 func_0207f11c();

void func_02085704(void) {
    *(u8 *)data_02120318 = 0;
    func_02085730(data_02120318, 0);
    func_0207cb20();
    func_0207c864(0x25);
    func_0207c1b4(1);
    func_0207f11c((u32)func_02085780);
}

#pragma thumb reset
