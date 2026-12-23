#include <nitro/types.h>

#pragma thumb on

void NNS_G2dMapScrToChar256x16Pltt(u16 *dst, s32 w, s32 h, s32 stride, u32 chr, u32 pal) {
    u16 palBits = pal << 12;
    s32 y;
    for (y = 0; y < h; y++) {
        u16 *p = dst;
        s32 x;
        for (x = 0; x < w; x++) {
            *p++ = (u16)(palBits | chr++);
        }
        dst += stride;
    }
}

#pragma thumb reset
