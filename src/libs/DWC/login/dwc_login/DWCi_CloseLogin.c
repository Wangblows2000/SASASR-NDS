/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 spLoginControl_dwc_login[];
s32 DWCi_NasLogin_Free();

void DWCi_CloseLogin(void) {
    s32 t0 = *(u32 *)spLoginControl_dwc_login;
    if (t0 != 0) {
        DWCi_NasLogin_Free(t0);
        *(u32 *)((u8 *)*(u32 *)spLoginControl_dwc_login + 0x4) = 0;
        *(u32 *)((u8 *)*(u32 *)spLoginControl_dwc_login + 0x30) = 0;
    }
}

#pragma thumb reset
