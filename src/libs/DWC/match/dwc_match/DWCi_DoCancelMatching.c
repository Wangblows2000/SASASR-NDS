#include <nitro/types.h>

#pragma thumb on

u8 *DWCi_GetMatchCnt(void);
void DWCi_FinishCancelMatching(void);
BOOL DWCi_GetFreeConnectionIndex(void);
void NNCancel(u32);
void gt2CloseAllConnectionsHard(u32);
void DWCi_CancelReservation(u32);
BOOL DWCi_HandleMatchCommandError(void);
void DWCi_SendCancelToReservedClient(void);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

void DWCi_DoCancelMatching(void) {
    BOOL flag;
    F32(0x680) = 0;
    flag = FALSE;
    if (F32(0x61c) == 0x16) {
        DWCi_FinishCancelMatching();
        return;
    }
    if (DWCi_GetFreeConnectionIndex()) {
        flag = TRUE;
    }
    F8(0x62a) = 1;
    if (F8(0x14) == 3) {
        if (F32(0x618) != 0) {
            NNCancel(F32(0x618));
            F32(0x618) = 0;
        }
        F8(0x62a) = 1;
        if (flag) {
            gt2CloseAllConnectionsHard(**(u32 **)(DWCi_GetMatchCnt() + 4));
        } else {
            DWCi_CancelReservation(0);
            if (DWCi_HandleMatchCommandError()) {
                return;
            }
        }
        DWCi_FinishCancelMatching();
        return;
    }
    if (F32(0x61c) == 3 || F32(0x61c) == 4 || F32(0x61c) == 5 || F32(0x61c) == 6 || F32(0x61c) == 0xe ||
        F32(0x61c) == 0xf) {
        if (F32(0x67c) != 0) {
            DWCi_CancelReservation(0);
            if (DWCi_HandleMatchCommandError()) {
                return;
            }
        }
        DWCi_SendCancelToReservedClient();
        if (DWCi_HandleMatchCommandError()) {
            return;
        }
    }
    if (F32(0x618) != 0) {
        NNCancel(F32(0x618));
        F32(0x618) = 0;
    }
    if (flag) {
        F8(0x62a) = 1;
        gt2CloseAllConnectionsHard(**(u32 **)(DWCi_GetMatchCnt() + 4));
    }
    DWCi_FinishCancelMatching();
}

#pragma thumb reset
