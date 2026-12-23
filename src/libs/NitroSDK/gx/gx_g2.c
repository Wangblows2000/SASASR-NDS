#include <nitro/types.h>
#include "libs/NitroSDK/gx/gx_g2.h"
#include "libs/NitroSDK/fx/fx_cp.h"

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

#pragma thumb on
void G2x_SetBlendAlpha_(u32 *p, u32 a, u32 b, u32 c, u32 d) {
    *p = (0x40 | a | (b << 8)) | (((d << 8) | c) << 16);
}

void G2x_SetBlendBrightness_(u8 *p0, s32 p1, s32 p2) {
    if ((s32)p2 < 0) {
        *(u16 *)p0 = ((s32)p1 | 0xc0);
        *(u16 *)((u8 *)p0 + 0x4) = -(s32)p2;
        return;
    }
    *(u16 *)p0 = ((s32)p1 | 0x80);
    *(u16 *)((u8 *)p0 + 0x4) = p2;
}

void G2x_SetBlendBrightnessExt_(UnkStruct_020ce52c *p, s32 x, s32 y, s32 z, s32 w, s32 v) {
    p->b = z | (w << 8);
    if (v < 0) {
        p->a = (x | 0xc0) | (y << 8);
        p->c = -v;
        return;
    }
    p->a = (x | 0x80) | (y << 8);
    p->c = v;
}

void G2x_ChangeBlendBrightness_(u8 *p0, s32 p1) {
    s32 t0 = *(u16 *)p0;
    if ((s32)p1 < 0) {
        if ((t0 & 0xc0) == 0x80) {
            *(u16 *)p0 = ((t0 & ~0xc0) | 0xc0);
        }
        *(u16 *)((u8 *)p0 + 0x4) = -(s32)p1;
        return;
    }
    if ((0xc0 & t0) == 0xc0) {
        *(u16 *)p0 = ((t0 & ~0xc0) | 0x80);
    }
    *(u16 *)((u8 *)p0 + 0x4) = p1;
}

#pragma thumb reset

