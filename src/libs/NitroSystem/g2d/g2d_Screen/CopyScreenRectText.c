#include <nitro/types.h>

typedef struct {
    u16 w;
    u16 h;
    u8 pad4[8];
    u16 data[1];
} UnkScr_020c3788;

static inline s32 ScrIdx_020c3788(s32 x, s32 y, s32 w, s32 h)
{
    s32 hb = h / 32;
    s32 bx = x / 32;
    s32 by = y / 32;
    s32 ox = x % 32;
    s32 oy = y % 32;
    s32 bw = (bx == w / 32) ? w % 32 : 32;
    s32 bh = (by == hb) ? h % 32 : 32;
    return 32 * w * by + 32 * bh * bx + bw * oy + ox;
}

#pragma thumb on
void CopyScreenRectText(u16 *dst, const UnkScr_020c3788 *src, s32 sx, s32 sy, s32 dx, s32 dy, s32 dw, s32 dh, s32 w, s32 h)
{
    s32 xEnd = sx + w;
    s32 yEnd = sy + h;
    s32 sw = src->w / 8;
    s32 sh = src->h / 8;
    const u16 *data = src->data;
    s32 x, y, ddx, ddy;

    for (y = sy, ddy = dy; y < yEnd; y++, ddy++) {
        for (x = sx, ddx = dx; x < xEnd; x++, ddx++) {
            const u16 *sp = data + ScrIdx_020c3788(x, y, sw, sh);

            dst[ScrIdx_020c3788(ddx, ddy, dw, dh)] = *sp;
        }
    }
}
#pragma thumb reset
