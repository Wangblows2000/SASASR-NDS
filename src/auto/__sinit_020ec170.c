/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118bec[];
s32 func_02063c10();
void func_02063c18();
extern u8 data_02118bf4[];
s32 func_020ea304();

void __sinit_020ec170(void) {
    func_02063c10(data_02118bec);
    func_020ea304(data_02118bec, (u32)func_02063c18, data_02118bf4);
}

#pragma thumb reset
