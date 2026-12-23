/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WMi_StartParentEx();

void WM_StartParent(s32 p0) {
    WMi_StartParentEx(p0, 1);
}

#pragma thumb reset
