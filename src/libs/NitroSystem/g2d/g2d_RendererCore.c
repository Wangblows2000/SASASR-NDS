#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_RendererCore.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSystem/g2d/g2d_Renderer.h"
#include "libs/NitroSystem/g2d/g2d_Screen.h"
#include "libs/NitroSystem/g2d/types.h"

typedef union UnkOam01_020c3dc4 UnkOam01_020c3dc4;
typedef union UnkOam23_020c3dc4 UnkOam23_020c3dc4;
typedef struct UnkOam_020c3dc4 UnkOam_020c3dc4;
typedef struct UnkRnd_020c3dc4 UnkRnd_020c3dc4;

union UnkOam01_020c3dc4 {
    u32 attr01;
    struct {
        u32 y : 8;
        u32 rsMode : 2;
        u32 objMode : 2;
        u32 mosaic : 1;
        u32 colorMode : 1;
        u32 shape : 2;
        u32 x : 9;
        u32 rsParam : 3;
        u32 hFlip : 1;
        u32 vFlip : 1;
        u32 size : 2;
    } b;
};

union UnkOam23_020c3dc4 {
    u32 attr23;
    struct {
        u32 charName : 10;
        u32 priority : 2;
        u32 cParam : 4;
        u32 attr3 : 16;
    } b;
};

struct UnkOam_020c3dc4 {
    UnkOam01_020c3dc4 a01;
    UnkOam23_020c3dc4 a23;
};

typedef BOOL (*UnkDrawFn_020c3dc4)(UnkOam_020c3dc4 *oam, u16 aff, BOOL dbl);

typedef u16 (*UnkAffFn_020c3dc4)(const UnkMtx_020c3dc4 *m);

struct UnkRnd_020c3dc4 {
    u8 pad0[0x10];
    u32 charBase;
    u8 pad14[0x1c - 0x14];
    UnkDrawFn_020c3dc4 draw;
    UnkAffFn_020c3dc4 aff;
    u32 flip;
    NNSG2dRndCore2DMtxCache *cache;
    UnkView_020c3dc4 *view;
    BOOL ok;
    u8 pad34[4];
    UnkOam_020c3dc4 oam;
};

#pragma thumb on

static inline u32 GetRS_020c3b8c(u32 attr)
{
    u32 rs = attr & 0x300;
    if (rs != 0x100 && rs != 0x300) {
        rs |= attr & 0x30000000;
    }
    return rs;
}

static inline BOOL IsDouble_020c3b8c(u32 rs)
{
    return (BOOL)(rs == 0x300 ? 1 : 0);
}

static inline void MulVec22_020c3b8c(const Mtx22_020c3b8c *m, const NNSG2dTextRect *src, NNSG2dTextRect *dst)
{
    NNSG2dTextRect tmp;
    NNSG2dTextRect *d = (src == dst) ? &tmp : dst;

    d->width = (fx32)(((u64)(s64)m->_10 * (u64)(s64)src->height + 0x1000ULL + (u64)(s64)m->_00 * (u64)(s64)src->width) >> 12);
    d->height = (fx32)(((u64)(s64)m->_11 * (u64)(s64)src->height + 0x1000ULL + (u64)(s64)m->_01 * (u64)(s64)src->width) >> 12);
    if (d == &tmp) {
        *dst = tmp;
    }
}

/* rsParam is always 0 here, so both arms compile to the same code and are merged late. */
static inline void SetEffect_020c3b8c(u32 *oam, u32 eff, s32 rsParam)
{
    if (eff != 0x100) {
        u32 attr = *oam;
        attr &= 0xc1fffcff;
        attr |= eff;
        *oam = attr;
    } else {
        u32 attr = *oam;
        attr &= 0xc1fffcff;
        attr |= eff | (rsParam << 25);
        *oam = attr;
    }
}

void DoAffineTransforme_(Mtx22_020c3b8c *m, u32 *oam, NNSG2dTextRect *pos)
{
    NNSG2dTextRect p;

    {
        s16 x, y;
        x = (s16)((*oam & 0x01ff0000) >> 16);
        if (x > 0xff) {
            x = (s16)(x | 0xff00);
        }
        p.width = x << 12;
        y = (s16)(*oam & 0xff);
        if (y > 0x7f) {
            y = (s16)(y | 0xff00);
        }
        p.height = y << 12;
    }
    if (GetRS_020c3b8c(*oam) == 0x300) {
        s32 shape = *oam & 0xc000c000;
        p.width += NNSi_objSizeWTbl[(shape & 0xc000) >> 14][(shape & 0xc0000000) >> 30] << 11;
        p.height += NNSi_objSizeHTbl[(shape & 0xc000) >> 14][(shape & 0xc0000000) >> 30] << 11;
    }
    MulVec22_020c3b8c(m, &p, &p);
    if (pTheInstance_->affineOverwriteMode != 0) {
        SetEffect_020c3b8c(oam, pTheInstance_->affineOverwriteMode == 2 ? 0x300 : 0x100, 0);
    }
    {
        u32 attr = *oam;
        u32 rs = GetRS_020c3b8c(attr);
        int w, h;
        fx32 hw, hh;
        s32 shape = attr & 0xc000c000;
        w = NNSi_objSizeWTbl[(shape & 0xc000) >> 14][(shape & 0xc0000000) >> 30] >> 1;
        h = NNSi_objSizeHTbl[(shape & 0xc000) >> 14][(shape & 0xc0000000) >> 30] >> 1;
        hw = w << 12;
        p.width += (w * -0x1000 + m->_00 * w) + m->_10 * h;
        hh = h << 12;
        p.height += (h * -0x1000 + m->_01 * w) + m->_11 * h;
        if (IsDouble_020c3b8c(rs)) {
            p.width -= hw;
            p.height -= hh;
        }
    }
    p.width += pos->width;
    p.height += pos->height;
    *oam = (*oam & 0xfe00ff00) | ((p.height >> 12) & 0xff) | (((p.width >> 12) & 0x1ff) << 16);
}

#pragma opt_dead_assignments off

static inline BOOL UseAff_020c3dc4(const UnkRnd_020c3dc4 *r)
{
    return (r->flip == 0 && r->cache != NULL) ? TRUE : FALSE;
}

static inline u16 GetIdx_020c3dc4(const NNSG2dRndCore2DMtxCache *c, u32 flip, s32 surface)
{
    return c->affineIndex[flip][surface - 1];
}

static inline void SetIdx_020c3dc4(NNSG2dRndCore2DMtxCache *c, u32 flip, s32 surface, u16 aff)
{
    c->affineIndex[flip][surface - 1] = aff;
}

static inline u16 Lookup_020c3dc4(UnkRnd_020c3dc4 *r, NNSG2dRndCoreSurface *cbs, u32 flip)
{
    UnkMtx_020c3dc4 m;
    NNSG2dRndCore2DMtxCache *c = r->cache;
    u16 aff = GetIdx_020c3dc4(c, flip, cbs->type);
    if (aff == 0xffff) {
        if (flip == 0) {
            aff = r->aff(&(*(UnkMtx_020c3dc4 *)&c->m22));
        } else {
            m = (*(UnkMtx_020c3dc4 *)&c->m22);
            if (flip & 1) {
                m._00 = -m._00;
                m._01 = -m._01;
            }
            if (flip & 2) {
                m._10 = -m._10;
                m._11 = -m._11;
            }
            aff = r->aff(&m);
        }
        SetIdx_020c3dc4(c, flip, cbs->type, aff);
    }
    return aff;
}

void DrawCellToSurface2D_(NNSG2dRndCoreSurface *cbs, const UnkCell_020c3dc4 *cell)
{
    UnkRnd_020c3dc4 *r0 = (*(UnkRnd_020c3dc4 * *)&pTheInstance_);
    UnkMtx_020c3dc4 v2;
    UnkVec2_020c3dc4 d;
    UnkOam_020c3dc4 *oam;
    u32 base;
    u16 i;
    u16 aff;
    UnkView_020c3dc4 *view;
    BOOL useAff;

    view = r0->view != NULL ? r0->view : &mtxIdentity_;
    d.x = view->pos.x;
    d.y = view->pos.y;
    d.x -= (*(UnkVec2_020c3dc4 *)&cbs->viewRect).x;
    d.y -= (*(UnkVec2_020c3dc4 *)&cbs->viewRect).y;
    base = (*(UnkRnd_020c3dc4 * *)&pTheInstance_)->charBase;
    useAff = UseAff_020c3dc4((*(UnkRnd_020c3dc4 * *)&pTheInstance_));
    oam = &r0->oam;
    for (i = 0; i < cell->n; i++) {
        (*(UnkRnd_020c3dc4 * *)&pTheInstance_)->ok = TRUE;
        {
            const BGSizeEntry *src = &cell->oams[i];
            ((u16 *)oam)[0] = src->width;
            ((u16 *)oam)[1] = src->height;
            ((u16 *)oam)[2] = src->sizeCode;
        }
        if (cbs->pBeforeDrawOamBackFunc != 0) {
            cbs->pBeforeDrawOamBackFunc((NNSG2dRndCoreInstance *)(*(UnkRnd_020c3dc4 * *)&pTheInstance_), (const NNSG2dCellData *)cell, i);
        }
        if ((*(UnkRnd_020c3dc4 * *)&pTheInstance_)->ok) {
            oam->a23.b.charName += base;
            if (useAff) {
                aff = Lookup_020c3dc4((*(UnkRnd_020c3dc4 * *)&pTheInstance_), cbs, (oam->a01.b.vFlip << 1) | oam->a01.b.hFlip);
                v2._00 = view->m._00;
                v2._01 = view->m._01;
                v2._10 = view->m._10;
                v2._11 = view->m._11;
                DoAffineTransforme_((Mtx22_020c3b8c *)&v2, (u32 *)oam, (NNSG2dTextRect *)&d);
            } else {
                aff = 0xfffe;
                if ((*(UnkRnd_020c3dc4 * *)&pTheInstance_)->flip) {
                    s32 shape = oam->a01.attr01 & 0xc000c000;
                    u32 h, hf;
                    hf = oam->a01.b.hFlip;
                    h = NNS_G2dIsRndCoreFlipH((NNSG2dRndCoreInstance *)(*(UnkRnd_020c3dc4 * *)&pTheInstance_)) ^ hf;
                    u32 vf = oam->a01.b.vFlip;
                    u32 v = NNS_G2dIsRndCoreFlipV((u8 *)(*(UnkRnd_020c3dc4 * *)&pTheInstance_)) ^ vf;
                    u32 a = oam->a01.attr01;
                    a = (a & 0xefffffff) | (h << 28);
                    a = (a & 0xdfffffff) | (v << 29);
                    oam->a01.attr01 = a;
                    if (NNS_G2dIsRndCoreFlipH((NNSG2dRndCoreInstance *)(*(UnkRnd_020c3dc4 * *)&pTheInstance_))) {
                        oam->a01.b.x = -(oam->a01.b.x + NNSi_objSizeWTbl[(shape & 0xc000) >> 14][(shape & 0xc0000000) >> 30]);
                    }
                    if (NNS_G2dIsRndCoreFlipV((u8 *)(*(UnkRnd_020c3dc4 * *)&pTheInstance_))) {
                        oam->a01.b.y = (u8)-(oam->a01.b.y + NNSi_objSizeHTbl[(shape & 0xc000) >> 14][(shape & 0xc0000000) >> 30]);
                    }
                }
                oam->a01.b.x += d.x >> 12;
                oam->a01.b.y += d.y >> 12;
            }
            if ((*(UnkRnd_020c3dc4 * *)&pTheInstance_)->draw(oam, aff, FALSE) != TRUE) {
                return;
            }
            if (cbs->pAfterDrawOamBackFunc != 0) {
                cbs->pAfterDrawOamBackFunc((NNSG2dRndCoreInstance *)(*(UnkRnd_020c3dc4 * *)&pTheInstance_), (const NNSG2dCellData *)cell, i);
            }
        }
    }
}

#pragma thumb reset
#pragma opt_dead_assignments reset

