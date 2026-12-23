// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/HUD/HudWinStars.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Sprite/Sprite.h"
#include "engine/Sprite/SpriteLoader.h"
#include "game/Items/Pickup.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Race/GameMode.h"
#include "game/Racer/Racer.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_mtx43.h"
#include "libs/NitroSDK/fx/fx_mtx44.h"
#include "libs/NitroSystem/g3d/glbstate.h"

typedef struct Cam_0200be40 Cam_0200be40;
typedef struct G_0200be40 G_0200be40;
typedef struct Mtx43_0200be40 Mtx43_0200be40;
typedef struct Mtx44_0200be40 Mtx44_0200be40;
typedef struct UnkObj_0203f118 UnkObj_0203f118;

struct Cam_0200be40 {
    u8 pad0[8];
    fx32 f8;
    u8 padc[0x24 - 0xc];
    fx32 f24;
    fx32 f28;
};

struct Mtx44_0200be40 {
    fx32 m[4][4];
};

struct Mtx43_0200be40 {
    fx32 m[4][3];
};

struct G_0200be40 {
    u8 pad0[0x2038];
    Vec_0200be40 pos;
    Vec_0200be40 at;
    Vec_0200be40 up;
};

extern "C" void _ZdlPv(void *p);

#pragma thumb on

UnkStruct_0200bd40 *HudWinStars_ctor(UnkStruct_0200bd40 *o, const char *name)
{
    s32 i;
    u8 *base;

    o->vt = HudWinStars_vtable;
    base = (u8 *)o;
    base += 8;
    for (i = 0; i < 16; i++) {
        NameHash h;
        h.hash = NameHash_FromString(&h, (const s8 *)name);
        /* object base biased by the entry offset, so entries[0] is entry i */
        UnkStruct_0200bd40 *q = (UnkStruct_0200bd40 *)((u8 *)o + i * 0x24);
        q->entries[0].sprite = (Sprite *)Sprite_Load(name, h, 1);
        Sprite_SetCell((u8 *)q->entries[0].sprite, 0);
        o->entries[i].sprite->priority = 0;
        o->entries[i].progress = 0;
        o->ptrs[i] = (WinStar *)(base + i * 0x24);
    }
    o->f7 = 0;
    o->f288[0] = 0;
    o->f288[1] = 0;
    o->f288[2] = 0;
    o->f288[3] = 0;
    o->f288[4] = 0;
    o->f288[5] = 0;
    return o;
}

HudWinStars *HudWinStars_dtor(HudWinStars *p) {
    s32 i;
    p->unk_0 = HudWinStars_vtable;
    for (i = 0; i < 16; i++) {
        if (p->stars[i].sprite != NULL) {
            Sprite_Unload((UnkObj_0203f118 *)p->stars[i].sprite);
        }
    }

    return p;
}

HudWinStars *HudWinStars_deletingDtor(HudWinStars *p) {
    s32 i;
    p->unk_0 = HudWinStars_vtable;
    for (i = 0; i < 16; i++) {
        if (p->stars[i].sprite != NULL) {
            Sprite_Unload((UnkObj_0203f118 *)p->stars[i].sprite);
        }
    }
    _ZdlPv(p);
    return p;
}

void HudWinStars_Enter(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x20))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x20));
}

void HudWinStars_Exit(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x24))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x24));
}

#pragma thumb reset

extern "C" {

static inline void Set_0200be40(Vec_0200be40 *d, fx32 x, fx32 y, fx32 z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static inline void Shr3_0200be40(Vec_0200be40 *d, const Vec_0200be40 *s)
{
    Set_0200be40(d, s->x >> 3, s->y >> 3, s->z >> 3);
}

#pragma thumb on
s32 HudWinStars_WorldToScreen(const Vec_0200be40 *p, s32 *ox, s32 *oy)
{
    Mtx44_0200be40 proj;
    Mtx43_0200be40 view;
    Vec_0200be40 cam;
    Vec_0200be40 at;
    Vec_0200be40 out;
    Vec_0200be40 v;
    Cam_0200be40 *c = (Cam_0200be40 *)gDisplay;
    u16 idx;
    fx32 w, sx, sy;
    s64 inv;
    s32 px, py;
    s32 ret;
    s32 x1, y1, x2, y2;
    G_0200be40 *g;

    idx = (u16)(((s64)c->f8 * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
    MTX_PerspectiveW(FX_SinCosTable_[(idx >> 4) * 2], FX_SinCosTable_[(idx >> 4) * 2 + 1], 0x1555, c->f24, c->f28, 0xfec, (Mtx44_020cd588 *)&proj);
    g = (G_0200be40 *)gRenderList;
    Shr3_0200be40(&cam, (Vec_0200be40 *)((u8 *)g + 0x2038));
    Shr3_0200be40(&at, (Vec_0200be40 *)((u8 *)g + 0x2038 + sizeof(Vec_0200be40)));
    MTX_LookAt((const VecFx32 *)&cam, (const VecFx32 *)((u8 *)g + 0x2038 + 2 * sizeof(Vec_0200be40)), (const VecFx32 *)&at, (fx32 *)&view);
    Shr3_0200be40(&v, p);
    MTX_MultVec43((const VecFx32 *)&v, (const fx32 *)&view, (VecFx32 *)&out);
    w = (fx32)((s64)((u64)(s64)out.z * (u64)(s64)proj.m[2][3] + ((u64)(s64)out.x * (u64)(s64)proj.m[0][3] + (u64)(s64)out.y * (u64)(s64)proj.m[1][3])) >> 12);
    FX_InvAsync(w + proj.m[3][3]);
    px = (fx32)((s64)((u64)(s64)out.z * (u64)(s64)proj.m[2][0] + ((u64)(s64)out.x * (u64)(s64)proj.m[0][0] + (u64)(s64)out.y * (u64)(s64)proj.m[1][0])) >> 12);
    px += proj.m[3][0];
    py = (fx32)((s64)((u64)(s64)out.z * (u64)(s64)proj.m[2][1] + ((u64)(s64)out.x * (u64)(s64)proj.m[0][1] + (u64)(s64)out.y * (u64)(s64)proj.m[1][1])) >> 12);
    py += proj.m[3][1];
    inv = FX_GetDivResultFx64c();
    sx = (FX_Mul32x64c(px, inv) + 0x1000) / 2;
    sy = (FX_Mul32x64c(py, inv) + 0x1000) / 2;
    ret = (sx < 0 || sy < 0 || sx > 0x1000 || sy > 0x1000);
    ret = -ret;
    NNS_G3dGlbGetViewPort((u32 *)&x1, (u32 *)&y1, (u32 *)&x2, (u32 *)&y2);
    {
        s32 h = y2 - y1;
        s32 wd = x2 - x1;
        *ox = x1 + ((sx * wd + 0x800) >> 12);
        *oy = 0xbf - y1 - ((sy * h + 0x800) >> 12);
    }
    return ret;
}
#pragma thumb reset
}

/* w13: 64-bit LCG random context (gRandom) and the g-state at gGameData+0xb0c. */

static inline u32 Rand32_w13(Random *c, u32 max) {
    c->x = c->mul * c->x + c->add;
    if (max == 0) {
        return (u32)(c->x >> 32);
    }
    return (u32)(((c->x >> 32) * max) >> 32);
}

#pragma thumb on

static inline void SetScale_0200c084(Sprite *m, s32 sx, s32 sy)
{
    m->scaleX = sx;
    m->scaleY = sy;
    m->rotation = 0;
}

void HudWinStars_Update(HudWinStars *o, Arg_0200c084 *a)
{
    s32 x;
    s32 y;
    s32 scale;
    s32 mode;
    s32 i;
    s32 k;
    s32 base;

    scale = 0x1000;
    mode = 0;

    if (o->bigBurst > 0) {
        o->requested = o->bigBurst;
        o->bigBurst = mode;
        scale <<= 1;
        mode = 1;
    } else {
        if (o->streamFrames > 0) {
            o->streamFrames = o->streamFrames - 1;
            o->requested = o->streamStars;
        }
        if (o->requested == 0) {
            o->cooldown = 0;
        }
        if (o->cooldown > 0) {
            o->cooldown--;
        }
        if (o->cooldown > 0) {
            o->requested = 0;
        }
    }
    if (o->requested != 0) {
        if (o->isShown != 0) {
            base = a->f7e0 * 14 + 0x3a;
            if (HudWinStars_WorldToScreen((const Vec_0200be40 *)a->f4, &x, &y) == 0) {
                for (i = 0; i < o->requested; i++) {
                    WinStar *p;
                    s32 k = o->activeCount;
                    if (k == 16) {
                        break;
                    }
                    o->activeCount++;
                    p = o->active[k];
                    p->progress = 0x300;
                    p->speed = Rand32_w13(&gRandom, 0x1000) + 0x400;
                    p->startX = x << 12;
                    p->startY = y << 12;
                    p->targetX = (base + Rand32_w13(&gRandom, 0x40) - 0x20) << 12;
                    p->sway = Rand32_w13(&gRandom, 0x10000) - 0x8000;
                    p->arcHeight = Rand32_w13(&gRandom, 0x10) + 0x10;
                    p->spin = 0;
                    {
                        Sprite *m = p->sprite;
                        SetScale_0200c084(m, scale, scale);
                        Sprite_SetCell((u8 *)m, mode);
                    }
                }
            }
        }
        o->requested = 0;
        o->cooldown = 2;
    }
    for (k = 0; k < o->activeCount;) {
        WinStar *p = o->active[k];
        if (p->spin != 0) {
            p->sprite->rotation = (u16)(p->sprite->rotation + p->spin);
        }
        p->progress += p->speed;
        if (p->progress >= 0x8000) {
            s32 j;
            for (j = k; j + 1 < o->activeCount; j++) {
                o->active[j] = o->active[j + 1];
            }
            o->activeCount--;
            o->active[o->activeCount] = p;
        } else {
            k++;
        }
    }
}

#pragma thumb reset

