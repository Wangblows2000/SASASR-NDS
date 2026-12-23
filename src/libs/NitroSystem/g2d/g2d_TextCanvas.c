#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_TextCanvas.h"
#include "libs/NitroSystem/g2d/g2d_CharCanvas.h"
#include "libs/NitroSystem/g2d/g2d_Font.h"
#include "libs/NitroSystem/g2d/types.h"

#pragma thumb on

void NNSi_G2dTextCanvasDrawString(const NNSG2dTextCanvas *tc, s32 x, s32 y, u32 color, const void *str, const void **pPos, UnkDir_020c5490 dir) {
    const void *p;
    s32 hSpace;
    W43GetCharFn get;
    s32 dx;
    s32 dy;
    const NNSG2dFont *font;
    u16 c;
    dy = dir.y;
    font = tc->pFont;
    hSpace = tc->hSpace;
    p = str;
    get = font->cbCharSpliter;
    c = get(&p);
    if (c != 0) {
        dx = dir.x;
        do {
            s32 w;
            if (c == '\n') {
                break;
            }
            w = NNS_G2dCharCanvasDrawChar((UnkCanvas_020c5014 *)tc->pCanvas, (const W43Font *)font, x, y, color, c) + hSpace;
            x += w * dx;
            y += w * dy;
            c = get(&p);
        } while (c != 0);
    }
    if (pPos != 0) {
        *pPos = (c == '\n') ? p : 0;
    }
}

void NNSi_G2dTextCanvasDrawTextAlign(const NNSG2dTextCanvas *tc, s32 x, s32 y, s32 width, u32 color, u32 flags, const void *str, NNSiG2dTextDirection dir)
{
    const void *pos;
    s32 lineDx;
    s32 lineDy;
    s32 lineFeed;
    s32 line;

    lineFeed = tc->vSpace + tc->pFont->pRes->linefeed;
    pos = str;
    lineDx = lineFeed * -dir.y;
    lineDy = lineFeed * dir.x;
    line = 0;

    while (pos != NULL) {
        s32 px = x + line * lineDx;
        s32 py = y + line * lineDy;
        s32 off;
        if (flags & 0x800) {
            off = width - NNSi_G2dFontGetStringWidth(tc->pFont, tc->hSpace, pos, NULL);
            px += off * dir.x;
            py += off * dir.y;
        } else if (flags & 0x400) {
            off = (width + 1) / 2 - (NNSi_G2dFontGetStringWidth(tc->pFont, tc->hSpace, pos, NULL) + 1) / 2;
            px += off * dir.x;
            py += off * dir.y;
        }
        ((void (*)(const NNSG2dTextCanvas *, s32, s32, u32, const void *, const void **, NNSiG2dTextDirection))NNSi_G2dTextCanvasDrawString)(tc, px, py, color, pos, &pos, dir);
        line++;
    }
}

static inline NNSG2dTextRect Meas(const NNSG2dTextCanvas *tc, const void *str) {
    NNSG2dTextRect rect = NNSi_G2dFontGetTextRect(tc->pFont, tc->hSpace, tc->vSpace, str);
    return rect;
}

void NNSi_G2dTextCanvasDrawText(const NNSG2dTextCanvas *tc, s32 x, s32 y, u32 color, u32 flags, const void *str, NNSiG2dTextDirection dir) {
    NNSG2dTextRect r2;
    s32 off;
    r2 = Meas(tc, str);
    if (flags & 0x10) {
        off = -(r2.width + 1) / 2;
        x += off * dir.x;
        y += off * dir.y;
    } else if (flags & 0x20) {
        off = -r2.width;
        x += off * dir.x;
        y += off * dir.y;
    }
    if (flags & 0x2) {
        off = -(r2.height + 1) / 2;
        x += off * -dir.y;
        y += off * dir.x;
    } else if (flags & 0x4) {
        off = -r2.height;
        x += off * -dir.y;
        y += off * dir.x;
    }
    NNSi_G2dTextCanvasDrawTextAlign(tc, x, y, r2.width, color, flags, str, dir);
}

void NNSi_G2dTextCanvasDrawTextRect(const NNSG2dTextCanvas *tc, s32 x, s32 y, u32 color, s32 areaH, u32 p5, u32 flags, const void *str, NNSiG2dTextDirection dir) {
    s32 off;
    s32 h;
    if (flags & 0x100) {
        h = NNSi_G2dFontGetTextHeight(tc->pFont, tc->vSpace, str);
        off = areaH - h;
        x += off * -dir.y;
        y += off * dir.x;
    } else if (flags & 0x80) {
        h = NNSi_G2dFontGetTextHeight(tc->pFont, tc->vSpace, str);
        off = (areaH + 1) / 2 - (h + 1) / 2;
        x += off * -dir.y;
        y += off * dir.x;
    }
    NNSi_G2dTextCanvasDrawTextAlign(tc, x, y, color, p5, flags, str, dir);
}

#pragma thumb reset

