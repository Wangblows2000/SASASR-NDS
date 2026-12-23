#include <nitro/types.h>

#pragma thumb on

u8 *DWCi_GetMatchCnt(void);
void DWCi_InitMatching(u32, u32, u32, u32);
void DWCi_SetAttemptCallback(u32, u32, u32);
void MI_CpuCopy8(void *, void *, u32);
void DWCi_StopMatchingWithError(s32, s32);
void DWCi_SetMatchStatus(u32);
u32 ServerBrowserNew(u32, u32, u32, u32, u32, u32, u32, void *, u32);
void DWCi_SBCallback(void);
BOOL DWCi_HandleSBError(s32);
void DWCi_SetMatchGPStatus(u32);
BOOL DWCi_HandleGPError_dwc_match(void);
s32 DWCi_QR2Startup(u32);
void qr2_send_statechanged(u32);
s32 DWCi_UpdateServerBrowserAsync(u32);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))

void DWCi_ConnectToFriendsAsync(u32 a0, void *a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4, u32 s5,
                   u32 s6, u32 s7, u32 s8) {
    DWCi_InitMatching(1, a3, s0, s1);
    F32(0x780) = s4;
    F32(0x624) = 1;
    F32(0x784) = s5;
    F32(0x778) = s2;
    F32(0x77c) = s3;
    F32(0x7b0) = a0;
    DWCi_SetAttemptCallback(s6, s7, s8);
    MI_CpuCopy8(a1, DWCi_GetMatchCnt() + 0x694, a2);
    F32(0x6d4) = a2;
    if (a2 == 0) {
        DWCi_StopMatchingWithError(10, 0);
        return;
    }
    DWCi_SetMatchStatus(0x16);
    if (F32(0x5e0) == 0) {
        F32(0x5e0) = ServerBrowserNew(F32(0x684), F32(0x684), F32(0x688), 0, 0x14, 1, 0, DWCi_SBCallback, 0);
    }
    if (F32(0x5e0) == 0 && DWCi_HandleSBError(5)) {
        return;
    }
    DWCi_SetMatchGPStatus(4);
    if (DWCi_HandleGPError_dwc_match()) {
        return;
    }
    *(u8 *)(DWCi_GetMatchCnt() + 0x14) = 3;
    if (F32(0x10) == 0) {
        if (DWCi_QR2Startup(F32(0x678)) != 0) {
            return;
        }
    } else {
        qr2_send_statechanged(F32(0x10));
    }
    if (DWCi_HandleSBError(DWCi_UpdateServerBrowserAsync(F32(0x678)))) {
        return;
    }
}

#pragma thumb reset
