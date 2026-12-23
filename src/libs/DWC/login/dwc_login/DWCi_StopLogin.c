#include <nitro/types.h>
#include <w31/ctx450.h>

#pragma thumb on

void DWCi_SetError(s32, s32);
void DWCi_CloseLogin(void);

void DWCi_StopLogin(s32 err, s32 code) {
    if (spLoginControl_dwc_login == 0 || err == 0) {
        return;
    }
    DWCi_SetError(err, code);
    if (spLoginControl_dwc_login->cb) {
        spLoginControl_dwc_login->cb(err, 0, spLoginControl_dwc_login->unk18);
    }
    DWCi_CloseLogin();
}

#pragma thumb reset
