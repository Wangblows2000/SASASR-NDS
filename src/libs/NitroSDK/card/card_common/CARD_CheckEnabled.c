/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CARD_IsEnabled();
s32 OS_Terminate();

void CARD_CheckEnabled(void) {
    s32 t0 = CARD_IsEnabled();
    if (t0 == 0) {
        OS_Terminate();
    }
}

#pragma thumb reset
