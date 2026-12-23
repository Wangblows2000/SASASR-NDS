/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_usb_search[];

void DWCUtilUsbSearch_SetCallback(s32 p0) {
    *(u32 *)((u8 *)*(u32 *)sWork_util_usb_search + 0x1370) = p0;
}

#pragma thumb reset
