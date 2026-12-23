// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Sprite/Sprite.h"
#include "engine/Sprite/CellInfo.h"
#include "engine/Sprite/CharInfo.h"
#include "engine/Sprite/PaletteInfo.h"
#include "game/Racer/Racer.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSystem/g2d/g2d_NOB_load.h"
#include "libs/NitroSystem/g2d/g2d_Renderer.h"

typedef struct Glb_0203d2ec Glb_0203d2ec;
typedef struct Model_0203d2ec Model_0203d2ec;
typedef struct Res_0203d2ec Res_0203d2ec;

struct Glb_0203d2ec {
    u8 pad0[0x84];
    u32 flag;       /* 0x84 */
    u16 f88;        /* 0x88 */
    u8 pad8a[2];
    s32 f8c;        /* 0x8c */
};

struct Model_0203d2ec {
    u8 pad0[0x18];
    u8 f18[0x38 - 0x18];
    u8 f38[0x4c - 0x38];
    u8 f4c;
};

struct Res_0203d2ec {
    u8 pad0[0x14];
    u8 f14[4];
};

extern "C" void _ZdlPv(void *p);

#pragma thumb on

Sprite *Sprite_ctorBase(Sprite *p, s32 a, s32 b, s32 c) {
    p->vtable = (void **)Sprite_vtable;
    p->paletteInfo = (PaletteInfo *)b;
    p->cellInfo = (CellInfo *)a;
    p->unk_2c = 0;
    p->charInfo = (CharInfo *)c;
    p->package.hash = -1;
    p->paletteKey.hash = -1;
    p->charKey.hash = -1;
    p->scaleX = 0x1000;
    p->scaleY = 0x1000;
    p->isVisible = 1;
    p->flipH = 0;
    p->flipV = 0;
    p->cellIndex = 0;
    p->x = 0;
    p->y = 0;
    p->rotation = 0;
    p->priority = 1;
    p->isTranslucent = 0;
    return p;
}

Sprite *Sprite_ctor(Sprite *p, s32 a, s32 b, s32 c) {
    p->vtable = (void **)Sprite_vtable;
    p->paletteInfo = (PaletteInfo *)b;
    p->cellInfo = (CellInfo *)a;
    p->unk_2c = 0;
    p->charInfo = (CharInfo *)c;
    p->package.hash = -1;
    p->paletteKey.hash = -1;
    p->charKey.hash = -1;
    p->scaleX = 0x1000;
    p->scaleY = 0x1000;
    p->isVisible = 1;
    p->flipH = 0;
    p->flipV = 0;
    p->cellIndex = 0;
    p->x = 0;
    p->y = 0;
    p->rotation = 0;
    p->priority = 1;
    p->isTranslucent = 0;
    return p;
}

void Sprite_dtor(void) {
}

s32 Sprite_deletingDtor(s32 p0) {
    ((void (*)(...))_ZdlPv)();
    return (s32)p0;
}

void Sprite_dtorBase(void) {
}

void Sprite_SetCell(u8 *p0, s32 p1) {
    if ((u32)(s32)p1 < (u32)*(u16 *)*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x4) + 0x10)) {
        *(u32 *)((u8 *)p0 + 0x30) = p1;
    }
}

#pragma opt_propagation off

struct Obj_0203d2ec {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Draw();
    u32 f4;
    Model_0203d2ec *model;  /* 0x08 */
    Res_0203d2ec *res;      /* 0x0c */
    fx32 tx;                /* 0x10 */
    fx32 ty;                /* 0x14 */
    fx32 sx;                /* 0x18 */
    fx32 sy;                /* 0x1c */
    s32 rot;                /* 0x20 */
    s32 f24;                /* 0x24 */
    u8 visible;             /* 0x28 */
    u8 f29;                 /* 0x29 */
    u8 f2a;                 /* 0x2a */
    u8 f2b;                 /* 0x2b */
};

extern "C" {

static inline void SetModes_0203d2ec(Glb_0203d2ec *g, BOOL a, BOOL b)
{
    ((void (*)(Glb_0203d2ec *, BOOL, BOOL))NNS_G2dSetRendererFlipMode)(g, a, b);
}

void Sprite_Draw(Obj_0203d2ec *p)
{
    BOOL pushed;
    BOOL restore;
    Glb_0203d2ec *g = (Glb_0203d2ec *)&gSpriteRenderer;

    if (!p->visible) {
        return;
    }
    pushed = FALSE;
    restore = FALSE;
    if (p->rot == 0 && p->sx == 0x1000 && p->sy == 0x1000) {
        if (p->f29 || p->f2a) {
            SetModes_0203d2ec(g, p->f29, p->f2a);
            restore = TRUE;
        }
    } else {
        if (p->sx == 0 || p->sy == 0) {
            return;
        }
        NNS_G2dPushMtx();
        if (p->rot != 0) {
            s32 idx = (p->rot >> 4) * 2;
            NNS_G2dRotZ(FX_SinCosTable_[(u32)idx], FX_SinCosTable_[(u32)(idx + 1)]);
        }
        if (p->sx != 0x1000 || p->sy != 0x1000) {
            NNS_G2dScale(p->sx, p->sy, 0x1000);
        }
        pushed = TRUE;
    }
    ((void (*)(Glb_0203d2ec *, void *, void *))NNS_G2dSetRendererImageProxy)(g, p->res->f14, p->model->f38);
    if (p->model->f4c) {
        NNS_G2dSetRendererPaletteTbl((u8 *)g, (s32)p->model->f18);
    }
    if (p->f2b) {
        g->f8c = 1;
        g->flag |= 8;
    }
    if (p->f24 != 0) {
        g->f88 = p->f24;
        g->flag |= 1;
    }
    NNS_G2dSetTrans(p->tx, p->ty, 0);
    p->Draw();
    if (p->f2b) {
        g->f8c = 0;
        g->flag &= ~8;
    }
    if (p->f24 != 0) {
        g->f88 = 0;
        g->flag &= ~1;
    }
    if (p->model->f4c) {
        NNS_G2dResetRendererPaletteTbl((u8 *)g);
    }
    if (pushed) {
        NNS_G2dPopMtx();
    }
    if (restore) {
        ((void (*)(Glb_0203d2ec *, BOOL, BOOL))NNS_G2dSetRendererFlipMode)(g, 0, 0);
    }
}

}

#pragma opt_propagation reset

void Sprite_LoadVram(u8 *p0) {
    CharInfo_LoadVram((CharInfo *)*(u32 *)((u8 *)p0 + 0xc));
    PaletteInfo_LoadVram((u8 *)*(u32 *)((u8 *)p0 + 0x8));
}

void Sprite_UnloadVram(u8 *p0) {
    CharInfo_UnloadVram((UnkStruct_0203e940 *)*(u32 *)((u8 *)p0 + 0xc));
    PaletteInfo_UnloadVram((u8 *)*(u32 *)((u8 *)p0 + 0x8));
}

void Sprite_DrawCell(u8 *p0) {
    NNS_G2dGetCellDataByIdx((UnkStruct_020c120c *)*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x4) + 0x10), ((u32)(*(u32 *)((u8 *)p0 + 0x30) << 0x10) >> 0x10));
    ((s32 (*)(...))NNS_G2dDrawCell)();
}

void Sprite_SetAnimation(void) {
}

void Sprite_unk_0203d4a4(void) {
}

#pragma thumb reset

