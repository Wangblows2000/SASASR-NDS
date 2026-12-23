/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_ap_scan[];
s32 DWCUtilHeap_Alloc();

void DWCUtilApScan_Alloc(void) {
    if (*(u32 *)sWork_util_ap_scan == 0) {
        s32 t0 = DWCUtilHeap_Alloc(0x1e60, 0x20);
        *(u32 *)sWork_util_ap_scan = t0;
    }
}

#pragma thumb reset
