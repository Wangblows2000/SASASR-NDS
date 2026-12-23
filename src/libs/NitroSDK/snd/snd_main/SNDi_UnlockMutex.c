/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sSndMutex[];
s32 OS_UnlockMutex();

void SNDi_UnlockMutex(void) {
    OS_UnlockMutex(sSndMutex);
}

#pragma thumb reset
