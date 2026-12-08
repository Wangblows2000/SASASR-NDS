// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>
#include <w19/glyph.h>

typedef struct {
    u16 lo;
    u16 hi;
    u16 alt;
} UnkStruct_0210a728;

extern UnkStruct_0210a728 data_0210a728[];
extern u16 data_0210a72c[];
extern u8 data_02102ddc[];

#pragma thumb on
W19GlyphEnt *func_02061430(void *ctx, W19GlyphTbl *t, u16 code) {
    W19GlyphEnt *e;
    u32 i;
    if (code == 0xa0) {
        code = 0x20;
    }
    if (t != NULL && t->count != 0) {
        e = func_020613b4(ctx, t, code);
        if (e != NULL) {
            return e;
        }
    }
    for (i = 0; i < 11; i++) {
        if (code >= data_0210a728[i].lo && code <= data_0210a728[i].hi) {
            s32 c;
            e = func_020613b4(ctx, t, data_0210a72c[i * 3]);
            if (e != NULL) {
                return e;
            }
            c = data_0210a72c[i * 3];
            if (c >= 0 && c < 0x80) {
                c = data_02102ddc[c];
            }
            e = func_020613b4(ctx, t, (u16)c);
            if (e != NULL) {
                return e;
            }
            break;
        }
    }
    return func_020613f4(ctx, t);
}
#pragma thumb reset
