// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiText.h"
#include "engine/Graphics/Ui/UiDevice.h"
#include "engine/Graphics/Ui/UiGouraudRect.h"
#include "engine/Graphics/Ui/UiGroup.h"
#include "engine/Graphics/Ui/UiKeyframeBank.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiObjectRegistry.h"
#include "engine/Graphics/Ui/UiRenderer.h"
#include "engine/Graphics/Ui/UiResourceHandlers.h"
#include "engine/Math/UiMath.h"
#include "engine/Text/UiFont.h"
#include "engine/Text/UiStringTable.h"
#include "engine/Text/UiUtf8.h"
#include "libs/Runtime/nitro/clear.h"

typedef struct UnkBuf_02066408 UnkBuf_02066408;
typedef struct UnkRec_02066374 UnkRec_02066374;
typedef struct UnkStr_02066654 UnkStr_02066654;
typedef struct UnkVec_02066654 UnkVec_02066654;
typedef struct UnkXform_02066654 UnkXform_02066654;
typedef struct W19Group_UiGroup_IsShownByAnim W19Group_UiGroup_IsShownByAnim;

struct UnkBuf_02066408 {
    char *p;
    char buf[0x400];
};

struct UnkXform_02066654 {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
};

struct UnkVec_02066654 {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
};

struct UnkStr_02066654 {
    u16 *p;
};

struct UnkRec_02066374 {
    u32 key;
    u8 pad4[0x10];
    UiFont *f14;
};

extern "C" void _ZdlPv(void *p);

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

#define W20_V8(a) virtual s32 v##a##0(...); virtual s32 v##a##1(...); virtual s32 v##a##2(...); virtual s32 v##a##3(...); \
    virtual s32 v##a##4(...); virtual s32 v##a##5(...); virtual s32 v##a##6(...); virtual s32 v##a##7(...);
#define W20_VTABLE \
    W20_V8(0) W20_V8(1) W20_V8(2) W20_V8(3) W20_V8(4) W20_V8(5) W20_V8(6) W20_V8(7)

struct W20Obj {
    W20_VTABLE
    u8 pad4[0x20];
    W20Node node;      /* +0x24 */
    u8 f30[0xb];       /* +0x30 */
    u8 f3b;
    s32 f3c;
    s32 f40;
    u8 pad44[0xa];
    u16 f4e;
    u8 pad50[8];
    u32 f58;
    s32 f5c;
    s32 f60;
    s32 f64;
    s32 f68;
    u8 pad6c[0xc2 - 0x6c];
    u16 fc2;
    u8 padc4[4];
    u32 fc8;
    u16 fcc;
    u8 b0 : 1;         /* +0xce */
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 fcf : 8;        /* +0xcf */
    u8 padd0[4];
    void *fd4;
    struct W20Obj *fd8;
    u8 paddc[4];
    struct W20Obj *fe0;
    u8 pade4[4];
    u8 *fe8;
    u8 padec[0xc];
    u8 ff8[4];
    u8 padfc[0x148 - 0xfc];
    s32 f148;
    s32 f14c;
};
struct UnkObj_0206623c {
    W20_VTABLE
    u8 pad4[0xce - 4];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 2;
    u8 padcf;
    UnkArg_0206623c *fd0;
    u32 fd4;
    u8 padd8[4];
    u8 *fdc;
    u8 pade0[4];
    u32 fe4;
    u8 pade8[0x11c - 0xe8];
    u32 f11c;
    UnkRec_0206623c *f120;
    u8 pad124[0x3c4 - 0x124];
    u16 f3c4;
    u8 pad3c6[2];
    u32 f3c8;
};
#pragma thumb on
extern "C" UnkObj_0206623c *UiText_ctor(UnkObj_0206623c *o, UnkArg_0206623c *a) {
    UiObject_ctor((u8 *)o);
    *(void **)o = UiText_vtable;
    o->fdc = a->fc;
    o->f11c = 0;
    o->fd0 = a;
    o->f120 = a->f8;
    o->f120->f1c = (u32)UiKeyframeBank_FindTrack((UiKeyframeBank *)(a->fc + 0x2ac), o->f120->f8);
    o->fd4 = o->f120->f1c;
    o->f120->f14 = (u32)UiFontList_FindFont((UiFontBlock *)gUiFonts, o->f120->f0);
    o->f120->f18 = UiStringTable_FindString((UnkStruct_020661f4 *)(o->fdc + 0x2a4), o->f120->f4);
    o->f120->f24 = (u32)UiObjectRegistry_Find((UiObjectRegistry *)((u8 *)&gUiObjects), o->f120->f10);
    o->f120->f20 = (u32)UiObjectRegistry_Find((UiObjectRegistry *)((u8 *)&gUiObjects), o->f120->fc);
    o->fe4 = o->f120->f20;
    o->b6 = gUiCreateScreen;
    o->f3c4 = 0;
    o->f3c8 = 0;
    UiObject_InitState((UnkStruct_020632c8 *)o, a);
    o->v34();
    return o;
}
#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void UiText_ResolveLinks(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x10);
    if (t0 != 0) {
        s32 t1 = (s32)UiObjectRegistry_Find((UiObjectRegistry *)((u8 *)&gUiObjects), t0);
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x24) = t1;
        *(u32 *)((u8 *)p0 + 0xe0) = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x24);
    }
    s32 t2 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0xc);
    if (t2 != 0) {
        s32 t3 = (s32)UiObjectRegistry_Find((UiObjectRegistry *)((u8 *)&gUiObjects), t2);
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x20) = t3;
        *(u32 *)((u8 *)p0 + 0xe4) = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x20);
    }
}

#pragma thumb reset

#pragma optimize_for_size on
/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

struct UnkObj_02066374 {
    W20_VTABLE
    u8 pad4[0x11c];
    UnkRec_02066374 *f120;
};
#pragma thumb on
extern "C" void UiText_ReplaceFont(UnkObj_02066374 *o, u32 key, u32 nkey) {
    if (o->f120->key == key) {
        UiFont *cur = o->f120->f14;
        UiFont *e = ((UiFont * (*)(void *, u32))UiFontList_FindFont)(gUiFonts, nkey);
        if (cur == 0) {
            o->f120->key = nkey;
            o->f120->f14 = e;
        } else if (e != 0) {
            cur->glyphCount = e->glyphCount;
            cur->glyphs = e->glyphs;
            cur->kernCount = e->kernCount;
            cur->kernPairs = e->kernPairs;
        }
        o->v34();
    }
}
#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

s32 UiText_dtor(s32 p0) {
    UiObject_dtorBase((UiObject *)p0);
    return (s32)p0;
}

s32 UiText_deletingDtor(s32 p0) {
    UiObject_dtorBase((UiObject *)p0);
    _ZdlPv((void *)p0);
    return (s32)p0;
}

#pragma thumb reset

#pragma optimize_for_size on
#pragma thumb on
extern "C" u32 UiText_HashString(const char *s) {
    u32 h = 0;
    int i;
    for (i = 0; s[i] != 0; i++) {
        h += s[i];
        h += h << 10;
        h ^= h >> 6;
    }
    h += h << 3;
    h ^= h >> 11;
    h += h << 15;
    return h;
}
#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

struct UnkSrc_02066408 {
    virtual void Get(UnkBuf_02066408 *b);
};
struct UnkObj_02066408 {
    W20_VTABLE
    u8 pad4[0xcc - 4];
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 2;
    u8 padcf;
    u8 padd0[8];
    UnkObj_02066408 *fd8;
    u8 paddc[0x11c - 0xdc];
    UnkSrc_02066408 *f11c;
    UiTextDef *f120;
    u8 f124[0x3c4 - 0x124];
    u16 f3c4;
    u8 pad3c6[2];
    u32 f3c8;
};
#pragma thumb on
extern "C" BOOL UiText_Draw(UnkObj_02066408 *o) {
    if (o->fd8 != 0) {
        if (!o->fd8->b0) {
            return FALSE;
        }
        if (!UiGroup_IsShownByAnim((W19Group_UiGroup_IsShownByAnim *)o->fd8)) {
            return FALSE;
        }
    }
    if (!o->b0) {
        return FALSE;
    }
    if (o->fcc != 0) {
        if (o->f11c == 0 && o->f120->text == 0) {
            return FALSE;
        }
        {
            UnkBuf_02066408 s;
            UnkSrc_02066408 *saved = 0;
            char *savedStr;
            u32 t;
            s.buf[0] = 0;
            s.p = 0;
            if (o->f11c == 0 && o->f120->text == 0) {
                return FALSE;
            }
            if (o->f11c != 0) {
                savedStr = (char *)o->f120->text;
                saved = o->f11c;
                s.p = s.buf;
                o->f11c->Get(&s);
                o->f11c = 0;
                o->f120->text = s.p;
                t = UiText_HashString(s.p);
                if (t != o->f3c8) {
                    o->b4 = 1;
                }
                o->f3c8 = t;
            }
            if (!o->b4 && o->f3c4 != 0) {
                UiDevice_CallDisplayList((s32)o->f124, o->f3c4, o->v32());
            } else {
                ((void (*)(u8 *, UnkObj_02066408 *, UiTextDef *, UnkSrc_02066408 *, UnkObj_02066408 *, u8 *, u16 *))UiRenderer_DrawText)((u8 *)o + 0x30, o->fd8, o->f120, o->f11c, o, o->f124, &o->f3c4);
            }
            if (saved != 0) {
                o->f11c = saved;
                o->f120->text = savedStr;
            }
            o->b4 = 0;
            return TRUE;
        }
    }
    return FALSE;
}
#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

s32 UiText_GetLayer(s32 p0) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x38);
}

s32 UiText_GetSize(void) {
    return 0x3cc;
}

s32 UiText_SetString(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x18);
    s32 t1 = ((s32 (*)(...))UiStringTable_FindString)((*(u32 *)((u8 *)p0 + 0xdc) + 0x2a4), p1, *(u32 *)((u8 *)p0 + 0xdc));
    *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x18) = t1;
    s32 t2 = *(u32 *)((u8 *)p0 + 0x120);
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x18) == 0) {
        *(u32 *)((u8 *)t2 + 0x18) = t0;
        return 0;
    }
    *(u8 *)((u8 *)p0 + 0xce) = (*(u8 *)((u8 *)p0 + 0xce) | 0x10);
    *(u32 *)((u8 *)p0 + 0x11c) = 0;
    *(u32 *)((u8 *)p0 + 0x3c8) = 0;
    return 1;
}

s32 UiText_SetStringFromPackage(s32 p0, s32 p1, s32 p2) {
    s32 t0 = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x18);
    s32 t1 = ((s32 (*)(...))UiStringTable_FindString)(((u8 *)p2 + 0x2a4), p1);
    *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x18) = t1;
    s32 t2 = *(u32 *)((u8 *)p0 + 0x120);
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x120) + 0x18) == 0) {
        *(u32 *)((u8 *)t2 + 0x18) = t0;
        return 0;
    }
    *(u8 *)((u8 *)p0 + 0xce) = (*(u8 *)((u8 *)p0 + 0xce) | 0x10);
    *(u32 *)((u8 *)p0 + 0x11c) = 0;
    *(u32 *)((u8 *)p0 + 0x3c8) = 0;
    return 1;
}

#pragma thumb reset

#pragma optimize_for_size on
struct UnkSrc_02066600 {
    virtual void v0(char **out);
};
struct UnkObj_02066600_UiText_GetLineWidth {
    u8 pad0[0x11c];
    UnkSrc_02066600 *f11c;
    UiTextDef *f120;
};
#pragma thumb on
extern "C" u32 UiText_GetLineWidth(UnkObj_02066600_UiText_GetLineWidth *o) {
    char buf[0x400];
    char *p;
    if (o->f11c != 0) {
        p = buf;
        o->f11c->v0(&p);
        Text_Utf8ToUtf16(sMeasureText, (const s8 *)p);
    } else {
        Text_Utf8ToUtf16(sMeasureText, (const s8 *)o->f120->text);
    }
    return UiFontList_GetLineWidth(gUiFonts, o->f120->font, sMeasureText);
}
#pragma thumb reset

/* Polymorphic object family at 0x0206353c..0x02065fc4 (bitfield flags at +0xce,
 * list node at +0x24 linked into gUiSceneManager). Slot N = byte offset N*4. */

struct UnkSrc_02066654 {
    W20_VTABLE
};

struct UnkObj_02066654 {
    W20_VTABLE
    u8 pad4[0x30 - 4];
    UnkXform_02066654 f30;
    u8 pad[0xce - 0x30 - sizeof(UnkXform_02066654)];
    u8 b0 : 1;
    u8 b1 : 7;
    u8 padcf;
    u8 padd0[8];
    u8 *fd8;
    u8 paddc[0x11c - 0xdc];
    UnkSrc_02066654 *f11c;
    UiTextDef *f120;
};

extern "C" void Mtx43_TransformVec4(UnkVec_02066654 *a, s32 *m, UnkVec_02066654 *b);

#pragma thumb on
#pragma always_inline on
static inline void Copy_02066654(UnkPt_02066654 *d, const UnkPt_02066654 *s) {
    *d = *s;
}

static inline void SetOut_02066654(UnkOut_02066654 *out, UnkPt_02066654 *mn, UnkPt_02066654 *mx) {
    out->v[0] = mn->a[0];
    out->v[1] = mn->a[1];
    out->v[4] = mx->a[0];
    out->v[5] = mx->a[1];
    out->v[2] = mx->a[0];
    out->v[3] = *(volatile s32 *)&mn->a[1];
    out->v[6] = *(volatile s32 *)&mn->a[0];
    out->v[7] = mx->a[1];
}

extern "C" void UiText_GetBounds(UnkObj_02066654 *o, UnkOut_02066654 *out) {
    u16 buf[0x200];
    s32 m[12];
    UnkVec_02066654 v[4];
    UnkStr_02066654 str;
    UnkPt_02066654 mn;
    UnkPt_02066654 mx;
    UnkXform_02066654 *xf;
    UiFont *font;
    s32 y;
    u16 *p;
    if (o->f11c != 0) {
        str.p = buf;
        o->f11c->v00(&str);
        Text_Utf8ToUtf16(sMeasureText, (const s8 *)str.p);
    } else {
        Text_Utf8ToUtf16(sMeasureText, (const s8 *)o->f120->text);
    }
    xf = &o->f30;
    UiRenderer_BuildMatrix(m, (UnkXform_02067c40 *)xf, o->f120->pivotX, o->f120->pivotY);
    m[0] = FX_Mul_UiText(m[0], xf->f14);
    m[1] = FX_Mul_UiText(m[1], xf->f14);
    m[3] = FX_Mul_UiText(m[3], xf->f18);
    m[4] = FX_Mul_UiText(m[4], xf->f18);
    if (o->fd8 != 0) {
        Mtx43_Concat((s32)m, (s32)m, (s32)(o->fd8 + 0x124));
    }
    p = sMeasureText;
    font = o->f120->font;
    y = -o->f120->pivotY;
    Copy_02066654(&mn, &kUiScreenSize);
    __clear(&mx, 8);
    if (font != 0 && p != 0) {
        if (*p == 0) {
            return;
        }
        while (*p != 0) {
            u32 n = UiRenderer_GetLineLength(p);
            s32 x;
            u32 i;
            UiGlyph *g;
            u32 j;
            s32 yy;
            UiTextDef *rec = o->f120;
            x = -rec->pivotX << 8;
            switch (rec->align) {
            case 1:
                x -= UiFontList_GetLineWidth(gUiFonts, font, p) / 2;
                break;
            case 2:
                x -= UiFontList_GetLineWidth(gUiFonts, font, p);
                break;
            }
            i = 0;
            yy = y << 12;
            for (; i < n; i++, p++) {
                g = UiFontList_GetGlyph(gUiFonts, font, *p);
                if (g != 0) {
                    if (g->hasImage != 0) {
                        s32 xx = x;
                        s32 x0;
                        s32 x1;
                        s32 y0;
                        s32 h;
                        if (i != 0) {
                            xx = x + UiFontList_GetKerning(gUiFonts, (W19GlyphTbl *)font, p[-1], p[0]);
                        }
                        x0 = (xx + g->offsetX) << 12;
                        h = g->height << 12;
                        y0 = yy + (-g->ascent << 12);
                        x1 = x0 + (g->width << 12);
                        v[0].x = x0;
                        v[0].y = y0;
                        v[0].z = 0x1000;
                        v[0].w = 0x1000;
                        v[1].x = x1;
                        v[1].y = y0;
                        v[1].z = 0x1000;
                        v[1].w = 0x1000;
                        v[2].x = x1;
                        v[2].y = y0 + h;
                        v[2].z = 0x1000;
                        v[2].w = 0x1000;
                        v[3].x = x0;
                        v[3].y = y0 + h;
                        v[3].z = 0x1000;
                        v[3].w = 0x1000;
                        for (j = 0; j < 4; j++) {
                            Mtx43_TransformVec4(&v[j], m, &v[j]);
                            v[j].x >>= 12;
                            v[j].y >>= 12;
                            if (v[j].x < mn.a[0]) {
                                mn.a[0] = v[j].x;
                            }
                            if (v[j].y < mn.a[1]) {
                                mn.a[1] = v[j].y;
                            }
                            if (v[j].x > mx.a[0]) {
                                mx.a[0] = v[j].x;
                            }
                            if (v[j].y > mx.a[1]) {
                                mx.a[1] = v[j].y;
                            }
                        }
                    }
                    x += g->advance;
                }
            }
            if (*p != 0) {
                p++;
            }
            y += font->lineHeight;
        }
    }
    SetOut_02066654(out, &mn, &mx);
    out->f20 = o->b0;
    out->f22 = o->f120->layer;
}

#pragma thumb reset
#pragma optimize_for_size reset
#pragma always_inline reset

#pragma optimize_for_size on
#pragma thumb on

extern "C" s32 FX_Mul_UiText(s32 a, s32 b) {
    return (s32)(((u64)(s64)a * (u64)(s64)b + 0x800ULL) >> 12);
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

s32 UiText_GetDef(s32 p0) {
    return *(u32 *)((u8 *)p0 + 0x120);
}

#pragma thumb reset

