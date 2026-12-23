/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CARD_TryWaitBackupAsync();
s32 CARD_WaitBackupAsync();
s32 CARDi_UnlockResource();

void CARD_UnlockBackup(s32 p0) {
    s32 t0 = CARD_TryWaitBackupAsync();
    if (t0 == 0) {
        CARD_WaitBackupAsync();
    }
    CARDi_UnlockResource(p0, 2);
}

#pragma thumb reset
