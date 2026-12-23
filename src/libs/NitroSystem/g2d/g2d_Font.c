#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_Font.h"
#include "libs/NitroSystem/g2d/g2d_NFT_load.h"
#include "libs/NitroSystem/g2d/g2di_SplitChar.h"
#include "libs/NitroSystem/g2d/types.h"

typedef struct UnkRect_020c4698 UnkRect_020c4698;

struct UnkRect_020c4698 {
    s32 w;
    s32 h;
};

#pragma thumb on

u16 GetGlyphIndex(const UnkCMap_020c4544 *m, u16 c) {
    u16 idx = 0xffff;
    switch (m->type) {
    case 0:
        idx = m->table[0] + (c - m->start);
        break;
    case 1:
        idx = m->table[c - m->start];
        break;
    case 2: {
        const UnkScan_020c4544 *scan = &m->scan;
        const UnkPair_020c4544 *lo = scan->pairs;
        const UnkPair_020c4544 *hi = &scan->pairs[scan->num - 1];
        while (lo <= hi) {
            const UnkPair_020c4544 *mid = lo + (hi - lo) / 2;
            if (mid->code < c) {
                lo = mid + 1;
            } else if (c < mid->code) {
                hi = mid - 1;
            } else {
                idx = mid->index;
                break;
            }
        }
        break;
    }
    }
    return idx;
}

void NNS_G2dFontInitUTF16(u8 *p0, s32 p1) {
    NNSi_G2dGetUnpackedFont((NNSG3dResFileHeader *)p1, (UnkFinf_020c5724 **)p0);
    *(u32 *)((u8 *)p0 + 0x4) = (u32)NNSi_G2dSplitCharUTF16;
}

u16 NNS_G2dFontFindGlyphIndex(const NNSG2dFont *f, u16 c) {
    const NNSG2dFontCodeMap *m = f->pRes->pMap;
    while (m != 0) {
        if (m->ccodeBegin <= c && c <= m->ccodeEnd) {
            return GetGlyphIndex((const UnkCMap_020c4544 *)m, c);
        }
        m = m->pNext;
    }
    return 0xffff;
}

const NNSG2dCharWidths *NNS_G2dFontGetCharWidthsFromIndex(const NNSG2dFont *f, u16 idx) {
    const NNSG2dFontWidth *w;
    const NNSG2dFontInformation *res;
    res = f->pRes;
    w = res->pWidth;
    while (w != 0) {
        if (w->indexBegin <= idx && idx <= w->indexEnd) {
            return &w->widthTable[idx - w->indexBegin];
        }
        w = w->pNext;
    }
    return &res->defaultWidth;
}

s32 NNSi_G2dFontGetStringWidth(const NNSG2dFont *f, s32 hSpace, const void *str, const void **pPos) {
    s32 width = 0;
    const void *p = str;
    u16 c;
    W43GetCharFn get = f->cbCharSpliter;
    c = get(&p);
    while (c != 0) {
        u16 idx;
        if (c == '\n') {
            break;
        }
        idx = NNS_G2dFontFindGlyphIndex(f, c);
        if (idx == 0xffff) {
            idx = f->pRes->alterCharIndex;
        }
        width += hSpace + NNS_G2dFontGetCharWidthsFromIndex(f, idx)->charWidth;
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

s32 NNSi_G2dFontGetTextHeight(const NNSG2dFont *f, s32 vSpace, const void *str) {
    const void *p = str;
    UnkRect_020c4698 rect = {0, 0};
    s32 lines = 1;
    W43GetCharFn get = f->cbCharSpliter;
    u16 c;
    c = get(&p);
    while (c != 0) {
        if (c == '\n') {
            lines++;
        }
        c = get(&p);
    }
    return lines * (vSpace + f->pRes->linefeed) - vSpace;
}

NNSG2dTextRect NNSi_G2dFontGetTextRect(const NNSG2dFont *f, s32 hSpace, s32 vSpace, const void *str) {
    NNSG2dTextRect rect = {0, 0};
    s32 lines = 1;
    while (str != 0) {
        s32 w = NNSi_G2dFontGetStringWidth(f, hSpace, str, &str);
        if (w > rect.width) {
            rect.width = w;
        }
        lines++;
    }
    rect.height = (lines - 1) * (vSpace + f->pRes->linefeed) - vSpace;
    return rect;
}

#pragma thumb reset

