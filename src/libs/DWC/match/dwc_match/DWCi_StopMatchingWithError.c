#include <nitro/types.h>

#pragma thumb on

typedef void (*UnkCb_02093f80)(s32, s32, s32, s32, s32, u32);

typedef struct {
    u8 pad[0x14];
    u8 unk14;
    u8 pad15[0x680 - 0x15];
    void *unk680;
    u8 pad684[0x770 - 0x684];
    UnkCb_02093f80 cb;
    u32 cbArg;
} UnkStruct_020996c0;

UnkStruct_020996c0 *DWCi_GetMatchCnt(void);
void DWCi_CloseAllConnections(void);
void DWCi_SetError(s32 a, s32 b);
void DWCi_SetMatchGPStatus(s32 a);
s32 DWCi_GetFriendListIndex(void *p);
void DWCi_CloseMatching(void);

void DWCi_StopMatchingWithError(s32 a, s32 b) {
    s32 flag;
    UnkStruct_020996c0 *ctx;
    BOOL two;
    s32 r;
    if (DWCi_GetMatchCnt() == NULL || a == 0) {
        return;
    }
    DWCi_CloseAllConnections();
    DWCi_SetError(a, b);
    flag = 1;
    DWCi_SetMatchGPStatus(1);
    if (DWCi_GetMatchCnt()->unk680 != NULL) {
        flag = 0;
    }
    ctx = DWCi_GetMatchCnt();
    two = DWCi_GetMatchCnt()->unk14 == 2;
    r = DWCi_GetFriendListIndex(DWCi_GetMatchCnt()->unk680);
    ctx->cb(a, 0, flag, two, r, DWCi_GetMatchCnt()->cbArg);
    DWCi_CloseMatching();
}

#pragma thumb reset
