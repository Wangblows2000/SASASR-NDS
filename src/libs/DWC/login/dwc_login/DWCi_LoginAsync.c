/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCi_RemoteLogin();
extern u8 spLoginControl_dwc_login[];

s32 DWCi_LoginAsync(void) {
    s32 t0 = DWCi_RemoteLogin();
    if (t0 != 0) {
        *(u32 *)((u8 *)*(u32 *)spLoginControl_dwc_login + 0x4) = 1;
        *(u32 *)((u8 *)*(u32 *)spLoginControl_dwc_login + 0x30) = 0;
        return 1;
    }
    return 0;
}

#pragma thumb reset
