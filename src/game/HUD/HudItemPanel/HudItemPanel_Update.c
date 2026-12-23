// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Model_0200b500 {
    virtual void v0(); virtual void v1();
    virtual void Show(); virtual void Hide();
    virtual void v4(); virtual void v5();
    virtual void SetMode(s32);
};

struct Obj_0200b500 {
    u8 pad0[7];
    u8 f7;
    s32 f8;
    u8 padc[8];
    Model_0200b500 *f14;
    Model_0200b500 *parts[1];
};

extern "C" {
BOOL Pickup_IsAllStar(s32 id);
void ObjVram_unk_0203f56c(void);
void Sprite_SetCell(Model_0200b500 *, s32);
void HudItemPanel_Update(Obj_0200b500 *o, u8 *p);
}

#pragma thumb on

void HudItemPanel_Update(Obj_0200b500 *o, u8 *p)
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
                Sprite_SetCell(o->f14, 1);
            } else if (n == 3) {
                o->f14->SetMode(2);
                Sprite_SetCell(o->f14, 2);
            }
        } else {
            o->f14->SetMode(0);
            Sprite_SetCell(o->f14, 0);
        }
    }
}

#pragma thumb reset
