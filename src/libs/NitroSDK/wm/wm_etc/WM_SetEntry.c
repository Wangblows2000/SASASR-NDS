/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WMi_CheckStateEx();
s32 WMi_SetCallbackTable();
s32 WMi_SendCommand();

s32 WM_SetEntry(s32 p0, s32 p1) {
    s32 t0 = WMi_CheckStateEx(2, 7, 9);
    s32 v1 = t0;
    if (t0 == 0) {
        WMi_SetCallbackTable(0x21, p0);
        s32 t2 = WMi_SendCommand(0x21, 1, p1);
        s32 v3 = t2;
        if (t2 == 0) {
            v3 = 2;
        }
        v1 = v3;
    }
    return v1;
}

#pragma thumb reset
