#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 type;
    char str[0x100];
    char str2[0x10c];
} UnkInfo_0208f754;
u8 DWC_GetFriendStatus(u8 *, char *);

void DWCi_CallBuddyFriendCallback(s32 i) {
    UnkInfo_0208f754 info;
    UnkCtx_0212043c *ctx = sWork_dwc_friend.ctx;
    if (ctx->unk44 && ctx->unk0 != 1) {
        ((void (*)(s32, u32))ctx->unk44)(i, ctx->unk48);
    }
    if (sWork_dwc_friend.ctx->unk34) {
        u8 r = DWC_GetFriendStatus(sWork_dwc_friend.ctx->items + i * 12, info.str2);
        ((void (*)(s32, u8, char *, u32))sWork_dwc_friend.ctx->unk34)(i, r, info.str2, sWork_dwc_friend.ctx->unk38);
    }
}

#pragma thumb reset
