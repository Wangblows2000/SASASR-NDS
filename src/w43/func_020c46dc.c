#include <nitro/types.h>
#include <w43/font.h>

#pragma thumb on

typedef struct UnkRect_020c46dc {
    s32 w;
    s32 h;
} UnkRect_020c46dc;

s32 func_020c4630(const W43Font *f, s32 hSpace, const void *str, const void **pPos);

UnkRect_020c46dc func_020c46dc(const W43Font *f, s32 hSpace, s32 vSpace, const void *str) {
    UnkRect_020c46dc rect = {0, 0};
    s32 lines = 1;
    while (str != 0) {
        s32 w = func_020c4630(f, hSpace, str, &str);
        if (w > rect.w) {
            rect.w = w;
        }
        lines++;
    }
    rect.h = (lines - 1) * (vSpace + f->res->lineFeed) - vSpace;
    return rect;
}

#pragma thumb reset
