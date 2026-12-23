#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 defGlyph;
} UnkFontHdr_0208d190;

typedef struct {
    UnkFontHdr_0208d190 *hdr;
    u32 f4;
} UnkFont_0208d190;

typedef struct {
    UnkFont_0208d190 fonts[2];
} UnkStruct_021203a0;

extern UnkStruct_021203a0 *sWork_util_text;
extern u16 NNS_G2dFontFindGlyphIndex(UnkFont_0208d190 *f, u16 ch);
extern s8 *NNS_G2dFontGetCharWidthsFromIndex(UnkFont_0208d190 *f, u16 glyph);
extern void DWCUtilText_DrawChar(void *dst, s32 x, s32 y, s32 a3, u16 ch, s32 idx);

void DWCUtilText_DrawFixedPitch(void *dst, s32 x, s32 y, s32 a3, s32 w, const u16 *str, s32 idx) {
    while (*str != 0) {
        UnkStruct_021203a0 *s = sWork_util_text;
        u16 g = NNS_G2dFontFindGlyphIndex(&s->fonts[idx], *str);
        s8 *info;
        if (g == 0xffff) {
            g = (*(UnkFontHdr_0208d190 **)&s->fonts[idx])->defGlyph;
        }
        info = NNS_G2dFontGetCharWidthsFromIndex(&s->fonts[idx], g);
        DWCUtilText_DrawChar(dst, x + ((w - info[2]) >> 1), y, a3, *str, idx);
        str++;
        x += w;
    }
}

#pragma thumb reset
