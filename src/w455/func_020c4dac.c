#include <nitro/types.h>

typedef struct {
    u8 *base;
    u32 w;
    u32 h;
    u8 bpp;
    u8 pad[3];
    s32 stride;
} UnkCanvas_020c4dac;

void func_020c4834(void *buf, s32 x, s32 y, s32 w, s32 h, u32 value, s32 bpp);

static inline void Set(u32 *o, s32 v) {
    *o = v;
}
#pragma thumb on
void func_020c4dac(const UnkCanvas_020c4dac *canvas, u32 color, s32 x, s32 y, s32 w, s32 h)
{
    s32 cy;
    s32 th;
    s32 right;
    s32 bottom;
    s32 cx1;
    s32 cy1;
    u8 *row;
    s32 cx0;
    s32 charSize;
    s32 lineSize;
    u8 bpp;
    s32 ty0;
    s32 cx;
    u8 *p;
    s32 tx0;
    s32 tx1;

    right = x + w;
    bottom = y + h;
    bpp = canvas->bpp;
    if (bpp == 4) {
        color = color | (color << 4);
        color = color | (color << 8);
        color = color | (color << 16);
    } else {
        color = color | (color << 8);
        color = color | (color << 16);
    }
    cx0 = x & ~7;
    cy = y & ~7;
    cx1 = (right + 7) & ~7;
    cy1 = (bottom + 7) & ~7;
    charSize = bpp * 64 / 8;
    lineSize = canvas->stride * charSize;
    row = canvas->base + charSize * (cx0 / 8 + (cy / 8) * canvas->stride);

    for (; cy < cy1; row += lineSize, cy += 8) {
        ty0 = cy < y ? y - cy : 0;
        th = ((bottom - cy > 8) ? 8 : bottom - cy) - ty0;
        for (cx = cx0, p = row; cx < cx1; cx += 8, p += charSize) {
            tx0 = (cx < x) ? x - cx : 0;
            tx1 = right - cx;
            if (tx1 > 8) {
                tx1 = 8;
            }
            func_020c4834(p, tx0, ty0, tx1 - tx0, th, color, bpp);
        }
    }
}
#pragma thumb reset
