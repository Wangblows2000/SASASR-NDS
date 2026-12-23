#include <nitro/types.h>
#include <w43/font.h>

#pragma thumb on

const W43CharWidths *NNS_G2dFontGetCharWidthsFromIndex(const W43Font *f, u16 idx) {
    const W43Cwdh *w;
    const W43FontRes *res;
    res = f->res;
    w = res->cwdh;
    while (w != 0) {
        if (w->start <= idx && idx <= w->end) {
            return &w->widths[idx - w->start];
        }
        w = w->next;
    }
    return &res->defWidth;
}

#pragma thumb reset
