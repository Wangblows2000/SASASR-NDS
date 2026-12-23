// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Text/UiFont.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"

#pragma always_inline on
static inline void StrCpy16(u16 *d, const u16 *s) {
    s32 i;
    for (i = 0; s[i] != 0; i++) {
        d[i] = s[i];
    }
    d[i] = 0;
}

#pragma thumb on
void UiFontList_WrapText(void *ctx, UiFont *t, const u16 *src, u16 *s, s32 maxW, fx32 scale) {
    s32 brkW;
    u16 *brk;
    s32 limit;
    s32 w;
    s32 n;
    UiGlyph *e;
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
                w += UiFontList_GetKerning(ctx, (W19GlyphTbl *)t, s[-1], s[0]);
            }
            if (FX_Mul(e->width + (w + e->offsetX), scale) >= limit) {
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
                w += e->advance;
            }
        }
        s++;
        n++;
    }
}
#pragma thumb reset
