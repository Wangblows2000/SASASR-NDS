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

extern UnkStruct_021203a0 *data_021203a0;
extern u16 func_020c45d4(UnkFont_0208d190 *f, u16 ch);
extern s8 *func_020c4600(UnkFont_0208d190 *f, u16 glyph);
extern void func_0208d164(void *dst, s32 x, s32 y, s32 a3, u16 ch, s32 idx);

void func_0208d190(void *dst, s32 x, s32 y, s32 a3, s32 w, const u16 *str, s32 idx) {
    while (*str != 0) {
        UnkStruct_021203a0 *s = data_021203a0;
        u16 g = func_020c45d4(&s->fonts[idx], *str);
        s8 *info;
        if (g == 0xffff) {
            g = (*(UnkFontHdr_0208d190 **)&s->fonts[idx])->defGlyph;
        }
        info = func_020c4600(&s->fonts[idx], g);
        func_0208d164(dst, x + ((w - info[2]) >> 1), y, a3, *str, idx);
        str++;
        x += w;
    }
}

#pragma thumb reset
