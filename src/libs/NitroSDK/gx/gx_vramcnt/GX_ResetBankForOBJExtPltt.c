/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 resetBankForX_();
extern u8 data_02129534[];

void GX_ResetBankForOBJExtPltt(void) {
    u32 t0 = *(volatile u32 *)0x4000000;
    *(volatile u32 *)0x4000000 = (0x7fffffff & t0);
    resetBankForX_(data_02129534, t0, 0x4000000);
}

#pragma thumb reset
