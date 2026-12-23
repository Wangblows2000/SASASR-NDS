// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
// bss: 0x0211aea8-0x0211aeb4
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiRenderer.h"
#include "engine/Graphics/Ui/UiDevice.h"
#include "engine/Graphics/Ui/UiKeyframeTrack.h"
#include "engine/Graphics/Ui/UiResourceHandlers.h"
#include "engine/Graphics/Ui/UiTextureList.h"
#include "engine/Math/UiMath.h"
#include "libs/Runtime/nitro/clear.h"

typedef struct UnkPt_02067d3c UnkPt_02067d3c;

struct UnkPt_02067d3c {
    s32 x;
    s32 y;
};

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

struct UnkSrc_02067d3c {
    W20_VTABLE
};

UiRenderState sUiRenderState;

extern "C" {
void Mtx43_TransformPoint2D(UnkPt_02067d3c *a, s32 *m, UnkPt_02067d3c *b);
}

#pragma always_inline on
static inline s32 FxMul_02067d3c(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}

extern "C" void UiRenderer_DrawTexture(const UnkXform_02067d3c *a, const UnkParent_02067d3c *p, UnkSrc_02067d3c *src, u32 e, u16 *f) {
    UnkPt_02067d3c pts[4];
    s32 m[12];
    u32 uv[4];
    UiVertex vtx[4];
    s32 z;
    s32 sx;
    s32 y0;
    s32 w;
    UiTextureDef *info;
    s32 ox;
    s32 alpha;
    u16 color;
    s32 oy;
    UiTextureEntry *tex;
    s32 y1;
    s32 h;
    s32 x0;
    s32 x1;
    UiKeyframeTrack *rc;
    s32 r;
    s32 g;
    s32 b;
    s32 i;
    u8 al;
    u8 cr;
    u8 cg;
    u8 cb;

    info = (UiTextureDef *)src->v31();
    tex = info->texture;
    al = a->fb;
    if (tex == 0) {
        return;
    }
    cr = a->f8;
    cg = a->f9;
    cb = a->fa;
    if (p != 0) {
        r = ((s32 (*)(u8, u8))UiRenderer_MulColorTo5Bit)(a->f8, p->f38);
        g = ((s32 (*)(u8, u8))UiRenderer_MulColorTo5Bit)(a->f9, p->f39);
        b = ((s32 (*)(u8, u8))UiRenderer_MulColorTo5Bit)(a->fa, p->f3a);
        color = r | (g << 5) | (b << 10);
        alpha = ((s32 (*)(u8, u8))UiRenderer_MulColorTo5Bit)(a->fb, p->f3b);
    } else {
        color = (u16)(cr * 31 / 255 | ((cg * 31 / 255) << 5) | ((cb * 31 / 255) << 10));
        alpha = al * 31 / 255;
    }
    if (alpha == 0) {
        return;
    }
    rc = info->track;
    w = ((rc->width << 8) + 0x800) & ~0xfff;
    h = ((rc->height * 0xc0) + 0x800) & ~0xfff;
    ox = info->pivotX << 8;
    sx = a->f14;
    oy = info->pivotY * 0xc0;
    if (sx == 0x1000) {
        x0 = -ox;
        x1 = w - ox;
    } else {
        ox = FxMul_02067d3c(ox, sx);
        x1 = FxMul_02067d3c(w, sx) - ox;
        x0 = -ox;
    }
    if (a->f18 == 0x1000) {
        y0 = -oy;
        y1 = h - oy;
    } else {
        oy = FxMul_02067d3c(oy, a->f18);
        y1 = FxMul_02067d3c(h, a->f18) - oy;
        y0 = -oy;
    }
    pts[0].x = x0;
    pts[0].y = y0;
    pts[1].x = x1;
    pts[1].y = y0;
    pts[2].x = x1;
    pts[2].y = y1;
    pts[3].x = x0;
    pts[3].y = y1;
    UiRenderer_BuildMatrix(m, (UnkXform_02067c40 *)a, info->pivotX, info->pivotY);
    if (p != 0) {
        if (UiRenderer_IsTranslationOnly((const s32 *)p->f124)) {
            s32 ty;
            s32 tx;
            tx = *(volatile s32 *)&m[9] + p->f148;
            ty = *(volatile s32 *)&m[10] + p->f14c;
            m[9] = tx;
            m[10] = ty;
        } else {
            Mtx43_Concat((s32)m, (s32)m, (s32)p->f124);
        }
    }
    if (UiRenderer_IsTranslationOnly(m)) {
        pts[0].x += m[9];
        pts[0].y += m[10];
        pts[1].x += m[9];
        pts[1].y += m[10];
        pts[2].x += m[9];
        pts[2].y += m[10];
        pts[3].x += m[9];
        pts[3].y += m[10];
    } else {
        for (i = 0; i < 4; i++) {
            Mtx43_TransformPoint2D(&pts[i], m, &pts[i]);
        }
    }
    __clear(uv, sizeof(uv));
    uv[1] = (u16)(s16)(tex->width << 4);
    uv[2] = (u16)(s16)(tex->width << 4) | ((u16)(s16)(tex->height << 4) << 16);
    uv[3] = (u16)(s16)(tex->height << 4) << 16;
    z = sUiRenderState.vertexZ;
    for (i = 0; i < 4; i++) {
        if (tex->key == 0x627b067e) {
            vtx[i].x = pts[i].x >> 8;
            vtx[i].y = pts[i].y >> 8;
        } else {
            vtx[i].x = (pts[i].x + 0x800) >> 8;
            vtx[i].y = (pts[i].y + 0x800) >> 8;
        }
        vtx[i].z = (s16)z;
        vtx[i].color = color;
        vtx[i].uv = uv[i];
    }
    *f = 0;
    ((void (*)(void *))UiDevice_BeginObject)((void *)src->v32());
    UiDevice_DrawQuad((UnkStruct_020691d8 *)vtx, alpha, 1, (u32)tex, (u32 *)e, f);
    gUiDevice_polygonId = (gUiDevice_polygonId + 1) & 0x3f;
}
