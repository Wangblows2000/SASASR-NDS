#include <nitro/types.h>

#pragma thumb on

typedef BOOL (*UnkFn_02095f2c)(u32, u32);

u8 *DWCi_GetMatchCnt(void);
BOOL DWCi_IsMatchLocked(void);
BOOL gpIsBuddy(u32, u32);
s32 DWCi_GetFriendListIndex(u32);
BOOL DWCi_IsProfileIdInMatchFriends(u32);
s32 DWCi_GetNumConnectionHost(void);
BOOL DWC_GetSuspendMatch(void);
BOOL DWCi_NodeInfoList_GetByProfileId(u32);
s32 DWCi_GetHostState(void);
void DWCi_ChangeToServer(u32);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F16(o) (*(u16 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

s32 DWCi_CheckResvCommandFromNewClient(u32 a0, u32 a1, u32 a2, s32 a3, s32 a4, u32 a5, u32 a6, s32 a7) {
    s32 ret;
    if (DWCi_IsMatchLocked()) {
        F8(0x7b4) = 0x13;
        return 3;
    }
    if (a7 != 0) {
        F8(0x7b4) = 0x18;
        return 3;
    }
    if (a4 == 0) {
        if ((a3 == 0 && F8(0x15) != 0) || (a3 == 1 && F8(0x15) != 1) || (a3 == 3 && F8(0x15) != 2)) {
            F8(0x7b4) = 0x12;
            return 3;
        }
        if (F8(0x15) == 1) {
            if (!gpIsBuddy(*(u32 *)DWCi_GetMatchCnt(), a0) || DWCi_GetFriendListIndex(a0) == -1) {
                return 0xff;
            }
            if (!DWCi_IsProfileIdInMatchFriends(a0)) {
                F8(0x7b4) = 0x15;
                return 3;
            }
        } else if (F8(0x15) == 2) {
            if (!gpIsBuddy(*(u32 *)DWCi_GetMatchCnt(), a0) || DWCi_GetFriendListIndex(a0) == -1) {
                return 0xff;
            }
        }
    }
    {
        u8 *w = DWCi_GetMatchCnt();
        if (w[0x17] + 1 == DWCi_GetNumConnectionHost()) {
            ret = 3;
            F8(0x7b4) = 0x10;
        } else if (F32(0x61c) == 0x16) {
            ret = 4;
        } else if (DWC_GetSuspendMatch() || F32(0x48) != 0) {
            ret = 3;
            F8(0x7b4) = 0x11;
        } else if (a5 != F32(0x7b0)) {
            ret = 3;
            F8(0x7b4) = 0x12;
        } else if (DWCi_NodeInfoList_GetByProfileId(a0)) {
            ret = 0xff;
        } else if (!((F32(0x61c) == 0xd || F32(0x61c) == 2 || F32(0x61c) == 3) &&
                     (F32(0x5d8) != 0 || F16(0x5d4) != 0) && (a1 != 0 || a2 != 0))) {
            if (F32(0x61c) == 0xe && a0 == F32(0x5dc)) {
                ret = 0xff;
            } else {
                ret = 4;
            }
        } else {
            if (F8(0x14) != 2 && F32(0x67c) != 0) {
                if (a0 == F32(0x67c)) {
                    if ((s32)F32(0x678) < (s32)a0) {
                        ret = 2;
                    } else {
                        ret = 0xff;
                    }
                    goto done;
                } else {
                    ret = 3;
                    F8(0x7b4) = 0x17;
                    goto done;
                }
            }
            ret = 2;
        }
    }
done:
    if (ret == 2) {
        if (F32(0x7b8) != 0) {
            if (!((UnkFn_02095f2c)F32(0x7b8))(a6, F32(0x7c0))) {
                F8(0x7b4) = 0x16;
                return 3;
            }
        }
        if (DWCi_GetHostState() == 0) {
            DWCi_ChangeToServer(1);
        }
    }
    return ret;
}

#pragma thumb reset
