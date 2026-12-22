// flags: -O2,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>

typedef struct {
    u32 *dst;
    u8 *src;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 pitch;
    s32 bpp;
    u32 dstBpp;
    s32 colorOff;
} UnkGlyph_020c4ab0;

typedef struct {
    u8 *base;
    u32 cw;
    u32 ch;
    u32 pad;
    s32 stride;
} UnkCanvasHead_020c4ab0;

typedef struct {
    u8 *base;
    u32 cw;
    u32 ch;
    u8 bpp;
    u8 padd[3];
    s32 stride;
} UnkCanvas_020c4ab0;

typedef struct {
    u8 w;
    u8 h;
    u8 pad2[4];
    u8 bpp;
} UnkInfo_020c4ab0;

typedef struct {
    u8 pad0[8];
    UnkInfo_020c4ab0 *info;
} UnkFontRes_020c4ab0;

typedef struct {
    UnkFontRes_020c4ab0 *res;
} UnkFont_020c4ab0;

typedef struct {
    u8 f0;
    u8 w;
} UnkWidth_020c4ab0;

typedef struct {
    UnkWidth_020c4ab0 *width;
    u8 *src;
} UnkGlyphSrc_020c4ab0;

#pragma opt_propagation off
void func_020c4900(const UnkGlyph_020c4ab0 *p);

#pragma thumb on
void func_020c4ab0(const UnkCanvas_020c4ab0 *cv, const UnkFont_020c4ab0 *f, s32 x, s32 y, s32 color, const UnkGlyphSrc_020c4ab0 *g)
{
    s32 yEnd;
    u32 cy0;
    UnkGlyph_020c4ab0 ctx;
    s32 nx;
    u32 cx1;
    s32 skip;
    u8 *base;
    u32 cy1;
    s32 w;
    s32 xEnd;
    u32 cw;
    s32 y1;
    s32 h;
    s32 px;
    s32 x1;
    u32 ch;
    s32 charSize;
    u8 *dst;
    s32 ny;
    u32 cx0;

    charSize = (cv->bpp * 64) / 8;
    cw = cv->cw;
    ch = cv->ch;
    base = cv->base;
    w = g->width->w;
    h = f->res->info->h;
    if (w == 0) {
        return;
    }
    x1 = x + w;
    if (x1 < 0) {
        return;
    }
    y1 = y + h;
    if (y1 < 0) {
        return;
    }
    cx0 = x <= 0 ? 0 : (u32)x >> 3;
    cy0 = y <= 0 ? 0 : (u32)y >> 3;
    cx1 = (u32)(x1 + 7) >> 3;
    if (cx1 >= cw) {
        cx1 = cw;
    }
    cy1 = (u32)(y1 + 7) >> 3;
    if (cy1 >= ch) {
        cy1 = ch;
    }
    nx = cx1 - cx0;
    ny = cy1 - cy0;
    if (nx < 0 || ny < 0) {
        return;
    }
    dst = base + charSize * (cx0 + cv->stride * cy0);
    skip = (cv->stride - nx) * charSize;
    if (x >= 0) {
        x &= 7;
    }
    if (y >= 0) {
        y &= 7;
    }
    xEnd = x - nx * 8;
    yEnd = y - ny * 8;
    ctx.src = g->src;
    ctx.w = w;
    ctx.h = h;
    ctx.colorOff = color - 1;
    ctx.bpp = f->res->info->bpp;
    ctx.dstBpp = cv->bpp;
    ctx.pitch = ctx.bpp * f->res->info->w;
    if (y > yEnd) {
        do {
            ctx.y = y;
            px = x;
            if (px > xEnd) {
                do {
                    ctx.dst = (u32 *)dst;
                    ctx.x = px;
                    func_020c4900(&ctx);
                    px -= 8;
                    dst += charSize;
                } while (px > xEnd);
            }
            dst += skip;
            y -= 8;
        } while (y > yEnd);
    }
}
#pragma thumb reset
