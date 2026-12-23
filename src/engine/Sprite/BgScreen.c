#include <nitro/types.h>
#include "engine/Sprite/BgScreen.h"
#include "engine/Sprite/BgVram.h"
#include "engine/Sprite/CharInfo.h"
#include "engine/Sprite/PaletteInfo.h"
#include "engine/Sprite/ScreenInfo.h"
#include "libs/NitroSystem/g2d/g2d_Screen.h"

typedef struct UnkPair_0203d634 UnkPair_0203d634;

struct UnkPair_0203d634 {
    s32 a;
    s32 b;
};

#pragma thumb on

BgScreen *BgScreen_ctor(BgScreen *p, s32 a, s32 b, s32 c, s32 d) {
    p->paletteInfo = (PaletteInfo *)a;
    p->charInfo = (CharInfo *)b;
    p->screens = d;
    p->isLoaded[0] = 0;
    p->isLoaded[1] = 0;
    p->screenInfo = (ScreenInfo *)c;
    p->unk_10 = 0;
    p->package.hash = -1;
    p->charKey.hash = -1;
    p->paletteKey.hash = -1;
    return p;
}

s32 _ZdlPv();

s32 BgScreen_dtor(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    if (t0 != 0) {
        _ZdlPv(t0);
        *(u32 *)((u8 *)p0 + 0x8) = 0;
    }
    return (s32)p0;
}

void BgScreen_LoadVram(UnkStruct_0203d52c *p, s32 idx)
{
    if (p->flags & 1) {
        if (!p->f24) {
            if (!p->b->f44) {
                p->f14 = ((void * (*)(s32, void *))BgVram_AllocChar)(1, p->b->res->f10);
                p->b->f44 = 1;
                p->b->f38 = p->f14;
            } else {
                p->f14 = p->b->f38;
            }
            p->f18 = ((void * (*)(s32, void *))BgVram_AllocScreen)(1, p->c->f0->f8);
            p->f24 = 1;
        }
        NNS_G2dBGSetup((s32)kMainBgSelect[idx], (const UnkHdr_020c3a40 *)p->c->f0, p->b->res, (const u32 *)p->a->paletteData, 0, 0, (u32)p->f18, (u32)p->f14);
    }
    if (p->flags & 2) {
        if (!p->f25) {
            if (!p->b->f45) {
                p->f1c = ((void * (*)(s32, void *))BgVram_AllocChar)(2, p->b->res->f10);
                p->b->f45 = 1;
                p->b->f3c = p->f1c;
            } else {
                p->f1c = p->b->f3c;
            }
            p->f20 = ((void * (*)(s32, void *))BgVram_AllocScreen)(2, p->c->f0->f8);
            p->f25 = 1;
        }
        NNS_G2dBGSetup((s32)kSubBgSelect[idx], (const UnkHdr_020c3a40 *)p->c->f0, p->b->res, (const u32 *)p->a->paletteData, 0, 0, (u32)p->f20, (u32)p->f1c);
    }
    p->b->count++;
}

void BgScreen_UnloadVram(BgScreen *p) {
    CharInfo *s;
    if (p->charInfo->useCount == 1) {
        if ((p->screens & 1) && p->isLoaded[0] == 1) {
            BgVram_FreeChar(1, ((UnkPair_0203d634 *)&p->vram)[0].a);
            BgVram_FreeScreen(1, ((UnkPair_0203d634 *)&p->vram)[0].b);
            p->charInfo->isLoaded[0] = 0;
            ((s32 *)&p->charInfo->vram)[0] = 0;
            p->isLoaded[0] = 0;
        }
        if ((p->screens & 2) && p->isLoaded[1] == 1) {
            BgVram_FreeChar(2, ((UnkPair_0203d634 *)&p->vram)[1].a);
            BgVram_FreeScreen(2, ((UnkPair_0203d634 *)&p->vram)[1].b);
            p->charInfo->isLoaded[1] = 0;
            ((s32 *)&p->charInfo->vram)[1] = 0;
            p->isLoaded[1] = 0;
        }
    }
    s = p->charInfo;
    if (s->useCount != 0) {
        s->useCount--;
    }
}

#pragma thumb reset

