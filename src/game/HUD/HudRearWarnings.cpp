// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/HUD/HudRearWarnings.h"
#include "engine/Graphics/RenderList.h"
#include "engine/Graphics/Ui/UiKeyframeTrack.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiSceneManager.h"
#include "game/Items/Projectile.h"
#include "game/Loading/LoadingScreen.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/fx/fx_vec.h"

typedef struct Mtx33_02009c78 Mtx33_02009c78;

struct Mtx33_02009c78 { fx32 m[9]; };

extern "C" void _ZdlPv(void *p);

#pragma thumb on
HudRearWarnings *HudRearWarnings_ctor(HudRearWarnings *s) {
    u8 i;
    u8 j;
    s->vtable = HudRearWarnings_vtable;
    s->racerCount = 0;
    for (i = 0; i < 5; i++) {
        s->racers[i].distance = 0;
        s->racers[i].side = 0;
        UiSceneManager_SetAnimProgress(((u8 *)&gUiSceneManager), kRacerWarningIcons[i], 0xd0c9cfcc, 0xd0c9cfcc, 0);
    }
    for (j = 0; j < 4; j++) {
        s->projectiles[j].distance = 0;
        s->projectiles[j].side = 0;
        UiSceneManager_SetAnimProgress(((u8 *)&gUiSceneManager), kProjectileWarningIcons[j], 0xd0c9cfcc, 0xd0c9cfcc, 0);
    }
    UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0x2171f9fc, 1);
    return s;
}

void HudRearWarnings_ResetAndShow(HudRearWarnings *s) {
    u8 i;
    s->racerCount = 0;
    s->projectileCount = 0;
    for (i = 0; i < 5; i++) {
        UiSceneManager_SetAnimProgress(((u8 *)&gUiSceneManager), kRacerWarningIcons[i], 0xd0c9cfcc, 0xd0c9cfcc, 0);
    }
    for (i = 0; i < 4; i++) {
        UiSceneManager_SetAnimProgress(((u8 *)&gUiSceneManager), kProjectileWarningIcons[i], 0xd0c9cfcc, 0xd0c9cfcc, 0);
    }
    UiSceneManager_ShowObject((s32)((u8 *)&gUiSceneManager), 0x2171f9fc, 1);
}

void HudRearWarnings_Reset(HudRearWarnings *s) {
    u8 i;
    u8 j;
    s->racerCount = 0;
    s->projectileCount = 0;
    for (i = 0; i < 5; i++) {
        u32 h = kRacerWarningIcons[i];
        UiSceneManager_SetAnimProgress(((u8 *)&gUiSceneManager), h, 0xd0c9cfcc, 0xd0c9cfcc, 0);
    }
    for (j = 0; j < 4; j++) {
        u32 h = kProjectileWarningIcons[j];
        UiSceneManager_SetAnimProgress(((u8 *)&gUiSceneManager), h, 0xd0c9cfcc, 0xd0c9cfcc, 0);
    }
}
#pragma thumb reset

struct Vec_02009c78 {
    fx32 x, y, z;
    Vec_02009c78() {}
    Vec_02009c78(fx32 ax, fx32 ay, fx32 az) : x(ax), y(ay), z(az) {}
    Vec_02009c78(const Vec_02009c78 &o) : x(o.x), y(o.y), z(o.z) {}
    Vec_02009c78 operator-(const Vec_02009c78 &o) const
    {
        return Vec_02009c78(x - o.x, y - o.y, z - o.z);
    }
};

struct Racer_02009c78_HudRearWarnings_Update {
    u8 pad0[4];
    Vec_02009c78 pos;      /* 0x04 */
    u8 pad10[0x69c - 0x10];
    s32 f69c;
    u8 pad6a0[0x975 - 0x6a0];
    u8 f975;
};

typedef struct {
    u8 pad0[4];
    Vec_02009c78 pos;      /* 0x04 */
    u8 pad10[0x50 - 0x10];
    Racer_02009c78_HudRearWarnings_Update *f50;
    Racer_02009c78_HudRearWarnings_Update *f54;
    u8 pad58[0x90 - 0x58];
    s32 f90;
    u8 pad94[0xa0 - 0x94];
    s32 fa0;
} Obj_02009c78_HudRearWarnings_Update;

/* Place of a sign on the bottom edge, 0x1000 = the width of the picture. On the Dreamcast the race
 * times and the map are in the corners, so the signs share the part between them. */
#ifdef PLATFORM_DC
#define SIGN_X(side) (0x600 + ((side) * 0x480 >> 12))
#else
#define SIGN_X(side) (side)
#endif

#pragma thumb on
void HudRearWarnings_Update(HudRearWarnings *o, Racer_02009c78_HudRearWarnings_Update *self)
{
    Mtx33_02009c78 m;
    Vec_02009c78 fwd;
    Vec_02009c78 right;
    u8 n1;
    u8 n2;
    fx32 t3;
    fx32 t5;
    fx32 px;
    fx32 py;
    fx32 pz;
    fx32 v1;
    fx32 v2;
    u8 i;
    fx32 dot, side;
    Obj_02009c78_HudRearWarnings_Update *obj;
    UiKeyframe *s;
    u32 id;

    m = (*(Mtx33_02009c78 *)&gCameraBasis);
    fwd = *(Vec_02009c78 *)&m.m[6];
    right = *(Vec_02009c78 *)&m.m[0];
    px = ((Vec_02009c78 *)((*(u8 * *)&gRenderList) + 0x2038))->x;
    py = ((Vec_02009c78 *)((*(u8 * *)&gRenderList) + 0x2038))->y;
    pz = ((Vec_02009c78 *)((*(u8 * *)&gRenderList) + 0x2038))->z;
    n1 = 0;
    n2 = 0;
    if (gRace->cameras->currentId == 0) {
        for (i = n1; i < gRace->racerCount; i++) {
            Racer_02009c78_HudRearWarnings_Update *r = (Racer_02009c78_HudRearWarnings_Update *)gRacers[i];
            if (self->f69c != r->f69c && r->f975 == 0) {
                Vec_02009c78 d1(r->pos.x - px, r->pos.y - py, r->pos.z - pz);
                dot = VEC_DotProduct((const VecFx32 *)&fwd, (const VecFx32 *)&d1);
                if (dot > -0x1f4000 && dot < 0x32000) {
                    side = VEC_DotProduct((const VecFx32 *)&right, (const VecFx32 *)&d1);
                    if (side <= 0x96000 && side >= -0x96000) {
                        v1 = FX_Mul(((fx32 (*)(fx32, fx32))FX_Div)(side, -0x96000) + 0x1000, 0x800);
                        if (dot >= 0) {
                            dot = 0;
                        }
                        o->racers[n1].distance = ((fx32 (*)(fx32, fx32))FX_Div)(dot, -0x1f4000);
                        o->racers[n1].side = v1;
                        n1++;
                    }
                }
            }
        }
        for (i = 0; i < 12; i++) {
            obj = (Obj_02009c78_HudRearWarnings_Update *)ProjectilePool_GetActive((UnkEnt_0201f3f4 **)data_027e0068, i);
            if (obj != NULL && obj->f50 != self
                && (obj->f90 == 3 || (obj->f90 == 4 && obj->f54 == self) || obj->fa0 == 9 || obj->f90 == 2)) {
                Vec_02009c78 d2(obj->pos.x - px, obj->pos.y - py, obj->pos.z - pz);
                dot = VEC_DotProduct((const VecFx32 *)&fwd, (const VecFx32 *)&d2);
                if (dot > -0x3e8000 && dot < 0x32000) {
                    side = VEC_DotProduct((const VecFx32 *)&right, (const VecFx32 *)&d2);
                    if (side > 0x96000) {
                        side = 0x96000;
                    }
                    if (side < -0x96000) {
                        side = -0x96000;
                    }
                    v2 = FX_Mul(((fx32 (*)(fx32, fx32))FX_Div)(side, -0x96000) + 0x1000, 0x800);
                    if (dot >= 0) {
                        dot = 0;
                    }
                    o->projectiles[n2].distance = ((fx32 (*)(fx32, fx32))FX_Div)(dot, -0x3e8000);
                    o->projectiles[n2].side = v2;
                    n2++;
                    if (n2 == 4) {
                        break;
                    }
                }
            }
        }
    }
    for (i = 0; i < n1; i++) {
        t3 = o->racers[i].side;
        id = kRacerWarningIcons[i];
        ((void (*)(void *, u32, u32, u32, float))UiSceneManager_SetAnimProgress)(((u8 *)&gUiSceneManager), id, 0xaba3004d, 0x41fbcf4f, (float)(0x1000 - o->racers[i].distance) / 4096.0f);
        ((void (*)(void *, u32, u32))UiSceneManager_SetAnimOverrides)(((u8 *)&gUiSceneManager), id, 0x82);
        s = ((UiKeyframe * (*)(void *, u32))UiSceneManager_EditTransform)(((u8 *)&gUiSceneManager), id);
        if (s != NULL) {
            s->x = SIGN_X(t3);
            s->y = 0xea4;
            s->a = FX_Mul(0xff000, 0x1000 - o->racers[i].distance) >> 12;
        }
    }
    if (n1 < o->racerCount) {
        for (i = n1; i < o->racerCount; i++) {
            ((void (*)(void *, u32, u32, u32, float))UiSceneManager_SetAnimProgress)(((u8 *)&gUiSceneManager), kRacerWarningIcons[i], 0xd0c9cfcc, 0xd0c9cfcc, 0);
        }
    }
    o->racerCount = n1;
    for (i = 0; i < n2; i++) {
        t5 = o->projectiles[i].side;
        id = kProjectileWarningIcons[i];
        ((void (*)(void *, u32, u32, u32, float))UiSceneManager_SetAnimProgress)(((u8 *)&gUiSceneManager), id, 0xaba3004d, 0x41fbcf4f, (float)(0x1000 - o->projectiles[i].distance) / 4096.0f);
        ((void (*)(void *, u32, u32))UiSceneManager_SetAnimOverrides)(((u8 *)&gUiSceneManager), id, 0x82);
        s = ((UiKeyframe * (*)(void *, u32))UiSceneManager_EditTransform)(((u8 *)&gUiSceneManager), id);
        if (s != NULL) {
            s->x = SIGN_X(t5);
            s->y = 0xdaa;
            if (o->racers[i].distance > 0x800) {
                s->a = (u8)FX_Mul(0xff000, 0x1000 - o->projectiles[i].distance) << 1;
            } else {
                s->a = 0xff;
            }
        }
    }
    if (n2 < o->projectileCount) {
        for (i = n2; i < o->projectileCount; i++) {
            ((void (*)(void *, u32, u32, u32, float))UiSceneManager_SetAnimProgress)(((u8 *)&gUiSceneManager), kProjectileWarningIcons[i], 0xd0c9cfcc, 0xd0c9cfcc, 0);
        }
    }
    o->projectileCount = n2;
}

void HudRearWarnings_Show(void) {
    UiSceneManager_ShowObject((s32)((u8 *)&gUiSceneManager), 0x52aca70f, 1);
}

void HudRearWarnings_Hide(void) {
    UiSceneManager_HideObject((s32)((u8 *)&gUiSceneManager), 0x52aca70f, 1);
}

void HudRearWarnings_dtor(void) {
}

s32 HudRearWarnings_deletingDtor(s32 p0) {
    _ZdlPv((void *)p0);
    return (s32)p0;
}

#pragma thumb reset

