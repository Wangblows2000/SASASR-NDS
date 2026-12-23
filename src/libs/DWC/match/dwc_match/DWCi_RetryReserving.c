#include <nitro/types.h>

#pragma thumb on

u8 *DWCi_GetMatchCnt(void);
u64 OS_GetTick(void);
void DWCi_ClearNewNodeInfo(void);
void DWCi_SetMatchStatus(u32);
s32 DWCi_UpdateServerBrowserAsync(u32);
BOOL DWCi_HandleSBError(s32);
void DWCi_SendResvCommandToFriend(u32, u32, u32);
BOOL DWCi_HandleMatchCommandError(void);
void DWCi_StopMatchingWithError(s32, s32);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

BOOL DWCi_RetryReserving(u32 a0) {
    u64 v;
    u8 *p;
    F32(0x67c) = 0;
    F8(0x628) = 0;
    v = OS_GetTick();
    p = DWCi_GetMatchCnt();
    *(u32 *)(p + 0x648) = (u32)v;
    *(u32 *)(p + 0x64c) = (u32)(v >> 32);
    DWCi_ClearNewNodeInfo();
    if (F32(0x798) != 0) {
        DWCi_SetMatchStatus(0xc);
        if (DWCi_HandleSBError(DWCi_UpdateServerBrowserAsync(0))) {
            return FALSE;
        }
    } else if (F8(0x15) == 0) {
        DWCi_SetMatchStatus(2);
        if (a0 != 0) {
            F32(0x5e4) = 1;
            v = OS_GetTick();
            p = DWCi_GetMatchCnt();
            *(u32 *)(p + 0x5e8) = (u32)v;
            *(u32 *)(p + 0x5ec) = (u32)(v >> 32);
        } else if (DWCi_HandleSBError(DWCi_UpdateServerBrowserAsync(0))) {
            return FALSE;
        }
    } else if (F8(0x15) == 1) {
        DWCi_SendResvCommandToFriend(1, 0, a0);
        if (DWCi_HandleMatchCommandError()) {
            return FALSE;
        }
    } else if (F8(0x15) == 3) {
        DWCi_StopMatchingWithError(6, -80410);
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
