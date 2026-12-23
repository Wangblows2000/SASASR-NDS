#include <nitro/types.h>
#include <w43/font.h>

#pragma thumb on

u16 NNS_G2dFontFindGlyphIndex(const W43Font *f, u16 c);
const W43CharWidths *NNS_G2dFontGetCharWidthsFromIndex(const W43Font *f, u16 idx);

s32 NNSi_G2dFontGetStringWidth(const W43Font *f, s32 hSpace, const void *str, const void **pPos) {
    s32 width = 0;
    const void *p = str;
    u16 c;
    W43GetCharFn get = f->getChar;
    c = get(&p);
    while (c != 0) {
        u16 idx;
        if (c == '\n') {
            break;
        }
        idx = NNS_G2dFontFindGlyphIndex(f, c);
        if (idx == 0xffff) {
            idx = f->res->altChar;
        }
        width += hSpace + NNS_G2dFontGetCharWidthsFromIndex(f, idx)->charWidth;
        c = get(&p);
    }
    if (pPos != 0) {
        *pPos = (c == '\n') ? p : 0;
    }
    if (width > 0) {
        width -= hSpace;
    }
    return width;
}

#pragma thumb reset
