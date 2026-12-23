#include <nitro/types.h>
#include <w43/font.h>

#pragma thumb on

typedef struct UnkGlyph_020c5014 {
    u8 cellWidth;
    u8 cellHeight;
    u16 cellSize;
    s8 baseline;
    u8 maxWidth;
    u8 bpp;
    u8 flags;
    u8 data[1];
} UnkGlyph_020c5014;

typedef struct UnkCharInfo_020c5014 {
    const W43CharWidths *widths;
    const u8 *image;
} UnkCharInfo_020c5014;

struct UnkCanvas_020c5014;
typedef void (*UnkDrawFn_020c5014)(struct UnkCanvas_020c5014 *cv, const W43Font *f, s32 x, s32 y, u32 color, const UnkCharInfo_020c5014 *ci);

typedef struct UnkOps_020c5014 {
    UnkDrawFn_020c5014 draw;
} UnkOps_020c5014;

typedef struct UnkCanvas_020c5014 {
    u8 pad[0x14];
    const UnkOps_020c5014 *ops;
} UnkCanvas_020c5014;

u16 NNS_G2dFontFindGlyphIndex(const W43Font *f, u16 c);
const W43CharWidths *NNS_G2dFontGetCharWidthsFromIndex(const W43Font *f, u32 idx);

#define GLYPH(f) ((UnkGlyph_020c5014 *)(f)->res->unk8)

s32 NNS_G2dCharCanvasDrawChar(UnkCanvas_020c5014 *cv, const W43Font *f, s32 x, s32 y, u32 color, u16 c) {
    UnkCharInfo_020c5014 ci;
    u32 idx = NNS_G2dFontFindGlyphIndex(f, c);
    if (idx == 0xffff) {
        idx = f->res->altChar;
    }
    ci.widths = NNS_G2dFontGetCharWidthsFromIndex(f, idx);
    ci.image = GLYPH(f)->data + idx * GLYPH(f)->cellSize;
    switch (GLYPH(f)->flags) {
    case 0:
    case 7:
        x += ci.widths->left;
        break;
    case 1:
    case 2:
        x -= GLYPH(f)->cellWidth;
        y += ci.widths->left;
        break;
    case 3:
    case 4:
        x -= ci.widths->left + ci.widths->glyphWidth;
        y -= GLYPH(f)->cellHeight;
        break;
    case 5:
    case 6:
        y -= ci.widths->left + GLYPH(f)->cellHeight;
        break;
    }
    cv->ops->draw(cv, f, x, y, color, &ci);
    return ci.widths->charWidth;
}

#pragma thumb reset
