#include <nitro/types.h>

#pragma thumb on
#pragma opt_dead_assignments off

typedef union {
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
} UnkOam01_020c3dc4;

typedef union {
    u32 attr23;
    struct {
        u32 charName : 10;
        u32 priority : 2;
        u32 cParam : 4;
        u32 attr3 : 16;
    } b;
} UnkOam23_020c3dc4;

typedef struct {
    UnkOam01_020c3dc4 a01;
    UnkOam23_020c3dc4 a23;
} UnkOam_020c3dc4;

typedef struct {
    u16 attr0;
    u16 attr1;
    u16 attr2;
} UnkSrcOam_020c3dc4;

typedef struct {
    u16 n;
    u16 pad;
    UnkSrcOam_020c3dc4 *oams;
} UnkCell_020c3dc4;

typedef struct {
    s32 x;
    s32 y;
} UnkVec2_020c3dc4;

typedef struct {
    s32 _00;
    s32 _01;
    s32 _10;
    s32 _11;
} UnkMtx_020c3dc4;

typedef struct {
    UnkMtx_020c3dc4 m;
    u16 idx[4][2];
} UnkCache_020c3dc4;

typedef struct {
    UnkMtx_020c3dc4 m;
    UnkVec2_020c3dc4 pos;
} UnkView_020c3dc4;

typedef struct UnkRnd_020c3dc4 UnkRnd_020c3dc4;

typedef BOOL (*UnkDrawFn_020c3dc4)(UnkOam_020c3dc4 *oam, u16 aff, BOOL dbl);
typedef u16 (*UnkAffFn_020c3dc4)(const UnkMtx_020c3dc4 *m);

struct UnkRnd_020c3dc4 {
    u8 pad0[0x10];
    u32 charBase;
    u8 pad14[0x1c - 0x14];
    UnkDrawFn_020c3dc4 draw;
    UnkAffFn_020c3dc4 aff;
    u32 flip;
    UnkCache_020c3dc4 *cache;
    UnkView_020c3dc4 *view;
    BOOL ok;
    u8 pad34[4];
    UnkOam_020c3dc4 oam;
};

typedef void (*UnkCbFn_020c3dc4)(UnkRnd_020c3dc4 *r, const UnkCell_020c3dc4 *cell, u16 idx);

typedef struct {
    UnkVec2_020c3dc4 pos;
    u8 pad8[0x14 - 0x8];
    s32 surface;
    u8 pad18[0x20 - 0x18];
    UnkCbFn_020c3dc4 pre;
    UnkCbFn_020c3dc4 post;
} UnkCbs_020c3dc4;

extern UnkRnd_020c3dc4 *pTheInstance_;
extern UnkView_020c3dc4 mtxIdentity_;
extern const u16 NNSi_objSizeWTbl[3][4];
extern const u16 NNSi_objSizeHTbl[3][4];
BOOL NNS_G2dIsRndCoreFlipH(UnkRnd_020c3dc4 *r);
BOOL NNS_G2dIsRndCoreFlipV(UnkRnd_020c3dc4 *r);
void DoAffineTransforme_(const UnkMtx_020c3dc4 *m, UnkOam_020c3dc4 *oam, UnkVec2_020c3dc4 *pos);

static inline BOOL UseAff_020c3dc4(const UnkRnd_020c3dc4 *r)
{
    return (r->flip == 0 && r->cache != NULL) ? TRUE : FALSE;
}

static inline u16 GetIdx_020c3dc4(const UnkCache_020c3dc4 *c, u32 flip, s32 surface)
{
    return c->idx[flip][surface - 1];
}

static inline void SetIdx_020c3dc4(UnkCache_020c3dc4 *c, u32 flip, s32 surface, u16 aff)
{
    c->idx[flip][surface - 1] = aff;
}

static inline u16 Lookup_020c3dc4(UnkRnd_020c3dc4 *r, UnkCbs_020c3dc4 *cbs, u32 flip)
{
    UnkMtx_020c3dc4 m;
    UnkCache_020c3dc4 *c = r->cache;
    u16 aff = GetIdx_020c3dc4(c, flip, cbs->surface);
    if (aff == 0xffff) {
        if (flip == 0) {
            aff = r->aff(&c->m);
        } else {
            m = c->m;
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
        SetIdx_020c3dc4(c, flip, cbs->surface, aff);
    }
    return aff;
}

void DrawCellToSurface2D_(UnkCbs_020c3dc4 *cbs, const UnkCell_020c3dc4 *cell)
{
    UnkRnd_020c3dc4 *r0 = pTheInstance_;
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
    d.x -= cbs->pos.x;
    d.y -= cbs->pos.y;
    base = pTheInstance_->charBase;
    useAff = UseAff_020c3dc4(pTheInstance_);
    oam = &r0->oam;
    for (i = 0; i < cell->n; i++) {
        pTheInstance_->ok = TRUE;
        {
            const UnkSrcOam_020c3dc4 *src = &cell->oams[i];
            ((u16 *)oam)[0] = src->attr0;
            ((u16 *)oam)[1] = src->attr1;
            ((u16 *)oam)[2] = src->attr2;
        }
        if (cbs->pre != 0) {
            cbs->pre(pTheInstance_, cell, i);
        }
        if (pTheInstance_->ok) {
            oam->a23.b.charName += base;
            if (useAff) {
                aff = Lookup_020c3dc4(pTheInstance_, cbs, (oam->a01.b.vFlip << 1) | oam->a01.b.hFlip);
                v2._00 = view->m._00;
                v2._01 = view->m._01;
                v2._10 = view->m._10;
                v2._11 = view->m._11;
                DoAffineTransforme_(&v2, oam, &d);
            } else {
                aff = 0xfffe;
                if (pTheInstance_->flip) {
                    s32 shape = oam->a01.attr01 & 0xc000c000;
                    u32 h, hf;
                    hf = oam->a01.b.hFlip;
                    h = NNS_G2dIsRndCoreFlipH(pTheInstance_) ^ hf;
                    u32 vf = oam->a01.b.vFlip;
                    u32 v = NNS_G2dIsRndCoreFlipV(pTheInstance_) ^ vf;
                    u32 a = oam->a01.attr01;
                    a = (a & 0xefffffff) | (h << 28);
                    a = (a & 0xdfffffff) | (v << 29);
                    oam->a01.attr01 = a;
                    if (NNS_G2dIsRndCoreFlipH(pTheInstance_)) {
                        oam->a01.b.x = -(oam->a01.b.x + NNSi_objSizeWTbl[(shape & 0xc000) >> 14][(shape & 0xc0000000) >> 30]);
                    }
                    if (NNS_G2dIsRndCoreFlipV(pTheInstance_)) {
                        oam->a01.b.y = (u8)-(oam->a01.b.y + NNSi_objSizeHTbl[(shape & 0xc000) >> 14][(shape & 0xc0000000) >> 30]);
                    }
                }
                oam->a01.b.x += d.x >> 12;
                oam->a01.b.y += d.y >> 12;
            }
            if (pTheInstance_->draw(oam, aff, FALSE) != TRUE) {
                return;
            }
            if (cbs->post != 0) {
                cbs->post(pTheInstance_, cell, i);
            }
        }
    }
}

#pragma thumb reset
