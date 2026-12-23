/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WMi_EnableEx();

void WM_Enable(s32 p0) {
    WMi_EnableEx(p0, 0);
}

#pragma thumb reset
