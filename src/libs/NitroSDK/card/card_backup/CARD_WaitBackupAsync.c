/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CARDi_WaitAsync();

void CARD_WaitBackupAsync(void) {
    CARDi_WaitAsync();
}

#pragma thumb reset
