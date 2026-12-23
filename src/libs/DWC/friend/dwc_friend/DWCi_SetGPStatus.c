#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

BOOL DWCi_CheckLogin(void);
s32 gpSetStatusA(u32, u32, u8 *, u8 *);

s32 DWCi_SetGPStatus(u32 a0, u8 *a1, u8 *a2) {
    if (sWork_dwc_friend.ctx == 0 || !DWCi_CheckLogin()) {
        return 0;
    }
    if (a0 == 0xffffffff) {
        a0 = *(u32 *)(*(u8 **)sWork_dwc_friend.ctx->unk4 + 0x23c);
    }
    if (a1 == 0) {
        a1 = *(u8 **)sWork_dwc_friend.ctx->unk4 + 0x3b8;
    }
    if (a2 == 0) {
        a2 = *(u8 **)sWork_dwc_friend.ctx->unk4 + 0x4b8;
    }
    return gpSetStatusA(sWork_dwc_friend.ctx->unk4, a0, a1, a2);
}

#pragma thumb reset
