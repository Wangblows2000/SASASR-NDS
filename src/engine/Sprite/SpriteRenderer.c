#include <nitro/types.h>
#include "engine/Sprite/SpriteRenderer.h"
#include "engine/Sprite/BgVram.h"
#include "engine/Sprite/ObjVram.h"
#include "engine/Sprite/PaletteInfo.h"
#include "engine/Sprite/Sprite.h"
#include "libs/NitroSDK/gx/gx_vramcnt.h"
#include "libs/NitroSystem/g2d/g2d_OAM.h"
#include "libs/NitroSystem/g2d/g2d_Renderer.h"

#pragma thumb on

void SpriteRenderer_Init(void)
{
    Obj_0203e9a4 *a;
    Obj_0203e9a4 *b;

    BgVram_Init(1, ((s32 (*)(void))GX_GetSizeOfBG)());
    BgVram_Init(2, ((s32 (*)(void))GX_GetSizeOfSubBG)());
    ObjVram_Init(1, ((s32 (*)(void))GX_GetSizeOfOBJ)());
    ObjVram_Init(2, ((s32 (*)(void))GX_GetSizeOfSubOBJ)());
    PaletteSlots_Init(1, 1);
    PaletteSlots_Init(2, 1);
    NNS_G2dInitOamManagerModule();
    NNS_G2dGetNewOamManagerInstanceAsFastTransferMode((NNSG2dOamManagerInstance *)sOamManagerMain, 0, 0x80, 0);
    NNS_G2dGetNewOamManagerInstanceAsFastTransferMode((NNSG2dOamManagerInstance *)sOamManagerSub, 0, 0x80, 1);
    a = &sSurfaceMain;
    NNS_G2dInitRenderSurface((u8 *)a);
    b = &sSurfaceSub;
    NNS_G2dInitRenderSurface((u8 *)b);
    {
        Pair_0203e9a4 z = { 0, 0 };
        a->pos = z;
    }
    a->f8 = 0x100000;
    a->fc = 0xc0000;
    a->f28 = SpriteRenderer_EntryOamMain;
    a->f2c = SpriteRenderer_EntryAffineMain;
    a->f34 = SpriteRenderer_CullCellMain;
    a->f14 = 1;
    {
        Pair_0203e9a4 v = { kSubSurfacePos.x, kSubSurfacePos.y };
        b->pos = v;
    }
    b->f8 = 0x100000;
    b->fc = 0xc0000;
    b->f28 = SpriteRenderer_EntryOamSub;
    b->f2c = SpriteRenderer_EntryAffineSub;
    b->f34 = SpriteRenderer_CullCellSub;
    b->f14 = 2;
    NNS_G2dInitRenderer((NNSG2dRendererInstance *)gSpriteRenderer);
    NNS_G2dAddRendererTargetSurface(gSpriteRenderer, (u8 *)a);
    NNS_G2dAddRendererTargetSurface(gSpriteRenderer, (u8 *)b);
}

void SpriteRenderer_EntryOamMain(s32 p0, s32 p1) {
    ((s32 (*)())NNS_G2dEntryOamManagerOamWithAffineIdx)(sOamManagerMain, p0, p1);
}

void SpriteRenderer_EntryOamSub(s32 p0, s32 p1) {
    ((s32 (*)())NNS_G2dEntryOamManagerOamWithAffineIdx)(sOamManagerSub, p0, p1);
}

void SpriteRenderer_EntryAffineMain(s32 p0) {
    NNS_G2dEntryOamManagerAffine((NNSG2dOamManagerInstance *)sOamManagerMain, (const NNSG2dPaletteData *)p0);
}

void SpriteRenderer_EntryAffineSub(s32 p0) {
    NNS_G2dEntryOamManagerAffine((NNSG2dOamManagerInstance *)sOamManagerSub, (const NNSG2dPaletteData *)p0);
}

BOOL SpriteRenderer_CullCellMain(UnkA_0203eb04 *a, UnkB_0203eb04 *b, UnkC_0203eb04 *c) {
    return SpriteRenderer_IsCellVisible(a, b, c);
}

BOOL SpriteRenderer_CullCellSub(UnkA_0203eb04 *a, UnkB_0203eb04 *b, UnkC_0203eb04 *c) {
    return SpriteRenderer_IsCellVisible(a, b, c);
}

BOOL SpriteRenderer_IsCellVisible(UnkA_0203eb04 *a, UnkB_0203eb04 *b, UnkC_0203eb04 *c) {
    BOOL ret = TRUE;
    s32 dx = b->f10 - c->f0;
    s32 dy = b->f14 - c->f4;
    u16 h = a->f2;
    if ((h >> 11) & 1) {
        UnkBox_0203eb04 *box = &a->f8;
        if (dy + (box->f6 << 12) >= c->fc) {
            return FALSE;
        }
        if (dy + (box->f2 << 12) < 0) {
            ret = FALSE;
        }
        return ret;
    } else {
        s32 r = (u8)((u8)(h & 0x3f) << 2) << 12;
        s32 y0 = dy - r;
        s32 x0 = dx - r;
        s32 x1 = dx + r;
        if (dy > 0 && y0 < c->fc && x1 > 0 && x0 < c->f8) {
            return ret;
        }
        return FALSE;
    }
}

void SpriteRenderer_Begin(void) {
    NNS_G2dResetOamManagerBuffer((NNSG2dOamManagerInstance *)sOamManagerMain);
    NNS_G2dResetOamManagerBuffer((NNSG2dOamManagerInstance *)sOamManagerSub);
    NNS_G2dBeginRendering((W43Renderer *)gSpriteRenderer);
}

void SpriteRenderer_End(void) {
    NNS_G2dEndRendering();
    *(u8 *)sOamUpdatePending = 1;
}

void SpriteRenderer_ClearOam(void) {
    NNS_G2dResetOamManagerBuffer((NNSG2dOamManagerInstance *)sOamManagerMain);
    NNS_G2dApplyOamManagerToHW((NNSG2dOamManagerInstance *)sOamManagerMain);
    NNS_G2dResetOamManagerBuffer((NNSG2dOamManagerInstance *)sOamManagerSub);
    NNS_G2dApplyOamManagerToHW((NNSG2dOamManagerInstance *)sOamManagerSub);
}

void SpriteRenderer_ApplyOam(void) {
    if (*(u8 *)sOamUpdatePending != 0) {
        NNS_G2dApplyOamManagerToHW((NNSG2dOamManagerInstance *)sOamManagerMain);
        NNS_G2dApplyOamManagerToHW((NNSG2dOamManagerInstance *)sOamManagerSub);
        *(u8 *)sOamUpdatePending = 0;
    }
}

#pragma thumb reset

