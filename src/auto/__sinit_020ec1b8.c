/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c50[];
s32 func_02065320();
void func_0206532c();
extern u8 data_02118c5c[];
s32 func_020ea304();

void __sinit_020ec1b8(void) {
    func_02065320(data_02118c50);
    func_020ea304(data_02118c50, (u32)func_0206532c, data_02118c5c);
}

#pragma thumb reset
