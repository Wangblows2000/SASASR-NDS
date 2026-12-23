#include <nitro/types.h>
#include <w29/wm360.h>

#pragma thumb on

extern const UnkCfg_w29_44 kScanParam_util_ap_scan;
void MIi_CpuClear16(u16 v, void *dst, u32 size);
s32 WM_Initialize(void *work, void (*cb)(void *), s32 a);
void WM_ReadStatus(volatile u16 *p);
u16 WM_GetDispersionScanPeriod(void);
BOOL DWCUtilApScan_StartScan(void);
void DWCUtilApScan_WmCallback(void *msg);

BOOL DWCUtilApScan_Start(void) {
    MIi_CpuClear16(0, sWork_util_ap_scan->f1300, sizeof(sWork_util_ap_scan->f1300));
    if (WM_Initialize(sWork_util_ap_scan, DWCUtilApScan_WmCallback, 3) != 2) {
        return FALSE;
    }
    do {
        WM_ReadStatus(&sWork_util_ap_scan->f168c);
    } while (sWork_util_ap_scan->f168c != 2);
    sWork_util_ap_scan->f1648 = kScanParam_util_ap_scan;
    sWork_util_ap_scan->f1648.buf = sWork_util_ap_scan->f0f00;
    sWork_util_ap_scan->f1648.f8 = WM_GetDispersionScanPeriod();
    if (DWCUtilApScan_StartScan()) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
