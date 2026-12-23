#include <nitro/types.h>
#include "w93/ctx454.h"

void DWC_UpdateConnection(void);
BOOL DWCi_IsError(void);
s32 GSIAvailableCheckThink(void);
void gpInitialize(u8 *a, u32 b, u32 c, u32 d);
BOOL DWCi_HandleGPError_dwc_main(void);
void gpSetCallback(u8 *a, u32 k, void (*cb)(void), u32 d);
void DWCi_GPErrorCallback(void);
void DWCi_GPRecvBuddyMessageCallback(void);
void DWCi_GPRecvBuddyAuthCallback(void);
void DWCi_GPRecvBuddyRequestCallback(void);
void DWCi_GPRecvBuddyStatusCallback(void);
void DWCi_ChangeState(s32 v);
BOOL DWCi_LoginAsync(void);
void DWCi_StopLogin(s32 err, s32 code);
void DWCi_LoginProcess(void);
void DWCi_FriendProcess(void);
void DWCi_MatchProcess(BOOL v);
void DWCi_TransportProcess(void);
void qr2_shutdown(void *p);

#pragma thumb on
static inline void Tail(void)
{
    if (sWork_dwc_main.p->unk39C == 1) {
        if (sWork_dwc_main.p->unk360 != 0) {
            qr2_shutdown(sWork_dwc_main.p->unk360);
            sWork_dwc_main.p->unk360 = 0;
        }
        sWork_dwc_main.p->unk39C = 0;
    }
}

void DWC_ProcessFriendsMatch(void)
{
    DWC_UpdateConnection();
    if (sWork_dwc_main.p == 0 || sWork_dwc_main.p->state == 0 || DWCi_IsError() != 0) {
        return;
    }
    switch (sWork_dwc_main.p->state) {
    case 0:
        break;
    case 1:
        switch (GSIAvailableCheckThink()) {
        case 1:
            gpInitialize(sWork_dwc_main.p->unk1C, sWork_dwc_main.p->unk98, 0x10, 0xb);
            if (DWCi_HandleGPError_dwc_main() != 0) {
                return;
            }
            gpSetCallback(sWork_dwc_main.p->unk1C, 0, DWCi_GPErrorCallback, 0);
            if (DWCi_HandleGPError_dwc_main() != 0) {
                return;
            }
            gpSetCallback(sWork_dwc_main.p->unk1C, 3, DWCi_GPRecvBuddyMessageCallback, 0);
            if (DWCi_HandleGPError_dwc_main() != 0) {
                return;
            }
            gpSetCallback(sWork_dwc_main.p->unk1C, 7, DWCi_GPRecvBuddyAuthCallback, 0);
            if (DWCi_HandleGPError_dwc_main() != 0) {
                return;
            }
            gpSetCallback(sWork_dwc_main.p->unk1C, 1, DWCi_GPRecvBuddyRequestCallback, 0);
            if (DWCi_HandleGPError_dwc_main() != 0) {
                return;
            }
            gpSetCallback(sWork_dwc_main.p->unk1C, 2, DWCi_GPRecvBuddyStatusCallback, 0);
            if (DWCi_HandleGPError_dwc_main() != 0) {
                return;
            }
            DWCi_ChangeState(2);
            if (DWCi_LoginAsync() == 0) {
                DWCi_StopLogin(2, -0x4e84);
            }
            break;
        case 2:
            DWCi_StopLogin(3, -0x4e8e);
            return;
        case 3:
            DWCi_StopLogin(4, -0x4e85);
            return;
        }
        break;
    case 2:
        DWCi_LoginProcess();
        break;
    case 3:
        DWCi_FriendProcess();
        DWCi_MatchProcess(FALSE);
        break;
    case 4:
        DWCi_MatchProcess(TRUE);
        DWCi_FriendProcess();
        break;
    case 5:
        DWCi_TransportProcess();
        DWCi_FriendProcess();
        if (sWork_dwc_main.p->unk364 == 2 || *(volatile u8 *)&sWork_dwc_main.p->unk364 == 3) {
            DWCi_MatchProcess(TRUE);
        } else if (sWork_dwc_main.p->unk0 != 0) {
            DWCi_MatchProcess(FALSE);
        }
        break;
    }
    Tail();
}
#pragma thumb reset
