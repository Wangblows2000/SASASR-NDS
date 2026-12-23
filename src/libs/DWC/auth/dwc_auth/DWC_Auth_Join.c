/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sAuth_dwc_auth[];
s32 OS_IsThreadTerminated();
s32 OS_JoinThread();

void DWC_Auth_Join(void) {
    s32 t0 = *(u32 *)((u8 *)sAuth_dwc_auth + 0x4);
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)sAuth_dwc_auth + 0x4) + 0x1384) != 0) {
        s32 t1 = OS_IsThreadTerminated((t0 + 0x1318), t0);
        if (t1 == 0) {
            OS_JoinThread((*(u32 *)((u8 *)sAuth_dwc_auth + 0x4) + 0x1318));
        }
    }
}

#pragma thumb reset
