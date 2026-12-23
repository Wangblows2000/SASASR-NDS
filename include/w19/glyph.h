#ifndef W19_GLYPH_H
#define W19_GLYPH_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u32 f0;
    u16 key;
    u8 pad6[4];
    u16 fa;
    u8 padc[2];
    s16 fe;
    s16 f10;
    u8 pad12[6];
} W19GlyphEnt;

typedef struct {
    u32 key;
    s32 val;
} W19KernEnt;

typedef struct {
    u32 f0;
    u16 count;
    u16 kernCount;
    W19GlyphEnt *ent;
    W19KernEnt *kern;
} W19GlyphTbl;

W19GlyphEnt *UiFontList_FindGlyph(void *ctx, W19GlyphTbl *t, u16 code);
W19GlyphEnt *UiFontList_GetFallbackGlyph(void *ctx, W19GlyphTbl *t);
W19GlyphEnt *UiFontList_GetGlyph(void *ctx, W19GlyphTbl *t, u16 code);
s32 UiFontList_GetKerning(void *ctx, W19GlyphTbl *t, u16 a, u16 b);

#ifdef __cplusplus
}
#endif
#endif
