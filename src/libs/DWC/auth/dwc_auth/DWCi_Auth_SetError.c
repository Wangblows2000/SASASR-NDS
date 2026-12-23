/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sAuth_dwc_auth[];
s32 OS_LockMutex();
s32 OS_UnlockMutex();

void DWCi_Auth_SetError(s32 p0) {
    OS_LockMutex((*(u32 *)((u8 *)sAuth_dwc_auth + 0x4) + 0x13d8));
    s32 t0 = *(u32 *)((u8 *)sAuth_dwc_auth + 0x4);
    *(u32 *)((u8 *)t0 + 0x1004) = p0;
    OS_UnlockMutex((*(u32 *)((u8 *)sAuth_dwc_auth + 0x4) + 0x13d8), t0);
}

#pragma thumb reset
