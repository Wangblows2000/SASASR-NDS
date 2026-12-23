// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/HUD/HudItemPanel.h"
#include "engine/Core/NameHash.h"
#include "engine/Sprite/ObjVram.h"
#include "engine/Sprite/Sprite.h"
#include "engine/Sprite/SpriteLoader.h"
#include "game/Items/Pickup.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Obj_0203d2ec Obj_0203d2ec;
typedef struct UnkObj_0203f118 UnkObj_0203f118;

extern "C" void _ZdlPv(void *p);

#pragma optimize_for_size on
#pragma thumb on

HudItemPanel *HudItemPanel_dtor(HudItemPanel *p) {
    s32 i;
    p->vtable = HudItemPanel_vtable;
    if (p->multiplier != NULL) {
        Sprite_Unload((UnkObj_0203f118 *)p->multiplier);
    }
    for (i = 0; i < 20; i++) {
        if (p->icons[i] != NULL) {
            Sprite_Unload((UnkObj_0203f118 *)p->icons[i]);
        }
    }

    return p;
}

HudItemPanel *HudItemPanel_deletingDtor(HudItemPanel *p) {
    s32 i;
    p->vtable = HudItemPanel_vtable;
    if (p->multiplier != NULL) {
        Sprite_Unload((UnkObj_0203f118 *)p->multiplier);
    }
    for (i = 0; i < 20; i++) {
        if (p->icons[i] != NULL) {
            Sprite_Unload((UnkObj_0203f118 *)p->icons[i]);
        }
    }
    _ZdlPv(p);
    return p;
}

#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void HudItemPanel_Enter(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x20))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x20));
}

void HudItemPanel_Exit(u8 *p0) {
    ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)p0 + 0x24))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x24));
}

void HudItemPanel_unk_0200b4f8(void) {
}

void HudItemPanel_unk_0200b4fc(void) {
}

#pragma thumb reset

struct Model_0200b500 {
    virtual void v0(); virtual void v1();
    virtual void Show(); virtual void Hide();
    virtual void v4(); virtual void v5();
    virtual void SetMode(s32);
};

struct Obj_0200b500_HudItemPanel_Update {
    u8 pad0[7];
    u8 f7;
    s32 f8;
    u8 padc[8];
    Model_0200b500 *f14;
    Model_0200b500 *parts[1];
};

#pragma thumb on

void HudItemPanel_Update(Obj_0200b500_HudItemPanel_Update *o, u8 *p)
{
    s32 id = *(s32 *)(p + 0x938);
    s32 c;
    s32 n;

    if (!o->f7) {
        return;
    }
    if (id >= 0x21) {
        id = 0;
    }
    if (Pickup_IsAllStar(id)) {
        id = 0x12;
    }
    if (id != o->f8) {
        if (o->f8 != 0 && o->parts[o->f8] != 0) {
            o->parts[o->f8]->Hide();
        }
        if (id != 0) {
            if (o->f14 != 0) {
                o->f14->Show();
            }
            if (o->parts[id] != 0) {
                o->parts[id]->Show();
            }
            ObjVram_unk_0203f56c();
        } else if (o->f14 != 0) {
            o->f14->Hide();
        }
        o->f8 = id;
    }
    c = o->f8;
    if (c != 0) {
        if ((c == 2 || c == 6 || c == 8 || c == 12 || c == 14) && (n = *(s32 *)(p + 0x878)) > 1) {
            if (n == 2) {
                o->f14->SetMode(1);
                Sprite_SetCell((u8 *)o->f14, 1);
            } else if (n == 3) {
                o->f14->SetMode(2);
                Sprite_SetCell((u8 *)o->f14, 2);
            }
        } else {
            o->f14->SetMode(0);
            Sprite_SetCell((u8 *)o->f14, 0);
        }
    }
}

void HudItemPanel_Draw(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) != 0) {
        if (*(u32 *)((u8 *)p0 + 0x8) != 0) {
            s32 t0 = *(u32 *)((u8 *)p0 + 0x14);
            if (t0 != 0) {
                Sprite_Draw((Obj_0203d2ec *)t0);
            }
            s32 t1 = *(u32 *)((u8 *)((s32)p0 + (*(u32 *)((u8 *)p0 + 0x8) << 2)) + 0x18);
            if (t1 != 0) {
                Sprite_Draw((Obj_0203d2ec *)t1);
            }
        }
    }
}

void HudItemPanel_Show(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) == 0) {
        if (*(u32 *)((u8 *)p0 + 0x8) != 0) {
            s32 t0 = *(u32 *)((u8 *)p0 + 0x14);
            if (t0 != 0) {
                ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0x8))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x8));
            }
            s32 t1 = *(u32 *)((u8 *)((s32)p0 + (*(u32 *)((u8 *)p0 + 0x8) << 2)) + 0x18);
            if (t1 != 0) {
                ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0x8))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x8));
            }
        }
        *(u8 *)((u8 *)p0 + 0x7) = 1;
    }
}

void HudItemPanel_Hide(u8 *p0) {
    if (*(u8 *)((u8 *)p0 + 0x7) != 0) {
        if (*(u32 *)((u8 *)p0 + 0x8) != 0) {
            s32 t0 = *(u32 *)((u8 *)p0 + 0x14);
            if (t0 != 0) {
                ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t0 + 0xc))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0xc));
            }
            s32 t1 = *(u32 *)((u8 *)((s32)p0 + (*(u32 *)((u8 *)p0 + 0x8) << 2)) + 0x18);
            if (t1 != 0) {
                ((s32 (*)(...))*(u32 *)((u8 *)*(u32 *)t1 + 0xc))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0xc));
            }
        }
        *(u8 *)((u8 *)p0 + 0x7) = 0;
    }
}

#pragma thumb reset

struct Obj_0200b670 {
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

struct Self_0200b670_HudItemPanel_LoadIcons {
    u8 pad0[0xc];
    fx32 x;
    fx32 y;
    u8 pad14[4];
    Obj_0200b670 *o[20];
};

#pragma thumb on

static inline Obj_0200b670 *Load_0200b670(const char *name)
{
    NameHash h;
    h.hash = NameHash_FromString(&h, (const s8 *)name);
    return (Obj_0200b670 *)Sprite_Load(name, h, 1);
}

static inline void SetPos_0200b670(Obj_0200b670 *o, fx32 x, fx32 y)
{
    o->x = x;
    o->y = y;
}

extern "C" void HudItemPanel_LoadIcons(Self_0200b670_HudItemPanel_LoadIcons *self)
{
    s32 i;

    for (i = 0; i < 20; i++) {
        self->o[i] = 0;
    }
    self->o[1] = Load_0200b670(data_021037ec);
    self->o[2] = Load_0200b670(data_021037ec);
    self->o[5] = Load_0200b670(data_02103800);
    self->o[6] = Load_0200b670(data_02103800);
    self->o[7] = Load_0200b670(data_02103818);
    self->o[8] = Load_0200b670(data_02103818);
    self->o[9] = Load_0200b670(data_02103830);
    self->o[10] = Load_0200b670(data_0210384c);
    self->o[13] = Load_0200b670(data_02103868);
    self->o[14] = Load_0200b670(data_02103868);
    self->o[15] = Load_0200b670(data_0210387c);
    self->o[17] = 0;
    self->o[3] = Load_0200b670(data_02103894);
    self->o[4] = Load_0200b670(data_021038ac);
    self->o[11] = Load_0200b670(data_021038c4);
    self->o[12] = Load_0200b670(data_021038c4);
    self->o[16] = 0;
    self->o[19] = Load_0200b670(data_021038dc);
    self->o[18] = Load_0200b670(data_021038f4);
    for (i = 0; i < 20; i++) {
        if (self->o[i]) {
            Sprite_SetCell((u8 *)self->o[i], 0);
            self->o[i]->v6(0);
            SetPos_0200b670(self->o[i], self->x, self->y);
            self->o[i]->f24 = 0;
        }
    }
}

#pragma thumb reset

