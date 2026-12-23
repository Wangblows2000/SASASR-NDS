// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/glyph.h>

#pragma thumb on
W19GlyphEnt *UiFontList_GetFallbackGlyph(void *ctx, W19GlyphTbl *t) {
    W19GlyphEnt *e;
    if (t != NULL && t->count != 0) {
        e = UiFontList_FindGlyph(ctx, t, 0x2a);
        if (e != NULL) {
            return e;
        }
    }
    if (t != NULL && t->count != 0) {
        s32 n = t->count - 1;
        if (t->ent[n].key == 0xffff) {
            return &t->ent[n];
        }
    }
    return NULL;
}
#pragma thumb reset
