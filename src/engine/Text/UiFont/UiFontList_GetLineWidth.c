// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/glyph.h>

extern u8 gUiFonts[];

#pragma thumb on
s32 UiFontList_GetLineWidth(void *unused, W19GlyphTbl *t, const u16 *s) {
    s32 w = 0;
    s32 prev = w - 1;
    W19GlyphEnt *e;
    if (t != NULL && s != NULL) {
        while (*s != 0 && *s != '\n') {
            e = UiFontList_GetGlyph(gUiFonts, t, *s);
            if (e != NULL) {
                if (prev != -1) {
                    w += UiFontList_GetKerning(gUiFonts, t, (u16)prev, *s);
                }
                w += e->f10;
                prev = *(const s16 *)s;
            }
            s++;
        }
    }
    return w;
}
#pragma thumb reset
