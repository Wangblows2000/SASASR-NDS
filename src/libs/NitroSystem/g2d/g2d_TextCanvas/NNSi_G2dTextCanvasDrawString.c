#include <nitro/types.h>
#include <w43/font.h>

#pragma thumb on

typedef struct UnkDir_020c5490 {
    s8 x;
    s8 y;
    u16 pad;
} UnkDir_020c5490;

typedef struct UnkTextCanvas_020c5490 {
    const void *canvas;
    const W43Font *font;
    s32 hSpace;
} UnkTextCanvas_020c5490;

s32 NNS_G2dCharCanvasDrawChar(const void *cv, const W43Font *f, s32 x, s32 y, u32 color, u16 c);

void NNSi_G2dTextCanvasDrawString(const UnkTextCanvas_020c5490 *tc, s32 x, s32 y, u32 color, const void *str, const void **pPos, UnkDir_020c5490 dir) {
    const void *p;
    s32 hSpace;
    W43GetCharFn get;
    s32 dx;
    s32 dy;
    const W43Font *font;
    u16 c;
    dy = dir.y;
    font = tc->font;
    hSpace = tc->hSpace;
    p = str;
    get = font->getChar;
    c = get(&p);
    if (c != 0) {
        dx = dir.x;
        do {
            s32 w;
            if (c == '\n') {
                break;
            }
            w = NNS_G2dCharCanvasDrawChar(tc->canvas, font, x, y, color, c) + hSpace;
            x += w * dx;
            y += w * dy;
            c = get(&p);
        } while (c != 0);
    }
    if (pPos != 0) {
        *pPos = (c == '\n') ? p : 0;
    }
}

#pragma thumb reset
