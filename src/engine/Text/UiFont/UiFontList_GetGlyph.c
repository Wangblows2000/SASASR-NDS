// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/glyph.h>

typedef struct {
    u16 lo;
    u16 hi;
    u16 alt;
} UnkStruct_0210a728;

extern UnkStruct_0210a728 kAccentFallbacks[];
extern u16 data_0210a72c[];
extern u8 __upper_mapC[];

#pragma thumb on
W19GlyphEnt *UiFontList_GetGlyph(void *ctx, W19GlyphTbl *t, u16 code) {
    W19GlyphEnt *e;
    u32 i;
    if (code == 0xa0) {
        code = 0x20;
    }
    if (t != NULL && t->count != 0) {
        e = UiFontList_FindGlyph(ctx, t, code);
        if (e != NULL) {
            return e;
        }
    }
    for (i = 0; i < 11; i++) {
        if (code >= kAccentFallbacks[i].lo && code <= kAccentFallbacks[i].hi) {
            s32 c;
            e = UiFontList_FindGlyph(ctx, t, data_0210a72c[i * 3]);
            if (e != NULL) {
                return e;
            }
            c = data_0210a72c[i * 3];
            if (c >= 0 && c < 0x80) {
                c = __upper_mapC[c];
            }
            e = UiFontList_FindGlyph(ctx, t, (u16)c);
            if (e != NULL) {
                return e;
            }
            break;
        }
    }
    return UiFontList_GetFallbackGlyph(ctx, t);
}
#pragma thumb reset
