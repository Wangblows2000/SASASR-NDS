#include <nitro/types.h>
#pragma thumb on
typedef struct UnkScr_020c3960 { u16 w; u16 h; u32 unk4; u32 size; u8 data[4]; } UnkScr_020c3960;
void MI_CpuCopy8(const void *src, void *dst, u32 size);
void CopyScreenRectAffine(u8 *dst, const UnkScr_020c3960 *scr, s32 sx, s32 sy, s32 dx, s32 dy, s32 dstW, s32 w, s32 h) {
    s32 i; s32 end; u32 len; u32 srcW; const u8 *src; u8 *dp;
    end = sy + h; srcW = (u32)scr->w >> 3; len = w;
    src = scr->data + (sx + sy * srcW); dp = dst + (dx + dy * dstW);
    for (i = sy; i < end; i++) { MI_CpuCopy8(src, dp, len); src += srcW; dp += (u32)dstW; }
}
#pragma thumb reset
