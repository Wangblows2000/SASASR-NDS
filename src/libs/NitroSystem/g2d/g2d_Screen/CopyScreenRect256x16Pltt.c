#include <nitro/types.h>

#pragma thumb on

typedef struct UnkScr_020c39ac {
    u16 w;
    u16 h;
    u32 unk4;
    u32 size;
    u16 data[2];
} UnkScr_020c39ac;

void MIi_CpuCopy16(const void *src, void *dst, u32 size);

void CopyScreenRect256x16Pltt(u16 *dst, const UnkScr_020c39ac *scr, s32 sx, s32 sy, s32 dx, s32 dy, s32 dstW, s32 w, s32 h) {
    s32 i;
    s32 end;
    u32 len;
    u32 srcW;
    const u16 *src;
    u16 *dp;
    end = sy + h;
    srcW = (u32)scr->w >> 3;
    len = w * 2;
    src = scr->data + (sx + sy * srcW);
    dp = dst + (dx + dy * dstW);
    for (i = sy; i < end; i++) {
        MIi_CpuCopy16(src, dp, len);
        src += srcW;
        dp += dstW;
    }
}

#pragma thumb reset
