/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WCMi_IsSameMemory();

void WCM_CompareBssID(s32 p0, s32 p1) {
    WCMi_IsSameMemory(p0, p1, 6);
}

#pragma thumb reset
