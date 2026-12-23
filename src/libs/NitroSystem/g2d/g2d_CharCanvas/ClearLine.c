#include <nitro/types.h>

#pragma thumb on

typedef struct UnkCanvas_020c4d4c {
    u8 *buf;
    s32 w;
    s32 h;
    u8 bpp;
    u8 pad[3];
    s32 pitch;
} UnkCanvas_020c4d4c;

void MIi_CpuClearFast(u32 data, void *dst, u32 size);

void ClearLine(const UnkCanvas_020c4d4c *cv, u32 c) {
    s32 i;
    u8 *dst;
    s32 tile;
    u32 len;
    s32 stride;
    if (cv->bpp == 4) {
        c = c | (c << 4);
        c = c | (c << 8);
        c = c | (c << 16);
    } else {
        c = c | (c << 8);
        c = c | (c << 16);
    }
    tile = (cv->bpp << 6) / 8;
    stride = tile * cv->pitch;
    len = tile * cv->w;
    dst = cv->buf;
    for (i = 0; i < cv->h; i++) {
        MIi_CpuClearFast(c, dst, len);
        dst += stride;
    }
}

#pragma thumb reset
