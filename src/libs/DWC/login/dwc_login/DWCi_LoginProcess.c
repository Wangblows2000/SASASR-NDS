#include <nitro/types.h>
#include <w31/ctx450.h>

#pragma thumb on

BOOL DWCi_IsError(void);
void DWCi_RemoteLoginProcess(void);
void gpProcess(u32 *);
u64 OS_GetTick(void);
u64 _ll_udiv(u64, u64);
void DWCi_StopLogin(s32, s32);

void DWCi_LoginProcess(void) {
    if (spLoginControl_dwc_login == 0 || DWCi_IsError()) {
        return;
    }
    switch (spLoginControl_dwc_login->state) {
    case 0:
        break;
    case 1:
        DWCi_RemoteLoginProcess();
        break;
    case 2:
    case 3:
    case 4:
        if (spLoginControl_dwc_login->unk0 && *spLoginControl_dwc_login->unk0) {
            gpProcess(spLoginControl_dwc_login->unk0);
        }
        if (spLoginControl_dwc_login->unk30) {
            if (60000 < _ll_udiv((OS_GetTick() - spLoginControl_dwc_login->tick) << 6, 0x82ea)) {
                DWCi_StopLogin(6, 0xffff1172);
                spLoginControl_dwc_login->unk30 = 0;
            }
        }
        break;
    case 5:
        break;
    }
}

#pragma thumb reset
