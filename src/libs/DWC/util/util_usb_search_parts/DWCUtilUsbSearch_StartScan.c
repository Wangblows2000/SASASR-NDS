#include <nitro/types.h>
#include "libs/DWC/util/util_usb_search.h"
#include "libs/NitroSDK/mb/mb_wm.h"
#include "libs/NitroSDK/wm/wm_standard.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 DWCUtilUsbSearch_StartScan(void) {
    s32 t0 = WM_StartScanEx((void *)(u32)DWCUtilUsbSearch_WmCallback, (const WMScanExParam *)(*(u32 *)((u8 *)&sWork_util_usb_search) + 0x1374));
    if (t0 == 2) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
