/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02118c80[];
s32 func_02065cc0();

void __sinit_020ec200(void) {
    func_02065cc0(data_02118c80);
}

#pragma thumb reset
