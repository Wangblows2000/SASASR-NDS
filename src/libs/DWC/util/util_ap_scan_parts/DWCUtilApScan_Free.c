// bss: 0x02120360-0x02120364
#include <nitro/types.h>
#include "libs/DWC/util/util_ap_scan.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/NitroSDK/wm/wm_sync.h"

#define sWork_util_ap_scan data_02120360_ext

#undef sWork_util_ap_scan

#pragma thumb on

DWCUtilApScanWork *sWork_util_ap_scan = 0;

void DWCUtilApScan_Free(void) {
    if (sWork_util_ap_scan != NULL) {
        while (WM_GetAllowedChannel() != 0x8000) {
        }
        DWCUtilHeap_FreeAndClear((u8 *)&sWork_util_ap_scan);
    }
}

#pragma thumb reset
