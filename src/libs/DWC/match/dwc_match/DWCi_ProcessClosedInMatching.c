#include <nitro/types.h>

#pragma thumb on

u8 *DWCi_GetMatchCnt(void);
s32 DWC_GetState(void);
void DWCi_StopMatchingWithError(s32, s32);
void NNCancel(u32);
s32 DWCi_NodeInfoList_GetCount(void);
void gt2CloseAllConnectionsHard(u32);
void DWCi_SetMatchStatus(u32);
u64 OS_GetTick(void);
void DWCi_RestartFromCancel(u32);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

BOOL DWCi_ProcessClosedInMatching(s32 a0, s32 a1) {
    if (DWC_GetState() != 4) {
        return FALSE;
    }
    if (F8(0x14) == 2) {
        return TRUE;
    }
    if (a0 != 0) {
        DWCi_StopMatchingWithError(a0, a1 - 80000);
        return TRUE;
    }
    if (F8(0x62a) == 1 || F8(0x629) == 1) {
        return TRUE;
    }
    if (F32(0x618) != 0) {
        NNCancel(F32(0x618));
        F32(0x618) = 0;
    }
    if (DWCi_NodeInfoList_GetCount() > 1) {
        if (F8(0x629) == 0) {
            F8(0x629) = 2;
            gt2CloseAllConnectionsHard(**(u32 **)(DWCi_GetMatchCnt() + 4));
        }
    } else if (F8(0x15) == 3) {
        DWCi_StopMatchingWithError(0x15, -80430);
    } else if (F32(0x61c) == 1) {
        DWCi_SetMatchStatus(0x15);
        u64 v = OS_GetTick();
        u8 *p = DWCi_GetMatchCnt();
        *(u32 *)(p + 0x668) = (u32)v;
        *(u32 *)(p + 0x66c) = (u32)(v >> 32);
    } else {
        DWCi_RestartFromCancel(1);
    }
    return TRUE;
}

#pragma thumb reset
