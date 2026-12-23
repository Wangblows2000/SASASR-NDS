/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sNetcheck_dwc_netcheck[];
s32 OS_LockMutex();
s32 OS_UnlockMutex();

void DWCi_Netcheck_SetError(s32 p0) {
    OS_LockMutex((*(u32 *)((u8 *)sNetcheck_dwc_netcheck + 0x4) + 0x11dc));
    s32 t0 = *(u32 *)((u8 *)sNetcheck_dwc_netcheck + 0x4);
    *(u32 *)((u8 *)t0 + 0x1000) = p0;
    OS_UnlockMutex((*(u32 *)((u8 *)sNetcheck_dwc_netcheck + 0x4) + 0x11dc), t0);
}

#pragma thumb reset
