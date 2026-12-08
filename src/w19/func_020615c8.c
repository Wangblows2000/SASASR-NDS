// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/glyph.h>

fx32 func_020ce1a4(fx32 a, fx32 b);

#pragma thumb on
void func_020615c8(void *ctx, W19GlyphTbl *t, const u16 *src, u16 *dst, s32 maxW, fx32 scale) {
    s32 brkW;
    u16 *brk;
    s32 limit;
    s32 i;
    u16 *s;
    s32 w;
    s32 n;
    W19GlyphEnt *e;
    for (i = 0; src[i] != 0; i++) {
        dst[i] = src[i];
    }
    n = 0;
    brkW = 0;
    limit = maxW;
    w = 0;
    s = dst;
    dst[i] = 0;
    brk = s;
    while (*s != 0) {
        if (*s == '\n') {
            w = 0;
        }
        if (*s < 0x21) {
            brkW = w;
            brk = s;
        }
        e = func_02061430(ctx, t, *s);
        if (e != NULL) {
            if (n > 0) {
                w += func_020614bc(ctx, t, s[-1], s[0]);
            }
            if (func_020ce1a4(e->fa + (w + e->fe), scale) >= limit) {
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
