#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

void DWCi_SetError(s32, s32);
BOOL DWCi_IsUpdatingServers(void);
void DWC_Free(u32, u32, u32);
void DWCi_CloseFriendProcess(void);

void DWCi_StopFriendProcess(s32 err, s32 code) {
    if (sWork_dwc_friend.ctx == 0 || err == 0) {
        return;
    }
    DWCi_SetError(err, code);
    if (DWCi_IsUpdatingServers()) {
        if (sWork_dwc_friend.ctx->unk5C) {
            DWC_Free(4, sWork_dwc_friend.ctx->unk5C, 0);
            sWork_dwc_friend.ctx->unk5C = 0;
        }
        ((void (*)(s32, u8, u32))sWork_dwc_friend.ctx->unk2C)(err, sWork_dwc_friend.ctx->unk1D, sWork_dwc_friend.ctx->unk30);
    }
    DWCi_CloseFriendProcess();
}

#pragma thumb reset
