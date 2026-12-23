#include <nitro/types.h>

#pragma thumb on

u8 *DWCi_GetMatchCnt(void);
void DWCi_InitMatching(u32, u32, u32, u32);
void DWCi_SetAttemptCallback(u32, u32, u32);
void DWCi_SetMatchStatus(u32);
void DWCi_SetHostState(u32);
u32 ServerBrowserNew(u32, u32, u32, u32, u32, u32, u32, void *, u32);
void DWCi_SBCallback(void);
BOOL DWCi_HandleSBError(s32);
void DWCi_SetMatchGPStatus(u32);
BOOL DWCi_HandleGPError_dwc_match(void);
s32 DWCi_QR2Startup(u32);
void qr2_send_statechanged(u32);
s32 DWCi_UpdateServerBrowserAsync(u32);
u32 DWCi_GetNewGroupId(void);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))

void DWCi_SetupGameServer(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4) {
    DWCi_InitMatching(2, a1, a2, a3);
    F32(0x778) = s0;
    F32(0x77c) = s1;
    F32(0x7b0) = a0;
    DWCi_SetAttemptCallback(s2, s3, s4);
    DWCi_SetMatchStatus(0x16);
    DWCi_SetMatchGPStatus(6);
    if (DWCi_HandleGPError_dwc_match()) {
        return;
    }
    DWCi_SetHostState(2);
    F32(0x7c4) = 1;
    if (F32(0x10) == 0) {
        if (DWCi_QR2Startup(F32(0x678)) != 0) {
            return;
        }
    }
    F32(0x790) = DWCi_GetNewGroupId();
    if (F32(0x5e0) == 0) {
        F32(0x5e0) = ServerBrowserNew(F32(0x684), F32(0x684), F32(0x688), 0, 0x14, 1, 0, DWCi_SBCallback, 0);
    }
    qr2_send_statechanged(F32(0x10));
    if (DWCi_HandleSBError(DWCi_UpdateServerBrowserAsync(F32(0x678)))) {
        return;
    }
}

#pragma thumb reset
