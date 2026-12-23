#include <nitro/types.h>

typedef struct {
    fx32 m00, m01, m10, m11;
} UnkMtx22_020ce454;

/* write one 2D affine background register block (PA/PB, PC/PD, X, Y) */
void G2x_SetBGyAffine_(u32 addr, const UnkMtx22_020ce454 *m, int cx, int cy, int x, int y)
{
    fx32 dx;
    fx32 tx;
    fx32 ty;

    *(u32 *)(addr + 0) = (u32)((u16)(s16)(m->m00 >> 4) | (u16)(s16)(m->m01 >> 4) << 16);
    *(u32 *)(addr + 4) = (u32)((u16)(s16)(m->m10 >> 4) | (u16)(s16)(m->m11 >> 4) << 16);
    dx = x - cx;
    ty = (cy << 12) + (m->m10 * dx + m->m11 * (y - cy));
    tx = (cx << 12) + (m->m00 * dx + m->m01 * (y - cy));
    *(s32 *)(addr + 8) = tx >> 4;
    *(s32 *)(addr + 12) = ty >> 4;
}
