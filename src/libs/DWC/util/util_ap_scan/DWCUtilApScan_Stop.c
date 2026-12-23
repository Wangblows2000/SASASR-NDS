#include <nitro/types.h>
#include <w29/wm360.h>

#pragma thumb on

void WM_ReadStatus(volatile u16 *p);
s32 WM_Reset(void (*cb)(void *));
s32 WM_End(void (*cb)(void *));
void DWCUtilApScan_WmCallback(void *msg);

BOOL DWCUtilApScan_Stop(void) {
    sWork_util_ap_scan->f1e5c = 1;
    WM_ReadStatus(&sWork_util_ap_scan->f168c);
    if (sWork_util_ap_scan->f168c != 2) {
        if (WM_Reset(DWCUtilApScan_WmCallback) != 2) {
            return FALSE;
        }
        do {
            WM_ReadStatus(&sWork_util_ap_scan->f168c);
        } while (sWork_util_ap_scan->f168c != 2);
    }
    if (WM_End(DWCUtilApScan_WmCallback) != 2) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
