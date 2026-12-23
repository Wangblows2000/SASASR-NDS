/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_InitMutex();

void gsiInitializeCriticalSection(void) {
    OS_InitMutex();
}

#pragma thumb reset
