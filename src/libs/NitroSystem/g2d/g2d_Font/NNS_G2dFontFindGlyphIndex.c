#include <nitro/types.h>
#include <w43/font.h>

#pragma thumb on

u16 GetGlyphIndex(const W43CMap *m, u16 c);

u16 NNS_G2dFontFindGlyphIndex(const W43Font *f, u16 c) {
    const W43CMap *m = f->res->cmap;
    while (m != 0) {
        if (m->start <= c && c <= m->end) {
            return GetGlyphIndex(m, c);
        }
        m = m->next;
    }
    return 0xffff;
}

#pragma thumb reset
