#include <nitro/types.h>

#pragma thumb on

typedef void (*UnkFn_02097090)(s32, s32, s32, s32, s32, u32);

u8 *DWCi_GetMatchCnt(void);
void DWCi_FinishCancelMatching(void);
void DWCi_InitMatchParam(s32);
s32 DWCi_GetFriendListIndex(u32);
void DWCi_SetHostState(u32);
void DWCi_SetMatchStatus(u32);
s32 DWCi_UpdateServerBrowserAsync(u32);
BOOL DWCi_HandleSBError(s32);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

void DWCi_RestartFromCancel(s32 a0) {
    s32 flag;
    if (a0 == 0) {
        DWCi_FinishCancelMatching();
        return;
    }
    DWCi_InitMatchParam(a0);
    if (F8(0x15) == 2 || F8(0x15) == 3) {
        flag = F32(0x680) == 0;
        ((UnkFn_02097090)F32(0x770))(0, 1, flag, 0, DWCi_GetFriendListIndex(F32(0x680)), F32(0x774));
        return;
    }
    if (F8(0x15) == 0) {
        if (F8(0xd) != 0) {
            flag = F32(0x680) == 0;
            ((UnkFn_02097090)F32(0x770))(0, 1, flag, 0, DWCi_GetFriendListIndex(F32(0x680)), F32(0x774));
        }
        if (a0 == 1) {
            DWCi_SetHostState(0);
            DWCi_SetMatchStatus(0x16);
            if (DWCi_HandleSBError(DWCi_UpdateServerBrowserAsync(F32(0x678)))) {
                return;
            }
        }
    } else if (F8(0x15) == 1) {
        if (F8(0xd) != 0) {
            flag = F32(0x680) == 0;
            ((UnkFn_02097090)F32(0x770))(0, 1, flag, 0, DWCi_GetFriendListIndex(F32(0x680)), F32(0x774));
        }
        if (a0 == 1) {
            DWCi_SetHostState(0);
            F32(0x798) = 0;
            DWCi_SetMatchStatus(0x16);
            if (DWCi_HandleSBError(DWCi_UpdateServerBrowserAsync(F32(0x678)))) {
                return;
            }
        }
    }
}

#pragma thumb reset
