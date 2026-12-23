/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 disableBankForX_();
extern u8 data_0212953a[];

void GX_DisableBankForSubBGExtPltt(void) {
    u32 t0 = *(volatile u32 *)0x4001000;
    *(volatile u32 *)0x4001000 = (0xbfffffff & t0);
    disableBankForX_(data_0212953a, t0, 0x4001000);
}

#pragma thumb reset
