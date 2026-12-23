/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 spLoginControl_dwc_login[];

s32 DWCi_GetUserData(void) {
    s32 t0 = *(u32 *)spLoginControl_dwc_login;
    if (t0 != 0) {
        return *(u32 *)((u8 *)t0 + 0x1c);
    }
    return 0;
}

#pragma thumb reset
