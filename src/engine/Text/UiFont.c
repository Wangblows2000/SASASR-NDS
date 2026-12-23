#include <nitro/types.h>
#include "engine/Text/UiFont.h"
#include "engine/Audio/AudioUtil.h"

#pragma thumb on

void UiFontList_ctor(u8 *p0) {
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
}

void UiFontList_dtor(void) {
}

void UiFontList_AddBlock(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)p0;
    if (t0 == 0) {
        *(u32 *)p0 = (u32)p1;
        *(u32 *)((u8 *)p0 + 0x4) = (u32)p1;
        *(u32 *)p1 = 0;
        *(u32 *)((u8 *)p1 + 0x4) = 0;
        return;
    }
    *(u32 *)p1 = t0;
    *(u32 *)((u8 *)p1 + 0x4) = 0;
    *(u32 *)((u8 *)*(u32 *)p0 + 0x4) = (u32)p1;
    *(u32 *)p0 = (u32)p1;
}

void UiFontList_RemoveBlock(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p1 + 0x4);
    s32 t1 = *(u32 *)p1;
    if (t0 != 0) {
        *(u32 *)t0 = t1;
    } else {
        *(u32 *)p0 = t1;
    }
    s32 t2 = *(u32 *)p1;
    if (t2 != 0) {
        *(u32 *)((u8 *)t2 + 0x4) = *(u32 *)((u8 *)p1 + 0x4);
    } else {
        *(u32 *)((u8 *)p0 + 0x4) = *(u32 *)((u8 *)p1 + 0x4);
    }
    *(u32 *)p1 = 0;
    *(u32 *)((u8 *)p1 + 0x4) = 0;
}

#pragma thumb reset

#pragma optimize_for_size on
#pragma thumb on
UiFont *UiFontList_FindFont(UiFontBlock *b, u32 key) {
    while ((b = b->next) != NULL) {
        UiFont *e = b->fonts;
        if (b->count > 0) {
            s32 hi;
            s32 lo;
            lo = 0;
            hi = b->count - 1;
            while (lo <= hi) {
                s32 mid = lo + (hi - lo) / 2;
                u32 k = e[mid].key;
                if (k < key) {
                    lo = mid + 1;
                } else if (key < k) {
                    hi = mid - 1;
                } else {
                    return &e[mid];
                }
            }
        }
    }
    return NULL;
}

UiGlyph *UiFontList_FindGlyph(void *ctx, UiFont *t, u16 code) {
    if (t != NULL && t->glyphCount != 0) {
        s32 lo;
        s32 hi;
        lo = 0;
        hi = t->glyphCount - 1;
        while (lo <= hi) {
            s32 mid = lo + (hi - lo) / 2;
            UiGlyph *e = &t->glyphs[mid];
            if (code > e->code) {
                lo = mid + 1;
            } else if (code < e->code) {
                hi = mid - 1;
            } else {
                return e;
            }
        }
    }
    return NULL;
}

UiGlyph *UiFontList_GetFallbackGlyph(void *ctx, UiFont *t) {
    UiGlyph *e;
    if (t != NULL && t->glyphCount != 0) {
        e = UiFontList_FindGlyph(ctx, t, 0x2a);
        if (e != NULL) {
            return e;
        }
    }
    if (t != NULL && t->glyphCount != 0) {
        s32 n = t->glyphCount - 1;
        if (t->glyphs[n].code == 0xffff) {
            return &t->glyphs[n];
        }
    }
    return NULL;
}

UiGlyph *UiFontList_GetGlyph(void *ctx, UiFont *t, u16 code) {
    UiGlyph *e;
    u32 i;
    if (code == 0xa0) {
        code = 0x20;
    }
    if (t != NULL && t->glyphCount != 0) {
        e = UiFontList_FindGlyph(ctx, t, code);
        if (e != NULL) {
            return e;
        }
    }
    for (i = 0; i < 11; i++) {
        if (code >= kAccentFallbacks[i].first && code <= kAccentFallbacks[i].last) {
            s32 c;
            e = UiFontList_FindGlyph(ctx, t, data_0210a72c[i * 3]);
            if (e != NULL) {
                return e;
            }
            c = data_0210a72c[i * 3];
            if (c >= 0 && c < 0x80) {
                c = __upper_mapC[c];
            }
            e = UiFontList_FindGlyph(ctx, t, (u16)c);
            if (e != NULL) {
                return e;
            }
            break;
        }
    }
    return UiFontList_GetFallbackGlyph(ctx, t);
}

s32 UiFontList_GetKerning(void *ctx, W19GlyphTbl *t, u16 a, u16 b) {
    if (t != NULL && t->kernCount != 0) {
        u32 key = ((u32)b << 16) | a;
        s32 lo;
        s32 hi;
        lo = 0;
        hi = t->kernCount - 1;
        while (lo <= hi) {
            s32 mid = lo + (hi - lo) / 2;
            if (key > t->kern[mid].key) {
                lo = mid + 1;
            } else if (key < t->kern[mid].key) {
                hi = mid - 1;
            } else {
                return t->kern[mid].val;
            }
        }
    }
    return 0;
}

s32 UiFontList_GetLineWidth(void *unused, UiFont *t, const u16 *s) {
    s32 w = 0;
    s32 prev = w - 1;
    UiGlyph *e;
    if (t != NULL && s != NULL) {
        while (*s != 0 && *s != '\n') {
            e = UiFontList_GetGlyph(gUiFonts, t, *s);
            if (e != NULL) {
                if (prev != -1) {
                    w += UiFontList_GetKerning(gUiFonts, (W19GlyphTbl *)t, (u16)prev, *s);
                }
                w += e->advance;
                prev = *(const s16 *)s;
            }
            s++;
        }
    }
    return w;
}

s32 UiFontList_GetTextWidth(void *unused, UiFont *t, const u16 *s) {
    s32 w = 0;
    s32 max = 0;
    s32 prev = w - 1;
    UiGlyph *e;
    if (t != NULL && s != NULL) {
        while (*s != 0) {
            if (*s != '\n') {
                e = UiFontList_GetGlyph(gUiFonts, t, *s);
                if (e != NULL) {
                    if (prev != -1) {
                        w += UiFontList_GetKerning(gUiFonts, (W19GlyphTbl *)t, (u16)prev, *s);
                    }
                    w += e->advance;
                    prev = *(const s16 *)s;
                }
            } else {
                if (w > max) {
                    max = w;
                }
                w = 0;
            }
            s++;
        }
    }
    if (w > max) {
        max = w;
    }
    return max;
}
#pragma thumb reset
#pragma optimize_for_size reset

