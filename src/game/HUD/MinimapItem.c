#include <nitro/types.h>
#include "game/HUD/MinimapItem.h"
#include "engine/Core/NameHash.h"
#include "engine/Resource/File.h"
#include "engine/Sprite/Sprite.h"
#include "engine/Sprite/SpriteLoader.h"
#include "libs/NitroSDK/os/os_printf.h"

typedef struct UnkObj_0203f118 UnkObj_0203f118;

#pragma thumb on

u8 *MinimapItem_ctor(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u8 *)p0 = 0;
    return p0;
}

s32 MinimapItem_dtor(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x10);
    if (t0 != 0) {
        Sprite_Unload((UnkObj_0203f118 *)t0);
    }
    return (s32)p0;
}

void MinimapItem_Init(MinimapItem *p, s32 a, s32 c, s32 b) {
    Sprite *o;
    p->type = a;
    p->owner = (void *)c;
    p->spriteName = (const char *)b;
    {
        char name[64] = {0};
        NameHash h;
        char path[64];
        OS_SPrintf(name, data_02103aa8, p->spriteName);
        h.hash = NameHash_FromString(&h, name);
        OS_SPrintf(path, data_02103abc, name);
        if (FileSystem_Exists(path) == 0) {
            *(UnkStr23 *)name = data_02103ac4;
        }
        o = (Sprite *)Sprite_Load(name, h, 2);
    }
    p->sprite = o;
    o->x = 0x80000;
    o->y = 0x120000;
    p->sprite->priority = 1;
    if (p->type == 1) {
        p->sprite->priority = 0;
    }
    Sprite_SetCell((u8 *)p->sprite, 0);
}

void MinimapItem_Show(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x10);
    if (t0 != 0) {
        if (*(u8 *)p0 == 0) {
            ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x8))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x8));
            s32 t1 = *(u32 *)((u8 *)p0 + 0x4);
            if (t1 != 4) {
                if (t1 != 6) {
                    if (t1 != 7) {
                        *(u8 *)p0 = 1;
                    }
                }
            }
        }
    }
}

void MinimapItem_SetCell(u8 *p0, s32 cell) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x10);
    if (t0 != 0) {
        Sprite_SetCell((u8 *)t0, cell);
    }
}

void MinimapItem_SetOwner(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0xc) = p1;
}

#pragma thumb reset

