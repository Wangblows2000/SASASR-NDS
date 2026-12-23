// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/glyph.h>

fx32 FX_Mul(fx32 a, fx32 b);

#pragma always_inline on
static inline void StrCpy16(u16 *d, const u16 *s) {
    s32 i;
    for (i = 0; s[i] != 0; i++) {
        d[i] = s[i];
    }
    d[i] = 0;
}

#pragma thumb on
void UiFontList_WrapText(void *ctx, W19GlyphTbl *t, const u16 *src, u16 *s, s32 maxW, fx32 scale) {
    s32 brkW;
    u16 *brk;
    s32 limit;
    s32 w;
    s32 n;
    W19GlyphEnt *e;
    StrCpy16(s, src);
    w = 0;
    brkW = 0;
    n = 0;
    brk = s;
    limit = maxW;
    while (*s != 0) {
        if (*s == '\n') {
            w = 0;
        }
        if (*s < 0x21) {
            brkW = w;
            brk = s;
        }
        e = UiFontList_GetGlyph(ctx, t, *s);
        if (e != NULL) {
            if (n > 0) {
                w += UiFontList_GetKerning(ctx, t, s[-1], s[0]);
            }
            if (FX_Mul(e->fa + (w + e->fe), scale) >= limit) {
                if (brkW == 0) {
                    while (*s > 0x20) {
                        s++;
                    }
                    brk = s;
                }
                if (*brk != 0) {
                    *brk = '\n';
                    s = brk;
                    brkW = 0;
                    w = 0;
                }
            } else {
                w += e->f10;
            }
        }
        s++;
        n++;
    }
}
#pragma thumb reset
