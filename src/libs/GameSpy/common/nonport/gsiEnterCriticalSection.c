/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_LockMutex();

void gsiEnterCriticalSection(void) {
    OS_LockMutex();
}

#pragma thumb reset
