/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021202dc[];
s32 func_02080f70();
s32 func_0207c864();
void func_02080fb8();
s32 func_0207f11c();

void func_02080f4c(void) {
    *(u8 *)data_021202dc = 0;
    func_02080f70(data_021202dc, 0);
    func_0207c864(0x21);
    func_0207f11c((u32)func_02080fb8);
}

#pragma thumb reset
