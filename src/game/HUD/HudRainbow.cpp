// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/HUD/HudRainbow.h"
#include "engine/Core/NameHash.h"
#include "engine/Sprite/Sprite.h"
#include "engine/Sprite/SpriteLoader.h"
#include "game/Race/GameMode.h"
#include "game/Racer/Racer.h"
#include "libs/MSL/common/printf.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/gx/gx_g2.h"

typedef struct Obj_0203d2ec Obj_0203d2ec;
typedef struct UnkObj_0203f118 UnkObj_0203f118;

extern "C" void _ZdlPv(void *p);

static inline void SetXY(Sprite *o, s32 x, s32 y) {
    o->x = x;
    o->y = y;
}

static inline void Init2(void *sv, s32 i) { HudRainbow *s = (HudRainbow *)sv; SetXY(s->sprites[i], 0, 0); s->sprites[i]->priority = 1; s->sprites[i]->isTranslucent = 1; }
#pragma thumb on
HudRainbow *HudRainbow_ctor(HudRainbow *s, s32 a1) {
    s32 i;
    NameHash v;
    char buf[32];
    s->vtable = HudRainbow_vtable;
    for (i = 0; i < 4; i++) {
        sprintf(buf, data_02103794, a1);
        v.hash = NameHash_FromString(&v, (const s8 *)buf);
        s->sprites[i] = ((Sprite * (*)(const char *, NameHash, s32))Sprite_Load)(buf, v, 1);
        Sprite_SetCell((u8 *)s->sprites[i], 0);
        Init2(s, i);
    }
    s->isShown = 0;
    s->isActive = 0;
    s->opacity = 0;
    return s;
}
#pragma thumb reset

#define REG_BLDCNT (*(vu16 *)DSREG(0x04000050))

#pragma thumb on
HudRainbow *HudRainbow_dtor(HudRainbow *s) {
    s32 i;
    s->vtable = HudRainbow_vtable;
    for (i = 0; i < 4; i++) {
        if (s->sprites[i] != NULL) {
            Sprite_Unload((UnkObj_0203f118 *)s->sprites[i]);
        }
    }
    REG_BLDCNT = 0;

    return s;
}
#pragma thumb reset

#pragma optimize_for_size on
#pragma thumb on

HudRainbow *HudRainbow_deletingDtor(HudRainbow *p) {
    s32 i;
    p->vtable = HudRainbow_vtable;
    for (i = 0; i < 4; i++) {
        if (p->sprites[i] != NULL) {
            Sprite_Unload((UnkObj_0203f118 *)p->sprites[i]);
        }
    }
    *(vu16 *)DSREG(0x04000050) = 0;
    _ZdlPv(p);
    return p;
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void HudRainbow_Enter(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x20))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x20));
}

void HudRainbow_Exit(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x24))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x24));
}

void HudRainbow_unk_0200b1e4(void) {
}

void HudRainbow_unk_0200b1e8(void) {
}

#pragma thumb reset

struct Obj_0200b1ec {
    virtual void v0();
    virtual void v1();
    virtual void Show();
    virtual void Hide();
    u8 pad4[0xc];
    fx32 x;
    fx32 y;
    fx32 sx;
    fx32 sy;
};

struct Self_0200b1ec_HudRainbow_Update {
    void *vtbl;
    u8 pad4[3];
    u8 f7;
    u8 f8;
    u8 pad9[3];
    HudPos pos[4];
    Obj_0200b1ec *objs[4];
    fx32 f3c;
};

extern "C" {

#pragma thumb on

static inline void SetPos_0200b1ec(Obj_0200b1ec *o, fx32 x, fx32 y)
{
    o->x = x;
    o->y = y;
}

static inline void SetScale_0200b1ec(Obj_0200b1ec *o, fx32 x, fx32 y)
{
    o->sx = x;
    o->sy = y;
}

void HudRainbow_Update(Self_0200b1ec_HudRainbow_Update *self, u8 *player)
{
    s32 i;

    if (*(s32 *)(player + 0x964) > 0 && Racer_IsCameraTarget((s32)player) && *(s32 *)(*(u8 **)((*(u8 * *)&gRace) + 0x48) + 0x20) == 0) {
        if (!self->f8) {
            for (i = 0; i < 4; i++) {
                if (self->objs[i]) {
                    Obj_0200b1ec *o;
                    self->pos[i].x = (fx32)((i * 128) > 0 ? i * 128 * 4096 + 0.5f : i * 128 * 4096 - 0.5f) - 0x80000;
                    self->pos[i].y = 0x30000;
                    o = self->objs[i];
                    o->x = self->pos[i].x;
                    o->y = 0x30000;
                }
            }
            self->f3c = 0;
            for (i = 0; i < 4; i++) {
                if (self->objs[i]) {
                    self->objs[i]->Show();
                }
            }
            self->f7 = 1;
            self->f8 = 1;
        }
    } else if (self->f8) {
        for (i = 0; i < 4; i++) {
            if (self->objs[i]) {
                self->objs[i]->Hide();
            }
        }
        self->f7 = 0;
        self->f8 = 0;
    }
    if (self->f8) {
        for (i = 0; i < 4; i++) {
            if (self->objs[i]) {
                self->pos[i].x += 0x800;
                if (self->pos[i].x >= 0x100000) {
                    self->pos[i].x -= 0x180000;
                }
                self->pos[(u32)i].y = FX_Mul(FX_SinCosTable_[((u16)(*(s32 *)(player + 0x964) << 8) >> 4) * 2 + 1], 0x10000) + 0x30000;
                SetPos_0200b1ec(self->objs[(u32)i], self->pos[(u32)i].x, self->pos[(u32)i].y);
                SetScale_0200b1ec(self->objs[(u32)i], 0x2000, 0x2000);
            }
        }
        if (*(s32 *)(player + 0x964) < 12) {
            if (self->f3c >= 0x1000) {
                self->f3c -= 0x1000;
            }
        } else {
            if (self->f3c < 0xc000) {
                self->f3c += 0x1000;
            }
        }
    }
}

#pragma thumb reset
}

#pragma optimize_for_size on
#pragma thumb on

void HudRainbow_Draw(HudRainbow *p) {
    s32 i;
    if (p->isShown) {
        for (i = 0; i < 4; i++) {
            if (p->sprites[i] != NULL) {
                Sprite_Draw((Obj_0203d2ec *)p->sprites[i]);
            }
        }
    }
}

void HudRainbow_Show(UnkStruct_0200b39c *p) {
    s32 i;
    if (p->enabled) {
        for (i = 0; i < 4; i++) {
            if (p->items[i] != NULL) {
                p->items[i]->vt[2](p->items[i]);
            }
        }
        p->active = 1;
    }
}

void HudRainbow_Hide(UnkStruct_0200b3c4 *p) {
    s32 i;
    if (p->enabled) {
        for (i = 0; i < 4; i++) {
            if (p->items[i] != NULL) {
                p->items[i]->vt[3](p->items[i]);
            }
        }
        p->active = 0;
    }
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void HudRainbow_ApplyBlend(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) != 0) {
        G2x_SetBlendAlpha_((u32 *)DSREG(0x4000050), 0, 0xf, ((s32)*(u32 *)((u8 *)p0 + 0x3c) >> 0xc), (0x10 - ((s32)*(u32 *)((u8 *)p0 + 0x3c) >> 0xc)));
    }
}

#pragma thumb reset

