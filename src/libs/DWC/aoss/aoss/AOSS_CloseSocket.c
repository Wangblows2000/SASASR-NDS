/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SOC_Close();

void AOSS_CloseSocket(void) {
    SOC_Close();
}

#pragma thumb reset
