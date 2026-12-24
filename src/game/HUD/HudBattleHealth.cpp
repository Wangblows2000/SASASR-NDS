// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/HUD/HudBattleHealth.h"
#ifdef PLATFORM_DC
#include "game/HUD/Hud.h"
#endif
#include "engine/Core/NameHash.h"
#include "engine/Resource/File.h"
#include "engine/Sprite/Sprite.h"
#include "engine/Sprite/SpriteLoader.h"
#include "game/Race/GameMode.h"
#include "game/Race/Race.h"
#include "game/Racer/Racer.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/os/os_printf.h"

typedef struct Obj_0203d2ec Obj_0203d2ec;
typedef struct UnkObj_0203f118 UnkObj_0203f118;

extern "C" void _ZdlPv(void *p);

struct Obj_0200a368 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(s32 a);
    u8 pad4[0xc];
    fx32 x;
    fx32 y;
    u8 pad18[0xc];
    s32 f24;
};

extern "C" {

#pragma thumb on

HudBattleHealth *HudBattleHealth_ctor(HudBattleHealth *self)
{
    char name[0x40];
    char path[0x40];
    NameHash h3;
    NameHash h1;
    NameHash h2;
    s32 base;
    s32 step;
    s32 n;
    s32 i;
    Obj_0200a368 *o;

    self->vtable = HudBattleHealth_vtable;
    for (i = 0; i < 11; i++) {
        s32 mode;
        h1.hash = NameHash_FromString(&h1, (const s8 *)data_02103638);
        o = (Obj_0200a368 *)Sprite_Load(data_02103638, h1, 2);
        o->x = 0x8000;
        o->y = ((i << 4) + 0xc8) << 12;
        if (i == 0) {
            mode = 0;
        } else if (i == 10) {
            mode = 2;
        } else {
            mode = 1;
        }
#ifdef PLATFORM_DC
        /* The bar becomes the background of a closed frame (gfx2d_layout.c): out of the way of the
         * faces and below the frame, which takes the place of the last piece. */
        o->x = 0xda000;
        o->y += 0x18000;
        if (i == 10) {
            Sprite_Unload((UnkObj_0203f118 *)o);
            h1.hash = NameHash_FromString(&h1, (const s8 *)data_02103374);
            o = (Obj_0200a368 *)Sprite_Load(data_02103374, h1, 2);
            o->x = 0x2000;
            o->y = 0xc5000;
            mode = 0;
        }
#endif
        Sprite_SetCell((u8 *)o, mode);
        o->v6(0);
        o->f24 = 0;
        self->background[i] = (Sprite *)o;
    }
    n = *(s32 *)((*(u8 * *)&gRace) + 0x774);
    base = 0xd8;
    step = 0x1d;
    if (n != 6) {
        step += 0xf7;
        base = step - n * 10;
        step = 0x52 - n * 9;
    }
    for (i = 0; i < 6; i++) {
        o = 0;
        if (i < n) {
            h2.hash = NameHash_FromString(&h2, (const s8 *)data_0210365c);
            o = (Obj_0200a368 *)Sprite_Load(data_0210365c, h2, 2);
            o->x = 0x18000;
            o->y = (base + step * i) << 12;
            Sprite_SetCell((u8 *)o, 2);
            o->v6(0);
            o->f24 = 0;
        }
        self->healthCircles[i] = (Sprite *)o;
    }
    for (i = 0; i < 6; i++) {
        o = 0;
        if (i < n) {
            OS_SPrintf(name, data_02103678, kCharacters[*(s32 *)(((u8 * *)gRacers)[i] + 0x83c)].folder);
            h3.hash = NameHash_FromString(&h3, (const s8 *)name);
            OS_SPrintf(path, data_0210368c, name);
            if (!FileSystem_Exists(path)) {
                *(Str23_0200a368 *)name = data_02103694;
            }
            o = (Obj_0200a368 *)Sprite_Load(name, h3, 2);
            o->x = 0x18000;
            o->y = (base + step * i) << 12;
            Sprite_SetCell((u8 *)o, 0);
            o->f24 = 0;
        }
        self->faces[i] = (Sprite *)o;
    }
    self->isShown = 0;
    return self;
}

#pragma thumb reset
}

#pragma thumb on

s32 HudBattleHealth_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)HudBattleHealth_vtable;
    HudBattleHealth_DeleteSprites(p0, (void **)((u8 *)p0 + 0x4c), 6);
    HudBattleHealth_DeleteSprites(p0, (void **)((u8 *)p0 + 0x8), 0xb);
    HudBattleHealth_DeleteSprites(p0, (void **)((u8 *)p0 + 0x34), 6);
    return (s32)p0;
}

s32 HudBattleHealth_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)HudBattleHealth_vtable;
    HudBattleHealth_DeleteSprites(p0, (void **)((u8 *)p0 + 0x4c), 6);
    HudBattleHealth_DeleteSprites(p0, (void **)((u8 *)p0 + 0x8), 0xb);
    HudBattleHealth_DeleteSprites(p0, (void **)((u8 *)p0 + 0x34), 6);
    _ZdlPv(p0);
    return (s32)p0;
}

void HudBattleHealth_Enter(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x20))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x20));
}

void HudBattleHealth_Exit(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x24))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x24));
}

void HudBattleHealth_Update(HudBattleHealth *s) {
    s32 i;
    if (s->isShown) {
        for (i = 0; i < gRace->racerCount; i++) {
            Sprite *a = s->healthCircles[i];
            Sprite *b = s->faces[i];
            s32 r = Racer_GetHealth((s32)gRacers[i]);
            if (r == 0) {
                if (a->isVisible) {
                    s32 v = a->scaleX - 0x80;
                    if (v <= 0) {
                        a->isVisible = 0;
                        b->isVisible = 0;
                    } else {
                        a->scaleX = v;
                        a->scaleY = v;
                        b->scaleX = v;
                        b->scaleY = v;
                    }
                }
            } else {
                Sprite_SetCell((u8 *)a, r - 1);
            }
        }
    }
}

void HudBattleHealth_Draw(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) != 0) {
        HudBattleHealth_DrawSprites(p0, (void **)((u8 *)p0 + 0x4c), 6);
        HudBattleHealth_DrawSprites(p0, (void **)((u8 *)p0 + 0x34), 6);
        HudBattleHealth_DrawSprites(p0, (void **)((u8 *)p0 + 0x8), 0xb);
    }
}

void HudBattleHealth_Show(u8 *p0) {
    HudBattleHealth_ShowSprites(p0, (UnkObj_0200a6dc **)((u8 *)p0 + 0x4c), 6);
    HudBattleHealth_ShowSprites(p0, (UnkObj_0200a6dc **)((u8 *)p0 + 0x34), 6);
    HudBattleHealth_ShowSprites(p0, (UnkObj_0200a6dc **)((u8 *)p0 + 0x8), 0xb);
    *(u8 *)((u8 *)p0 + 0x7) = 1;
}

void HudBattleHealth_Hide(u8 *p0) {
    HudBattleHealth_HideSprites(p0, (UnkObj_0200a700 **)((u8 *)p0 + 0x4c), 6);
    HudBattleHealth_HideSprites(p0, (UnkObj_0200a700 **)((u8 *)p0 + 0x34), 6);
    HudBattleHealth_HideSprites(p0, (UnkObj_0200a700 **)((u8 *)p0 + 0x8), 0xb);
    *(u8 *)((u8 *)p0 + 0x7) = 0;
}

void HudBattleHealth_DeleteSprites(void *self, void **arr, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        if (arr[i] != NULL) {
            Sprite_Unload((UnkObj_0203f118 *)arr[i]);
            arr[i] = NULL;
        }
    }
}

void HudBattleHealth_DrawSprites(void *self, void **arr, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        if (arr[i] != NULL) {
            Sprite_Draw((Obj_0203d2ec *)arr[i]);
        }
    }
}
#pragma thumb reset

struct UnkObj_0200a6dc {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
};

#pragma thumb on
extern "C" void HudBattleHealth_ShowSprites(void *self, UnkObj_0200a6dc **arr, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        if (arr[i] != NULL) {
            arr[i]->f2();
        }
    }
}
#pragma thumb reset

struct UnkObj_0200a700 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
};

#pragma thumb on
extern "C" void HudBattleHealth_HideSprites(void *self, UnkObj_0200a700 **arr, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        if (arr[i] != NULL) {
            arr[i]->f3();
        }
    }
}
#pragma thumb reset

