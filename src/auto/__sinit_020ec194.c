/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c0c[];
s32 func_02064848();
void func_02064868();
extern u8 data_02118c00[];
s32 func_020ea304();

void __sinit_020ec194(void) {
    func_02064848(data_02118c0c);
    func_020ea304(data_02118c0c, (u32)func_02064868, data_02118c00);
}

#pragma thumb reset
