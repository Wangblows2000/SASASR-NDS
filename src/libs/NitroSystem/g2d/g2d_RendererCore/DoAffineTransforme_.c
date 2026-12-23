#include <nitro/types.h>

typedef struct {
    fx32 _00;
    fx32 _01;
    fx32 _10;
    fx32 _11;
} Mtx22_020c3b8c;

typedef struct {
    fx32 x;
    fx32 y;
} Vec2_020c3b8c;

typedef struct {
    u8 pad0[4];
    s32 mode;
} Rnd_020c3b8c;

extern const u16 NNSi_objSizeWTbl[3][4];
extern const u16 NNSi_objSizeHTbl[3][4];
extern Rnd_020c3b8c *pTheInstance_;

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

static inline void MulVec22_020c3b8c(const Mtx22_020c3b8c *m, const Vec2_020c3b8c *src, Vec2_020c3b8c *dst)
{
    Vec2_020c3b8c tmp;
    Vec2_020c3b8c *d = (src == dst) ? &tmp : dst;

    d->x = (fx32)(((u64)(s64)m->_10 * (u64)(s64)src->y + 0x1000ULL + (u64)(s64)m->_00 * (u64)(s64)src->x) >> 12);
    d->y = (fx32)(((u64)(s64)m->_11 * (u64)(s64)src->y + 0x1000ULL + (u64)(s64)m->_01 * (u64)(s64)src->x) >> 12);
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

void DoAffineTransforme_(Mtx22_020c3b8c *m, u32 *oam, Vec2_020c3b8c *pos)
{
    Vec2_020c3b8c p;

    {
        s16 x, y;
        x = (s16)((*oam & 0x01ff0000) >> 16);
        if (x > 0xff) {
            x = (s16)(x | 0xff00);
        }
        p.x = x << 12;
        y = (s16)(*oam & 0xff);
        if (y > 0x7f) {
            y = (s16)(y | 0xff00);
        }
        p.y = y << 12;
    }
    if (GetRS_020c3b8c(*oam) == 0x300) {
        s32 shape = *oam & 0xc000c000;
        p.x += NNSi_objSizeWTbl[(shape & 0xc000) >> 14][(shape & 0xc0000000) >> 30] << 11;
        p.y += NNSi_objSizeHTbl[(shape & 0xc000) >> 14][(shape & 0xc0000000) >> 30] << 11;
    }
    MulVec22_020c3b8c(m, &p, &p);
    if (pTheInstance_->mode != 0) {
        SetEffect_020c3b8c(oam, pTheInstance_->mode == 2 ? 0x300 : 0x100, 0);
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
        p.x += (w * -0x1000 + m->_00 * w) + m->_10 * h;
        hh = h << 12;
        p.y += (h * -0x1000 + m->_01 * w) + m->_11 * h;
        if (IsDouble_020c3b8c(rs)) {
            p.x -= hw;
            p.y -= hh;
        }
    }
    p.x += pos->x;
    p.y += pos->y;
    *oam = (*oam & 0xfe00ff00) | ((p.y >> 12) & 0xff) | (((p.x >> 12) & 0x1ff) << 16);
}

#pragma thumb reset
