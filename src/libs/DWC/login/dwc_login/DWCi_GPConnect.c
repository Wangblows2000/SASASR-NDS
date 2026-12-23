#include <nitro/types.h>
#include <w31/ctx450.h>

#pragma thumb on

u64 OS_GetTick(void);
s32 gpConnectPreAuthenticatedA(u32 *, u8 *, u8 *, u32, u32, u32, u32);
s32 DWCi_HandleGPError_dwc_login(s32);

void DWCi_GPConnect(u32 a0, s32 state) {
    u64 t = OS_GetTick();
    spLoginControl_dwc_login->tick = t;
    spLoginControl_dwc_login->unk30 = 1;
    if (DWCi_HandleGPError_dwc_login(gpConnectPreAuthenticatedA(spLoginControl_dwc_login->unk0, spLoginControl_dwc_login->unk48, spLoginControl_dwc_login->unk148, 1, 0, a0, 0)) == 0) {
        spLoginControl_dwc_login->state = state;
    }
}

#pragma thumb reset
