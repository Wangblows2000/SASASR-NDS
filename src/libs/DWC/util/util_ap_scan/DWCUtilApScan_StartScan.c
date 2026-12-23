/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_ap_scan[];
void DWCUtilApScan_WmCallback();
s32 WM_StartScanEx();

s32 DWCUtilApScan_StartScan(void) {
    s32 t0 = WM_StartScanEx((u32)DWCUtilApScan_WmCallback, (*(u32 *)sWork_util_ap_scan + 0x1648));
    if (t0 == 2) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
