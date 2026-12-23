/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CARDi_LockResource();

void CARD_LockBackup(s32 p0) {
    CARDi_LockResource(p0, 2);
}

#pragma thumb reset
