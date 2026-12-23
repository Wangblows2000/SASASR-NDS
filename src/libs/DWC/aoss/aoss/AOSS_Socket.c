/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 SOC_Socket();

void AOSS_Socket(void) {
    SOC_Socket();
}

#pragma thumb reset
