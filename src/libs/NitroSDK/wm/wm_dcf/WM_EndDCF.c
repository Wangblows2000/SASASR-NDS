/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WMi_GetSystemWork();
s32 WMi_CheckStateEx();
s32 DC_InvalidateRange();
s32 WMi_SetCallbackTable();
s32 WMi_SendCommand();

s32 WM_EndDCF(s32 p0) {
    s32 t0 = WMi_GetSystemWork();
    s32 t1 = WMi_CheckStateEx(1, 0xb);
    s32 v2 = t1;
    if (t1 == 0) {
        DC_InvalidateRange((*(u32 *)((u8 *)t0 + 0x4) + 0x10), 4);
        if (*(u32 *)((u8 *)*(u32 *)((u8 *)t0 + 0x4) + 0x10) == 0) {
            return 3;
        }
        WMi_SetCallbackTable(0x13, p0);
        s32 t3 = WMi_SendCommand(0x13, 0);
        s32 v4 = t3;
        if (t3 == 0) {
            v4 = 2;
        }
        v2 = v4;
    }
    return v2;
}

#pragma thumb reset
