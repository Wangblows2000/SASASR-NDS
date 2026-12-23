/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 disableBankForX_();
extern u8 data_02129532[];

void GX_DisableBankForBGExtPltt(void) {
    u32 t0 = *(volatile u32 *)0x4000000;
    *(volatile u32 *)0x4000000 = (0xbfffffff & t0);
    disableBankForX_(data_02129532, t0, 0x4000000);
}

#pragma thumb reset
