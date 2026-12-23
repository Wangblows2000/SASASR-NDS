/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WMi_GetSystemWork();
s32 WMi_CheckInitialized();
s32 DC_InvalidateRange();
s32 MIi_CpuCopyFast();

s32 WM_ReadStatus(s32 p0) {
    s32 t0 = WMi_GetSystemWork();
    s32 t1 = WMi_CheckInitialized();
    s32 v2 = t1;
    if (t1 == 0) {
        if ((s32)p0 == 0) {
            return 6;
        }
        DC_InvalidateRange(*(u32 *)((u8 *)t0 + 0x4), 0x7d0);
        MIi_CpuCopyFast(*(u32 *)((u8 *)t0 + 0x4), p0, 0x7d0);
        v2 = 0;
    }
    return v2;
}

#pragma thumb reset
