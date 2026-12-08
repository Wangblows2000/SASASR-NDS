#include <nitro/types.h>
#include <w43/font.h>

#pragma thumb on

u16 func_020c45d4(const W43Font *f, u16 c);
const W43CharWidths *func_020c4600(const W43Font *f, u16 idx);

s32 func_020c4630(const W43Font *f, s32 hSpace, const void *str, const void **pPos) {
    s32 width = 0;
    const void *p = str;
    u16 c;
    W43GetCharFn get = f->getChar;
    c = get(&p);
    while (c != 0) {
        u16 idx;
        if (c == '\n') {
            break;
        }
        idx = func_020c45d4(f, c);
        if (idx == 0xffff) {
            idx = f->res->altChar;
        }
        width += hSpace + func_020c4600(f, idx)->charWidth;
        c = get(&p);
    }
    if (pPos != 0) {
        *pPos = (c == '\n') ? p : 0;
    }
    if (width > 0) {
        width -= hSpace;
    }
    return width;
}

#pragma thumb reset
