/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118bd4[];
s32 func_0206131c();
void func_02061324();
extern u8 data_02118bdc[];
s32 func_020ea304();

void __sinit_020ec14c(void) {
    func_0206131c(data_02118bd4);
    func_020ea304(data_02118bd4, (u32)func_02061324, data_02118bdc);
}

#pragma thumb reset
