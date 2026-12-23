#include <nitro/types.h>
#include "engine/Graphics/ScreenFade.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Movie/Movie.h"
#include "game/HUD/Hud.h"
#include "game/Loading/LoadingScreen.h"
#include "libs/NitroSDK/gx/gx.h"
#include "libs/NitroSDK/gx/gx_g2.h"

#pragma thumb on

UnkStruct_0203c278 *ScreenFade_ctor(UnkStruct_0203c278 *p) {
    p->f4 = 1;
    p->f8 = -1;
    p->fc = -1;
    p->vt = ScreenFade_vtable;
    p->fe = 0;
    p->ff = 1;
    p->f10 = 0;
    p->f11 = 0;
    p->f13 = 0;
    p->f14 = 0x7c1f;
    p->f1c = 0;
    p->f20 = 0;
    p->f12 = 1;
    return p;
}

void ScreenFade_FadeTo(u8 *p0, s32 p1, s32 p2, s32 p3) {
    *(u16 *)((u8 *)p0 + 0x14) = p1;
    *(u32 *)((u8 *)p0 + 0x20) = ((s32)p2 << 0xc);
    *(u8 *)((u8 *)p0 + 0x11) = 1;
    *(u32 *)((u8 *)p0 + 0x18) = p3;
    *(u8 *)((u8 *)p0 + 0x10) = 0;
}

void ScreenFade_SetLevel(u8 *p0, s32 p1, s32 p2) {
    *(u16 *)((u8 *)p0 + 0x14) = p1;
    *(u32 *)((u8 *)p0 + 0x1c) = ((s32)p2 << 0xc);
    *(u8 *)((u8 *)p0 + 0x11) = 0;
}

void ScreenFade_FlashWhite(s32 p0, s32 p1) {
    s32 t0 = *(u32 *)((u8 *)&gScreenFade);
    *(u16 *)((u8 *)t0 + 0x14) = 0x7fff;
    *(u32 *)((u8 *)t0 + 0x1c) = 0x1f000;
    *(u8 *)((u8 *)t0 + 0x11) = 0;
    s32 t1 = *(u32 *)((u8 *)&gScreenFade);
    *(u32 *)((u8 *)t1 + 0x18) = p1;
    *(u16 *)((u8 *)t1 + 0x14) = 0x7fff;
    *(u32 *)((u8 *)t1 + 0x20) = 0;
    *(u8 *)((u8 *)t1 + 0x11) = 1;
    *(u8 *)((u8 *)t1 + 0x10) = 0;
    *(u8 *)((u8 *)*(u32 *)((u8 *)&gScreenFade) + 0x12) = 1;
}

void ScreenFade_Draw(ScreenFade *p, int n) {
    int i;
    if (n < 1) {
        n = 1;
    }
    if (p->isFading) {
        for (i = 0; i < n; i++) {
            if (p->level < p->target) {
                p->level += p->speed;
                if (p->level >= p->target) {
                    p->level = p->target;
                    p->isFading = 0;
                }
            } else {
                p->level -= p->speed;
                if (p->level <= p->target) {
                    p->level = p->target;
                    p->isFading = 0;
                }
            }
        }
    }
}

#pragma thumb reset

#define REG_MASTER_BRIGHT ((vu16 *)DSREG(0x0400006c))
#define REG_BLDCNT        ((vu16 *)DSREG(0x04000050))
#define REG_DB_BLDCNT     ((vu16 *)DSREG(0x04001050))

#pragma thumb on

void ScreenFade_ApplyBlend(ScreenFade *p)
{
    s32 a;
    s32 b;

    if (p->useAlphaBlend) {
        a = p->level >> 12;
        b = (p->level + 1) >> 13;
        if (p->colour == 0) {
            b = -b;
        }
        GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
        G2x_SetBlendBrightnessExt_((UnkStruct_020ce52c *)REG_BLDCNT, 0x27, 1, 0x1f - a, a, b);
        G2x_SetBlendBrightness_((u8 *)REG_DB_BLDCNT, 0x27, b);
        return;
    }
    if (p->enabled && p->level != 0 && !p->suppress) {
        if (p->colour == 0) {
            GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -((p->level >> 12) / 2 + 1));
            G2x_SetBlendBrightness_((u8 *)REG_DB_BLDCNT, 0x3f, -((p->level >> 12) / 2 + 1));
        } else {
            GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, (p->level >> 12) / 2 + 1);
            G2x_SetBlendBrightness_((u8 *)REG_DB_BLDCNT, 0x3f, (p->level >> 12) / 2 + 1);
        }
    } else {
        GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
        G2x_SetBlendBrightness_((u8 *)REG_DB_BLDCNT, 0x3f, 0);
    }
    G2x_SetBlendBrightnessExt_((UnkStruct_020ce52c *)REG_BLDCNT, 0, 0, 0x1f, 0, 0);
}

s32 ScreenFade_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)Drawable_vtable;
    RenderList_Remove((RenderList *)*(u32 *)((u8 *)&gRenderList), (Drawable *)p0);
    return (s32)p0;
}

s32 _ZdlPv();

s32 ScreenFade_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)Drawable_vtable;
    RenderList_Remove((RenderList *)*(u32 *)((u8 *)&gRenderList), (Drawable *)p0);
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset

