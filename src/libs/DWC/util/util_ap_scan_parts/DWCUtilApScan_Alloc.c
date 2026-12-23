#include <nitro/types.h>
#include "libs/DWC/util/util_ap_scan.h"
#include "libs/DWC/util/util_heap.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void DWCUtilApScan_Alloc(void) {
    if (*(u32 *)((u8 *)&sWork_util_ap_scan) == 0) {
        s32 t0 = ((s32 (*)())DWCUtilHeap_Alloc)(0x1e60, 0x20);
        *(u32 *)((u8 *)&sWork_util_ap_scan) = t0;
    }
}

#pragma thumb reset
