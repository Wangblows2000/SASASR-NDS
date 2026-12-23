/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WMi_CheckIdle();
s32 WMi_SetCallbackTable();
s32 WMi_SendCommand();

s32 WM_SetBeaconIndication(s32 p0, s32 p1) {
    s32 t0 = WMi_CheckIdle();
    s32 v1 = t0;
    if (t0 == 0) {
        if ((s32)p1 != 0) {
            if ((s32)p1 != 1) {
                return 6;
            }
        }
        WMi_SetCallbackTable(0x19, p0);
        s32 t2 = WMi_SendCommand(0x19, 1, p1);
        s32 v3 = t2;
        if (t2 == 0) {
            v3 = 2;
        }
        v1 = v3;
    }
    return v1;
}

#pragma thumb reset
