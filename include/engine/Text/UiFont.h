#ifndef ENGINE_TEXT_UIFONT_H
#define ENGINE_TEXT_UIFONT_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Graphics/Ui/UiGouraudRect.h"
#include "engine/Resource/ParamFile.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct AccentFallback AccentFallback;
typedef struct UiFont UiFont;
typedef struct UiFontBlock UiFontBlock;
typedef struct UiFontList UiFontList;
typedef struct UiGlyph UiGlyph;
typedef struct UiKernPair UiKernPair;
typedef struct W19GlyphTbl W19GlyphTbl;
typedef struct W19KernEnt W19KernEnt;

struct UiFont {
    /* 000 */ StringKey key;
    /* 004 */ u16 glyphCount;
    /* 006 */ u16 kernCount;
    /* 008 */ UiGlyph *glyphs;  /* sorted by code */
    /* 00c */ UiKernPair *kernPairs;
    /* 010 */ u32 unk_10;  /* 0 */
    /* 014 */ s32 lineHeight;  /* pixels added per line by the drawing code of seg25 */
    /* 018 */ u32 unk_18;  /* 10h in HUD_EN.dat */
    /* 01c */ u32 unk_1c;  /* 15h in HUD_EN.dat */
};

struct UiFontBlock {
    /* 000 */ UiFontBlock *next;
    /* 004 */ UiFontBlock *prev;
    /* 008 */ s32 count;
    /* 00c */ UiFont fonts[1];  /* sorted by key */
};

struct UiFontList {
    /* 000 */ UiFontBlock *head;
    /* 004 */ UiFontBlock *tail;
};

struct UiGlyph {
    /* 000 */ StringKey textureKey;
    /* 004 */ u16 code;  /* UTF-16; FFFFh = glyph for unknown characters */
    /* 006 */ u16 u;  /* position in the texture, pixels */
    /* 008 */ u16 v;
    /* 00a */ u16 width;
    /* 00c */ u16 height;
    /* 00e */ s16 offsetX;
    /* 010 */ s16 advance;
    /* 012 */ s16 ascent;  /* top of the glyph above the base line */
    /* 014 */ s16 hasImage;  /* 0 for blanks */
    /* 016 */ u16 pad_16;
};

struct UiKernPair {
    /* 000 */ u16 first;
    /* 002 */ u16 second;
    /* 004 */ s32 offset;
};

struct W19KernEnt {
    u32 key;
    s32 val;
};

struct W19GlyphTbl {
    u32 f0;
    u16 count;
    u16 kernCount;
    UiGlyph *ent;
    W19KernEnt *kern;
};

#ifdef __cplusplus
extern "C" {
#endif

extern AccentFallback kAccentFallbacks[];
extern u16 data_0210a72c[];
extern u8 gUiFonts[];
extern u8 sUiFontsDtorNode[];

void UiFontList_ctor(u8 *p0);
void UiFontList_dtor(void);
void UiFontList_AddBlock(u8 *p0, u8 *p1);
void UiFontList_RemoveBlock(u8 *p0, u8 *p1);
UiFont *UiFontList_FindFont(UiFontBlock *b, u32 key);
UiGlyph *UiFontList_FindGlyph(void *ctx, UiFont *t, u16 code);
UiGlyph *UiFontList_GetFallbackGlyph(void *ctx, UiFont *t);
UiGlyph *UiFontList_GetGlyph(void *ctx, UiFont *t, u16 code);
s32 UiFontList_GetKerning(void *ctx, W19GlyphTbl *t, u16 a, u16 b);
s32 UiFontList_GetLineWidth(void *unused, UiFont *t, const u16 *s);
s32 UiFontList_GetTextWidth(void *unused, UiFont *t, const u16 *s);
void UiFontList_WrapText(void *ctx, UiFont *t, const u16 *src, u16 *s, s32 maxW, fx32 scale);
void __sinit_UiFont_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_TEXT_UIFONT_H */
