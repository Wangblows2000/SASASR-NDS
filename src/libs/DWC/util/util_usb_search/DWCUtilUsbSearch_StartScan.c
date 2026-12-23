/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_usb_search[];
void DWCUtilUsbSearch_WmCallback();
s32 WM_StartScanEx();

s32 DWCUtilUsbSearch_StartScan(void) {
    s32 t0 = WM_StartScanEx((u32)DWCUtilUsbSearch_WmCallback, (*(u32 *)sWork_util_usb_search + 0x1374));
    if (t0 == 2) {
        return 1;
    }
    return 0;
}

#pragma thumb reset
