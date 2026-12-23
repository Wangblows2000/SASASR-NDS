/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WMi_InitializeEx();

void WM_Initialize(s32 p0, s32 p1, s32 p2) {
    WMi_InitializeEx(p0, p1, p2, 0);
}

#pragma thumb reset
