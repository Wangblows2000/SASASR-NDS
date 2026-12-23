#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 x;
    s32 y;
} Pair_0203e9a4;

typedef struct {
    Pair_0203e9a4 pos;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    u8 pad18[0x10];
    void *f28;
    void *f2c;
    s32 f30;
    void *f34;
} Obj_0203e9a4;

extern Obj_0203e9a4 sSurfaceMain;
extern Obj_0203e9a4 sSurfaceSub;
extern u8 sOamManagerMain[];
extern u8 sOamManagerSub[];
extern u8 gSpriteRenderer[];
extern const Pair_0203e9a4 kSubSurfacePos;

s32 GX_GetSizeOfBG(void);
s32 GX_GetSizeOfSubBG(void);
s32 GX_GetSizeOfOBJ(void);
s32 GX_GetSizeOfSubOBJ(void);
void BgVram_Init(s32 a, s32 b);
void ObjVram_Init(s32 a, s32 b);
void PaletteSlots_Init(s32 a, s32 b);
void NNS_G2dInitOamManagerModule(void);
void NNS_G2dGetNewOamManagerInstanceAsFastTransferMode(void *p, s32 a, s32 b, s32 c);
void NNS_G2dInitRenderSurface(void *p);
void NNS_G2dInitRenderer(void *p);
void NNS_G2dAddRendererTargetSurface(void *p, void *q);
void SpriteRenderer_EntryOamMain(void);
void SpriteRenderer_EntryAffineMain(void);
void SpriteRenderer_CullCellMain(void);
void SpriteRenderer_EntryOamSub(void);
void SpriteRenderer_EntryAffineSub(void);
void SpriteRenderer_CullCellSub(void);

void SpriteRenderer_Init(void)
{
    Obj_0203e9a4 *a;
    Obj_0203e9a4 *b;

    BgVram_Init(1, GX_GetSizeOfBG());
    BgVram_Init(2, GX_GetSizeOfSubBG());
    ObjVram_Init(1, GX_GetSizeOfOBJ());
    ObjVram_Init(2, GX_GetSizeOfSubOBJ());
    PaletteSlots_Init(1, 1);
    PaletteSlots_Init(2, 1);
    NNS_G2dInitOamManagerModule();
    NNS_G2dGetNewOamManagerInstanceAsFastTransferMode(sOamManagerMain, 0, 0x80, 0);
    NNS_G2dGetNewOamManagerInstanceAsFastTransferMode(sOamManagerSub, 0, 0x80, 1);
    a = &sSurfaceMain;
    NNS_G2dInitRenderSurface(a);
    b = &sSurfaceSub;
    NNS_G2dInitRenderSurface(b);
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
    NNS_G2dInitRenderer(gSpriteRenderer);
    NNS_G2dAddRendererTargetSurface(gSpriteRenderer, a);
    NNS_G2dAddRendererTargetSurface(gSpriteRenderer, b);
}

#pragma thumb reset
