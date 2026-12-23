#include <nitro/types.h>

#pragma thumb on

u8 *DWCi_GetMatchCnt(void);
void ServerBrowserClear(u32);
void DWCi_SetMatchStatus(u32);
void DWCi_SendResvCommandToFriend(u32, u32, u32);
BOOL DWCi_HandleMatchCommandError(void);
BOOL gpIsBuddy(u32, u32);
void DWCi_SendResvCommand(u32, u32);
s32 DWCi_UpdateServerBrowserAsync(u32);
BOOL DWCi_HandleSBError(s32);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

BOOL DWCi_StartMatching(void) {
    BOOL ret;
    if (F32(0x5e0) != 0) {
        ServerBrowserClear(F32(0x5e0));
    }
    if (F32(0x798) != 0) {
        DWCi_SetMatchStatus(0xc);
    } else if (F8(0x15) == 0) {
        DWCi_SetMatchStatus(2);
    } else if (F8(0x15) == 1) {
        DWCi_SetMatchStatus(3);
        DWCi_SendResvCommandToFriend(0, 1, 0);
        if (DWCi_HandleMatchCommandError()) {
            ret = FALSE;
        } else {
            ret = TRUE;
        }
        return ret;
    } else if (F8(0x15) == 2) {
        DWCi_SetMatchStatus(0xd);
        F8(0xd) = 1;
        return TRUE;
    } else if (F8(0x15) == 3) {
        if (gpIsBuddy(F32(0), F32(0x554))) {
            DWCi_SetMatchStatus(3);
            DWCi_SendResvCommand(F32(0x554), 0);
            if (DWCi_HandleMatchCommandError()) {
                return FALSE;
            }
        }
        return TRUE;
    }
    F32(0x67c) = 0;
    ret = FALSE;
    if (!DWCi_HandleSBError(DWCi_UpdateServerBrowserAsync(F32(0x67c)))) {
        ret = TRUE;
    }
    return ret;
}

#pragma thumb reset
