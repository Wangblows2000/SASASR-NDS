#include <nitro/types.h>
#include <w43/font.h>

#pragma thumb on

typedef struct UnkRect_020c4698 {
    s32 w;
    s32 h;
} UnkRect_020c4698;

s32 NNSi_G2dFontGetTextHeight(const W43Font *f, s32 vSpace, const void *str) {
    const void *p = str;
    UnkRect_020c4698 rect = {0, 0};
    s32 lines = 1;
    W43GetCharFn get = f->getChar;
    u16 c;
    c = get(&p);
    while (c != 0) {
        if (c == '\n') {
            lines++;
        }
        c = get(&p);
    }
    return lines * (vSpace + f->res->lineFeed) - vSpace;
}

#pragma thumb reset
