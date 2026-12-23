/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WCMi_Init();

void WCM_Init(s32 p0, s32 p1) {
    WCMi_Init(p0, p1, 1);
}

#pragma thumb reset
