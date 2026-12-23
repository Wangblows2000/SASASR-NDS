#include <nitro/types.h>

#pragma thumb on

void NNS_G2dMapScrToChar256x16Pltt(u16 *dst, s32 w, s32 h, s32 stride, u32 chr, u32 pal);

void NNS_G2dMapScrToCharText(u16 *scr, s32 w, s32 h, s32 x, s32 y, s32 scrW, u32 chr, u32 pal) {
    if (scrW <= 32) {
        NNS_G2dMapScrToChar256x16Pltt(scr + (x + scrW * y), w, h, scrW, chr, pal);
    } else {
        s32 xEnd = x + w;
        s32 yEnd = y + h;
        u32 palBits = (pal << 28) >> 16;
        for (; y < yEnd; y++) {
            s32 i;
            u16 *row = scr + (y >= 32 ? y + 32 : y) * 32;
            for (i = x; i < xEnd; i++) {
                s32 tx = i;
                if (i >= 32) {
                    tx = i + 0x3e0;
                }
                row[tx] = palBits | chr++;
            }
        }
    }
}

#pragma thumb reset
