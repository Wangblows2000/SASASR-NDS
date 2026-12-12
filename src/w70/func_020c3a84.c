#include <nitro/types.h>

typedef struct {
    u16 w;
    u16 h;
    u16 unk4;
    u16 mode;
} UnkSrc_020c3a84;

void func_020c3788(void *dst, const UnkSrc_020c3a84 *src, s32 sx, s32 sy, s32 dx, s32 dy, s32 dw, s32 dh, s32 w, s32 h);
void func_020c3960(void *dst, const UnkSrc_020c3a84 *src, s32 sx, s32 sy, s32 dx, s32 dy, s32 dw, s32 w, s32 h);
void func_020c39ac(void *dst, const UnkSrc_020c3a84 *src, s32 sx, s32 sy, s32 dx, s32 dy, s32 dw, s32 w, s32 h);

#pragma thumb on
void func_020c3a84(void *dst, const UnkSrc_020c3a84 *src, s32 sx, s32 sy, s32 dx, s32 dy, s32 dw, s32 dh, s32 w, s32 h)
{
    if (dx < 0) {
        s32 d = -dx;
        sx += d;
        w -= d;
        dx = 0;
    }
    if (dy < 0) {
        s32 d = -dy;
        sy += d;
        h -= d;
        dy = 0;
    }
    if (dx + w > dw) {
        w -= dx + w - dw;
    }
    if (dy + h > dh) {
        h -= dy + h - dh;
    }
    if (sx < 0) {
        s32 d = -sx;
        dx += d;
        w -= d;
        sx = 0;
    }
    if (sy < 0) {
        s32 d = -sy;
        dy += d;
        h -= d;
        sy = 0;
    }
    if (sx + w > (s32)((u32)src->w >> 3)) {
        w -= sx + w - (s32)((u32)src->w >> 3);
    }
    if (sy + h > (s32)((u32)src->h >> 3)) {
        h -= sy + h - (s32)((u32)src->h >> 3);
    }
    if (w > 0 && h > 0) {
        switch (src->mode) {
        case 0:
            func_020c3788(dst, src, sx, sy, dx, dy, dw, dh, w, h);
            break;
        case 1:
            func_020c3960(dst, src, sx, sy, dx, dy, dw, w, h);
            break;
        case 2:
            func_020c39ac(dst, src, sx, sy, dx, dy, dw, w, h);
            break;
        }
    }
}
#pragma thumb reset
