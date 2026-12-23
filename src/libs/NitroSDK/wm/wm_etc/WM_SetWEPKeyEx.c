/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WMi_CheckIdle();
s32 DC_StoreRange();
s32 WMi_SetCallbackTable();
s32 WMi_SendCommand();

s32 WM_SetWEPKeyEx(s32 p0, s32 p1, s32 p2, s32 p3) {
    s32 t0 = WMi_CheckIdle();
    s32 v1 = t0;
    if (t0 == 0) {
        if ((u32)(s32)p1 > (u32)3) {
            return 6;
        }
        if ((s32)p1 != 0) {
            if ((s32)p3 == 0) {
                return 6;
            }
            DC_StoreRange(p3, 0x50);
        }
        WMi_SetCallbackTable(0x27, p0);
        s32 t2 = WMi_SendCommand(0x27, 3, p1, p3, p2);
        s32 v3 = t2;
        if (t2 == 0) {
            v3 = 2;
        }
        v1 = v3;
    }
    return v1;
}

#pragma thumb reset
