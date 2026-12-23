/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_GetConsoleType();
s32 OS_GetInitArenaHi();
s32 OS_SetArenaHi();
s32 OS_GetInitArenaLo();
s32 OS_SetArenaLo();
s32 OS_SetProtectionRegion();

void OS_InitArenaEx(void) {
    OS_GetConsoleType();
    s32 t0 = OS_GetInitArenaHi(2);
    OS_SetArenaHi(2, t0);
    s32 t1 = OS_GetInitArenaLo(2);
    OS_SetArenaLo(2, t1);
    OS_SetProtectionRegion(1, 0x2000000, 0x2a);
}

#pragma thumb reset
