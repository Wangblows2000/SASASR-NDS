/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WM_MeasureChannel();

void DWCi_MOV_WH_MeasureChannel(s32 p0, s32 p1) {
    WM_MeasureChannel(p0, 3, 0x11, p1, 0x1e);
}

#pragma thumb reset
