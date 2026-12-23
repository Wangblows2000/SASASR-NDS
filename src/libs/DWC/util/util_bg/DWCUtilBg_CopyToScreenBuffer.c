#include <nitro/types.h>

#pragma thumb on

extern u8 *sWork_util_bg;
void MIi_CpuCopy16(const void *src, void *dst, u32 size);

void DWCUtilBg_CopyToScreenBuffer(const u16 *src, s32 x, s32 w, s32 h) {
    s32 i;
    u16 *dst = (u16 *)(sWork_util_bg + 4) + x;
    for (i = 0; i < h; i++) {
        MIi_CpuCopy16(src, dst, w * 2);
        src += 0x20;
        dst += 0x20;
    }
}

#pragma thumb reset
