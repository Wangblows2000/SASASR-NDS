/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 WDS_GetWorkAreaSize();
s32 DWC_Alloc();
extern u8 sSpotScan_ac_spotscan[];
s32 MI_CpuFill8();

s32 DWCi_SpotScan_Start(s32 p0) {
    s32 t0 = WDS_GetWorkAreaSize();
    s32 t1 = DWC_Alloc(1, t0);
    *(u32 *)((u8 *)sSpotScan_ac_spotscan + 0x4) = t1;
    s32 t2 = DWC_Alloc(1, 0x790);
    *(u32 *)sSpotScan_ac_spotscan = t2;
    MI_CpuFill8(t2, 0, 0x790);
    *(u32 *)*(u32 *)sSpotScan_ac_spotscan = p0;
    *(u32 *)((u8 *)sSpotScan_ac_spotscan + 0x8) = 0;
    return 1;
}

#pragma thumb reset
