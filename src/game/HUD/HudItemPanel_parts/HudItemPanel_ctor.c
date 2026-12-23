// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
// HudItemPanel_ctor main 0x0200b410: diff 59 bytes, 37 insns, 108/104 bytes, cc 2.0/sp2p3, from src/w3/HudItemPanel_ctor.c 2026-12-07T20:14:41
#include <nitro/types.h>
#include "game/HUD/HudItemPanel.h"
#include "engine/Core/NameHash.h"
#include "engine/Sprite/Sprite.h"
#include "engine/Sprite/SpriteLoader.h"

typedef struct Self_0200b670_HudItemPanel_LoadIcons Self_0200b670_HudItemPanel_LoadIcons;

#pragma thumb on

UnkStruct_0200b410 *HudItemPanel_ctor(UnkStruct_0200b410 *p, s32 a, s32 b) {
    NameHash h;
    UnkObj_0200b410 *o;
    s32 i;
    const char *name;
    p->vt = HudItemPanel_vtable;
    name = data_021037d0;
    h.hash = NameHash_FromString(&h, name);
    o = (UnkObj_0200b410 *)Sprite_Load(name, h, 1);
    p->obj = o;
    o->a = a;
    o->b = b;
    Sprite_SetCell((u8 *)p->obj, 0);
    p->obj->vt[6](p->obj, 0);
    p->obj->f24 = 0;
    for (i = 0; i < 20; i++) {
        p->items[i] = NULL;
    }
    p->a = a;
    p->b = b;
    p->f8 = 0;
    p->f7 = 0;
    HudItemPanel_LoadIcons((Self_0200b670_HudItemPanel_LoadIcons *)p);
    return p;
}

#pragma thumb reset
