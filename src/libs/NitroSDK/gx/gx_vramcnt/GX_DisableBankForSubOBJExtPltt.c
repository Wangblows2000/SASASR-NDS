/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 disableBankForX_();
extern u8 data_0212953c[];

void GX_DisableBankForSubOBJExtPltt(void) {
    u32 t0 = *(volatile u32 *)0x4001000;
    *(volatile u32 *)0x4001000 = (0x7fffffff & t0);
    disableBankForX_(data_0212953c, t0, 0x4001000);
}

#pragma thumb reset
