// bss: 0x02120360-0x02120364
#include <nitro/types.h>
#define sWork_util_ap_scan data_02120360_ext
#include <w29/wm360.h>
#undef sWork_util_ap_scan

#pragma thumb on

UnkStruct_02120360 *sWork_util_ap_scan = 0;
s32 WM_GetAllowedChannel(void);
void DWCUtilHeap_FreeAndClear(void *p);

void DWCUtilApScan_Free(void) {
    if (sWork_util_ap_scan != NULL) {
        while (WM_GetAllowedChannel() != 0x8000) {
        }
        DWCUtilHeap_FreeAndClear(&sWork_util_ap_scan);
    }
}

#pragma thumb reset
