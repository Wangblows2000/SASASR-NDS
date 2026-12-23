/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sAuth_dwc_auth[];
s32 OS_LockMutex();
s32 OS_UnlockMutex();

s32 DWC_Auth_GetError(void) {
    s32 t0 = *(u32 *)((u8 *)sAuth_dwc_auth + 0x4);
    if (t0 == 0) {
        return 0x16;
    }
    OS_LockMutex((t0 + 0x13d8));
    s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)sAuth_dwc_auth + 0x4) + 0x1004);
    OS_UnlockMutex((*(u32 *)((u8 *)sAuth_dwc_auth + 0x4) + 0x13d8), *(u32 *)((u8 *)sAuth_dwc_auth + 0x4));
    return t1;
}

#pragma thumb reset
