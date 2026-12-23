/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CARDi_TryWaitAsync();

void CARD_TryWaitBackupAsync(void) {
    CARDi_TryWaitAsync();
}

#pragma thumb reset
