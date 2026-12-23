#ifndef LIBS_NITROSYSTEM_G2D_G2D_CHARCANVAS_H
#define LIBS_NITROSYSTEM_G2D_G2D_CHARCANVAS_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSystem/g2d/types.h"

typedef struct GXOamAttr GXOamAttr;
typedef struct LetterCharParam LetterCharParam;
typedef struct NNSG2dCharCanvas NNSG2dCharCanvas;
typedef struct NNSG2dCharWidths NNSG2dCharWidths;
typedef struct NNSG2dFont NNSG2dFont;
typedef struct NNSG2dFontCodeMap NNSG2dFontCodeMap;
typedef struct NNSG2dFontGlyph NNSG2dFontGlyph;
typedef struct NNSG2dFontWidth NNSG2dFontWidth;
typedef struct NNSG2dGlyph NNSG2dGlyph;
typedef struct NNSiG2dCharCanvasVTable NNSiG2dCharCanvasVTable;
typedef struct UnkCanvas_020c4ab0 UnkCanvas_020c4ab0;
typedef struct UnkCanvas_020c4bdc UnkCanvas_020c4bdc;
typedef struct UnkCanvas_020c5014 UnkCanvas_020c5014;
typedef struct UnkFontRes_020c4ab0 UnkFontRes_020c4ab0;
typedef struct UnkFontRes_020c4bdc UnkFontRes_020c4bdc;
typedef struct UnkFont_020c4ab0 UnkFont_020c4ab0;
typedef struct UnkFont_020c4bdc UnkFont_020c4bdc;
typedef struct W43Font W43Font;
typedef struct W43FontRes W43FontRes;

struct NNSG2dCharCanvas {
    /* 000 */ u8 *charBase;  /* VRAM or main memory */
    /* 004 */ int areaWidth;  /* characters */
    /* 008 */ int areaHeight;
    /* 00c */ u8 dstBpp;  /* 4 or 8 */
    /* 00d */ u8 reserved[3];
    /* 010 */ u32 param;  /* BG: characters per line; OBJ1D: bits 0-7 log2 width and 8-15 log2 height of the largest OBJ */
    /* 014 */ const NNSiG2dCharCanvasVTable *vtable;
};

struct LetterCharParam {
    /* 000 */ u32 *dst;  /* one 8x8 character */
    /* 004 */ const u8 *src;  /* glyph bits */
    /* 008 */ int x;  /* glyph position relative to this character, may be negative */
    /* 00c */ int y;
    /* 010 */ int width;
    /* 014 */ int height;
    /* 018 */ int srcPitch;  /* bits per glyph line */
    /* 01c */ int srcBpp;
    /* 020 */ u32 dstBpp;
    /* 024 */ int colorOffset;  /* color - 1; a glyph value v > 0 writes v + colorOffset */
};

struct NNSG2dFontGlyph {
    /* 000 */ u8 cellWidth;
    /* 001 */ u8 cellHeight;
    /* 002 */ u16 cellSize;  /* bytes per glyph */
    /* 004 */ s8 baselinePos;  /* not read here */
    /* 005 */ u8 maxCharWidth;  /* not read here */
    /* 006 */ u8 bpp;
    /* 007 */ u8 flags;  /* 0..7: rotation in bits 1-2 and bit 0 for vertical text; 0,7 to the right, 1,2 down, 3,4 to the left, 5,6 up; set to 0 for version 0100 */
    /* 008 */ u8 glyphTable[1];  /* bit stream, high bits first, value 0 transparent */
};

struct NNSG2dGlyph {
    /* 000 */ const NNSG2dCharWidths *pWidths;
    /* 004 */ const u8 *image;
};

struct NNSiG2dCharCanvasVTable {
    /* 000 */ void (*pDrawGlyph)(const struct NNSG2dCharCanvas *cc, const NNSG2dFont *font, int x, int y, int cl, const NNSG2dGlyph *glyph);
    /* 004 */ void (*pClear)(const struct NNSG2dCharCanvas *cc, int cl);
    /* 008 */ void (*pClearArea)(const struct NNSG2dCharCanvas *cc, int cl, int x, int y, int w, int h);
};

struct UnkCanvas_020c4bdc {
    u8 *buf;
    s32 w;
    s32 h;
    u8 bpp;
    u8 pad[3];
    union { struct { u32 sw : 8; u32 sh : 8; } b; u32 word; } u;
};

struct UnkFontRes_020c4bdc {
    u8 pad0[8];
    NNSG2dFontGlyph *info;
};

struct UnkFont_020c4bdc {
    UnkFontRes_020c4bdc *res;
};

struct UnkCanvas_020c4ab0 {
    u8 *base;
    u32 cw;
    u32 ch;
    u8 bpp;
    u8 padd[3];
    s32 stride;
};

struct UnkFontRes_020c4ab0 {
    u8 pad0[8];
    NNSG2dFontGlyph *info;
};

struct UnkFont_020c4ab0 {
    UnkFontRes_020c4ab0 *res;
};

struct W43FontRes {
    u8 unk0;
    s8 lineFeed;
    u16 altChar;
    NNSG2dCharWidths defWidth;
    u8 pad7;
    u32 unk8;
    NNSG2dFontWidth *cwdh;
    NNSG2dFontCodeMap *cmap;
};

struct W43Font {
    W43FontRes *res;
    W43GetCharFn getChar;
};

struct UnkCanvas_020c5014 {
    u8 pad[0x14];
    const NNSiG2dCharCanvasVTable *ops;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kVTableBG_g2d_CharCanvas[];
extern u8 kVTableOBJ1D_g2d_CharCanvas[];
extern const u8 objs_g2d_CharCanvas[4][8];
extern void *shape_g2d_CharCanvas[][4];

u32 GetCharIndex1D(u32 x, u32 y, s32 w, s32 h, s32 sw, s32 sh);
void *OBJSizeToShape(u8 *p);
void ClearChar(u32 *buf, s32 x, s32 y, s32 w, s32 h, u32 value, s32 bpp);
void LetterChar(const LetterCharParam *p);
void DrawGlyphLine(const UnkCanvas_020c4ab0 *cv, const UnkFont_020c4ab0 *f, s32 x, s32 y, s32 color, const NNSG2dGlyph *g);
void DrawGlyph1D(const UnkCanvas_020c4bdc *cv, const UnkFont_020c4bdc *font, s32 x, s32 y, s32 color, const NNSG2dGlyph *glyph);
void ClearContinuous(const NNSG2dCharCanvas *cv, u32 c);
void ClearLine(const NNSG2dCharCanvas *cv, u32 c);
void ClearAreaLine(const NNSG2dCharCanvas *canvas, u32 color, s32 x, s32 y, s32 w, s32 h);
void ClearArea1D(const NNSG2dCharCanvas *cv, u32 c, s32 x, s32 y, s32 w, s32 h);
void InitCharCanvas(NNSG2dCharCanvas *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 NNS_G2dCharCanvasDrawChar(UnkCanvas_020c5014 *cv, const W43Font *f, s32 x, s32 y, u32 color, u16 c);
void NNS_G2dCharCanvasInitForBG(void *p, s32 a, s32 b, s32 c, s32 d);
void NNS_G2dCharCanvasInitForOBJ1D(void *dst, u32 p1, s32 w, s32 h, u32 p4);
void NNS_G2dMapScrToCharText(u16 *scr, s32 w, s32 h, s32 x, s32 y, s32 scrW, u32 chr, u32 pal);
void NNS_G2dMapScrToChar256x16Pltt(u16 *dst, s32 w, s32 h, s32 stride, u32 chr, u32 pal);
u32 NNSi_G2dCalcRequiredOBJ(u32 a, u32 b);
int NNS_G2dArrangeOBJ1D(GXOamAttr *oam, int w, int h, int x, int y, int mode, int name, int shift);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSYSTEM_G2D_G2D_CHARCANVAS_H */
