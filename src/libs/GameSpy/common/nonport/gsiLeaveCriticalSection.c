/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_UnlockMutex();

void gsiLeaveCriticalSection(void) {
    OS_UnlockMutex();
}

#pragma thumb reset
