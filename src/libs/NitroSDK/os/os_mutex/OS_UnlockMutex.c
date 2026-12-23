/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OSi_UnlockMutexCore();

void OS_UnlockMutex(s32 p0) {
    OSi_UnlockMutexCore(p0, 0x10000000);
}

#pragma thumb reset
