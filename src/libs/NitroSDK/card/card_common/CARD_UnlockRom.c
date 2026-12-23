/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_UnlockCard();
s32 CARDi_UnlockResource();

void CARD_UnlockRom(s32 p0) {
    OS_UnlockCard();
    CARDi_UnlockResource(p0, 1);
}

#pragma thumb reset
