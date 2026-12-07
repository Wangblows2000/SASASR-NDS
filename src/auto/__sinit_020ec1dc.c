/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c6c[];
s32 func_020672b0();
void func_020672e8();
extern u8 data_02118c74[];
s32 func_020ea304();

void __sinit_020ec1dc(void) {
    func_020672b0(data_02118c6c);
    func_020ea304(data_02118c6c, (u32)func_020672e8, data_02118c74);
}

#pragma thumb reset
