/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sSndMutex[];
s32 OS_LockMutex();

void SNDi_LockMutex(void) {
    OS_LockMutex(sSndMutex);
}

#pragma thumb reset
