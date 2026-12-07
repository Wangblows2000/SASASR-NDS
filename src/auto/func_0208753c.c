/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02120340[];
s32 func_02087560();
s32 func_0207c864();
void func_020875a8();
s32 func_0207f11c();

void func_0208753c(void) {
    *(u8 *)data_02120340 = 0;
    func_02087560(data_02120340, 0);
    func_0207c864(0x2d);
    func_0207f11c((u32)func_020875a8);
}

#pragma thumb reset
