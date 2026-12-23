/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_Sleep();

void AOSS_Sleep(void) {
    OS_Sleep();
}

#pragma thumb reset
