// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on
#pragma opt_propagation off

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

extern Glb_0203d2ec gSpriteRenderer;
extern s16 FX_SinCosTable_[];

void NNS_G2dSetRendererFlipMode(Glb_0203d2ec *g, BOOL a, BOOL b);
void NNS_G2dPushMtx(void);
void NNS_G2dRotZ(fx32 s, fx32 c);
void NNS_G2dScale(fx32 x, fx32 y, fx32 z);
void NNS_G2dSetRendererImageProxy(Glb_0203d2ec *g, void *a, void *b);
void NNS_G2dSetRendererPaletteTbl(Glb_0203d2ec *g, void *a);
void NNS_G2dSetTrans(fx32 x, fx32 y, fx32 z);
void NNS_G2dResetRendererPaletteTbl(Glb_0203d2ec *g);
void NNS_G2dPopMtx(void);

static inline void SetModes_0203d2ec(Glb_0203d2ec *g, BOOL a, BOOL b)
{
    NNS_G2dSetRendererFlipMode(g, a, b);
}

void Sprite_Draw(Obj_0203d2ec *p)
{
    BOOL pushed;
    BOOL restore;
    Glb_0203d2ec *g = &gSpriteRenderer;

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
    NNS_G2dSetRendererImageProxy(g, p->res->f14, p->model->f38);
    if (p->model->f4c) {
        NNS_G2dSetRendererPaletteTbl(g, p->model->f18);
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
        NNS_G2dResetRendererPaletteTbl(g);
    }
    if (pushed) {
        NNS_G2dPopMtx();
    }
    if (restore) {
        NNS_G2dSetRendererFlipMode(g, 0, 0);
    }
}

}

#pragma opt_propagation reset
#pragma thumb reset
