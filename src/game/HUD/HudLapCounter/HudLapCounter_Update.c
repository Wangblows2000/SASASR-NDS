// cc: dsi/1.1 (does not match 2.0/sp2p3)
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkObj_0200acbc {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6(u32 a);
    u8 pad4[0x28 - 4];
    u8 f28;
};

struct UnkStruct_0200acbc {
    u8 pad[8];
    u8 f8;
    u8 pad9[0xc - 9];
    u32 fc;
    u32 f10;
    u8 pad14[0x28 - 0x14];
    UnkObj_0200acbc *objs[3];
};

extern "C" {
extern u8 *gGameData;
void Sprite_SetCell(UnkObj_0200acbc *o, u32 a);
void HudLapCounter_LayoutDigits(UnkStruct_0200acbc *s);
}

#pragma thumb on
extern "C" void HudLapCounter_Update(UnkStruct_0200acbc *s, u8 *p) {
    s->fc = *(u32 *)(p + 0xac0) + 1;
    s->f10 = *(u32 *)(gGameData + 0xb10);
    if (s->f10 != 0 && s->fc > s->f10) {
        s->fc = s->f10;
    }
    if (s->fc > 6) {
        s->fc = 6;
    }
    if (s->f8) {
        Sprite_SetCell(s->objs[0], s->fc);
        s->objs[0]->f6(s->fc);
        Sprite_SetCell(s->objs[2], s->f10);
        s->objs[2]->f6(s->f10);
        if (s->f10 == 0) {
            s->objs[1]->f28 = 0;
            s->objs[2]->f28 = 0;
        } else {
            s->objs[1]->f28 = 1;
            s->objs[2]->f28 = 1;
        }
        HudLapCounter_LayoutDigits(s);
    }
}
#pragma thumb reset
