/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020810c8();
s32 func_0207c864();
s32 func_0207c708();
extern u8 data_021202e0[];
void func_02081118();
s32 func_0207f11c();

void func_0208109c(void) {
    func_020810c8();
    func_0207c864(0x20);
    s32 t0 = func_0207c708(0x3c, -1, 0);
    *(u8 *)data_021202e0 = t0;
    func_0207f11c((u32)func_02081118, data_021202e0);
}

#pragma thumb reset
