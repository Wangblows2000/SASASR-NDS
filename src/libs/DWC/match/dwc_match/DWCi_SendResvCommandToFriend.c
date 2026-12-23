#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 data[12];
} UnkEnt_02096444;

typedef struct {
    u32 unk0;
    s32 unk4;
    u8 pad8[0x20c];
} UnkInfo_02096444;

u8 *DWCi_GetMatchCnt(void);
u32 DWCi_GetUserData(void);
s32 DWC_GetGsProfileId(u32, UnkEnt_02096444 *);
BOOL DWCi_Acc_IsValidFriendData(UnkEnt_02096444 *);
BOOL DWCi_NodeInfoList_GetByProfileId(s32);
u32 gpGetBuddyIndex(u32, s32, u32 *);
u32 gpGetBuddyStatus(u32, u32, UnkInfo_02096444 *);
BOOL DWCi_IsBuddyStatusLocked(UnkInfo_02096444 *);
void DWCi_ClearNewNodeInfo(void);
s32 DWCi_SendResvCommand(s32, s32);
u64 OS_GetTick(void);

#define F64(o) (*(u64 *)(DWCi_GetMatchCnt() + (o)))
#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define S32(o) (*(s32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

s32 DWCi_SendResvCommandToFriend(s32 a0, s32 a1, s32 a2) {
    UnkInfo_02096444 info;
    u32 idx;
    BOOL found = FALSE;
    s32 h;
    s32 i;
    u32 err;
    u64 t;

    if (a1 == 0) {
        F8(0x621)++;
        F8(0x621) = F8(0x621) % S32(0x6d4);
    }
    F8(0x14) = 3;
    for (i = 0; i < S32(0x6d4);) {
        h = DWC_GetGsProfileId(DWCi_GetUserData(),
                          &((UnkEnt_02096444 *)F32(0x68c))[(DWCi_GetMatchCnt() + 0x694)[F8(0x621)]]);
        if (h != 0 && h != -1) {
            if (DWCi_Acc_IsValidFriendData(&((UnkEnt_02096444 *)F32(0x68c))[(DWCi_GetMatchCnt() + 0x694)[F8(0x621)]]) &&
                !DWCi_NodeInfoList_GetByProfileId(h)) {
                err = gpGetBuddyIndex(*(u32 *)DWCi_GetMatchCnt(), h, &idx);
                err |= gpGetBuddyStatus(*(u32 *)DWCi_GetMatchCnt(), idx, &info);
                if (!DWCi_IsBuddyStatusLocked(&info) && err == 0 && info.unk4 == 4) {
                    found = TRUE;
                    break;
                }
            }
        }
        i++;
        F8(0x621) = (i + F8(0x621)) % S32(0x6d4);
    }
    if (found) {
        if (h == a2) {
            a0 = 1;
        }
        DWCi_ClearNewNodeInfo();
        F8(0x56a) = 0xff;
        F32(0x554) = h;
        return DWCi_SendResvCommand(h, a0);
    }
    F32(0x644) = 3000;
    t = OS_GetTick();
    F64(0x648) = t;
    F32(0x638) = 0;
    return 0;
}

#pragma thumb reset
