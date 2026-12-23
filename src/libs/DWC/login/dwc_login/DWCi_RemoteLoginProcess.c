#include <nitro/types.h>
#include <w31/ctx450.h>

#pragma thumb on

void DWCi_NasLogin_Process(void);
BOOL DWCi_NasLogin_IsDone(void);
BOOL DWCi_NasLogin_IsSucceeded(void);
void DWCi_NasLogin_GetToken(u8 *, u8 *);
void DWCi_NasLogin_Free(void);
BOOL DWCi_Acc_IsAuthentic(u32);
void DWCi_GPConnect(void *, s32);
u64 DWCi_NasLogin_GetUserId(void);
void DWCi_Acc_SetUserId(u8 *, u64);
s32 DWCi_NasLogin_GetErrorCode(void);
void DWCi_StopLogin(s32, s32);
void DWCi_GPConnectCallback(void);

void DWCi_RemoteLoginProcess(void) {
    s32 n;
    DWCi_NasLogin_Process();
    if (!DWCi_NasLogin_IsDone()) {
        return;
    }
    if (DWCi_NasLogin_IsSucceeded()) {
        DWCi_NasLogin_GetToken(spLoginControl_dwc_login->unk48, spLoginControl_dwc_login->unk148);
        DWCi_NasLogin_Free();
        if (DWCi_Acc_IsAuthentic(spLoginControl_dwc_login->unk1C)) {
            DWCi_GPConnect(DWCi_GPConnectCallback, 2);
            return;
        }
        DWCi_Acc_SetUserId(spLoginControl_dwc_login->unk3C, DWCi_NasLogin_GetUserId());
        DWCi_GPConnect(DWCi_GPConnectCallback, 3);
        return;
    }
    n = DWCi_NasLogin_GetErrorCode();
    if (n <= -29000) {
        DWCi_StopLogin(9, n);
        return;
    }
    DWCi_StopLogin(2, n);
}

#pragma thumb reset
