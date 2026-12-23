// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/glyph.h>

#pragma thumb on
s32 UiFontList_GetKerning(void *ctx, W19GlyphTbl *t, u16 a, u16 b) {
    if (t != NULL && t->kernCount != 0) {
        u32 key = ((u32)b << 16) | a;
        s32 lo;
        s32 hi;
        lo = 0;
        hi = t->kernCount - 1;
        while (lo <= hi) {
            s32 mid = lo + (hi - lo) / 2;
            if (key > t->kern[mid].key) {
                lo = mid + 1;
            } else if (key < t->kern[mid].key) {
                hi = mid - 1;
            } else {
                return t->kern[mid].val;
            }
        }
    }
    return 0;
}
#pragma thumb reset
