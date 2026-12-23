// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/glyph.h>

#pragma thumb on
W19GlyphEnt *UiFontList_FindGlyph(void *ctx, W19GlyphTbl *t, u16 code) {
    if (t != NULL && t->count != 0) {
        s32 lo;
        s32 hi;
        lo = 0;
        hi = t->count - 1;
        while (lo <= hi) {
            s32 mid = lo + (hi - lo) / 2;
            W19GlyphEnt *e = &t->ent[mid];
            if (code > e->key) {
                lo = mid + 1;
            } else if (code < e->key) {
                hi = mid - 1;
            } else {
                return e;
            }
        }
    }
    return NULL;
}
#pragma thumb reset
