// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w1/handle.h>

struct UnkObj_0200d458 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual void Show(s32 a);
    u8 pad4[0x10 - 4];
    s32 f10;
    s32 f14;
    u8 pad18[0x24 - 0x18];
    s32 f24;
};

struct UnkG_0200d458 {
    u8 pad0[0xb10];
    u32 fb10;
};

struct UnkStruct_0200d458 {
    u8 f0;
    u8 pad1[3];
    u32 f4;
    s32 f8;
    u8 padc[0x20 - 0xc];
    s32 f20;
    s32 f24;
    UnkObj_0200d458 *f28;
    UnkObj_0200d458 *f2c[5];
    UnkObj_0200d458 *f40[5];
    UnkObj_0200d458 *f54[8];
    UnkObj_0200d458 *f74[1][8];
};

extern "C" {

extern UnkG_0200d458 *gGameData;
extern char data_02103c18[];
extern char data_02103c38[];

void GetLocalizedSpriteName(const char *a, char *b);
u32 NameHash_FromString(UnkStruct_Handle4 *h, const char *s);
UnkObj_0200d458 *Sprite_Load(const char *s, UnkStruct_Handle4 h, u8 n);
UnkObj_0200d458 *AnimatedSprite_Load(const char *s, UnkStruct_Handle4 h, s32 n);
void Sprite_SetCell(UnkObj_0200d458 *o, s32 n);
void LapTimesPanel_Load(UnkStruct_0200d458 *self);

}

#pragma thumb on

static inline void SetPos_0200d458(UnkObj_0200d458 *o, fx32 x, fx32 y)
{
    o->f10 = x;
    o->f14 = y;
}

static inline void MakeRow_0200d458(UnkObj_0200d458 **row, s32 n, s32 m, fx32 y)
{
    s32 i;
    for (i = 0; i < 8; i++) {
        UnkStruct_Handle4 h;
        h.v = NameHash_FromString(&h, data_02103c38);
        row[i] = AnimatedSprite_Load(data_02103c38, h, n);
        Sprite_SetCell(row[i], m);
        row[i]->Show(m);
        SetPos_0200d458(row[i], 0x9e000, y);
        row[i]->f24 = m;
    }
}

void LapTimesPanel_Load(UnkStruct_0200d458 *self)
{
    char name[64];
    UnkStruct_Handle4 h;
    fx32 y;
    s32 i;
    s32 k;
    u32 j;
    UnkObj_0200d458 *o;

    self->f4 = gGameData->fb10;
    GetLocalizedSpriteName(data_02103c18, name);
    y = 0xd4000;
    h.v = NameHash_FromString(&h, name);
    o = Sprite_Load(name, h, 2);
    self->f28 = o;
    SetPos_0200d458(o, 0x11000, y);
    Sprite_SetCell(self->f28, 0);
    self->f28->Show(0);
    self->f28->f24 = 0;
    for (i = 0; i < 8; i++) {
        UnkStruct_Handle4 h2;
        h2.v = NameHash_FromString(&h2, data_02103c38);
        self->f54[i] = AnimatedSprite_Load(data_02103c38, h2, 2);
        Sprite_SetCell(self->f54[i], 0);
        self->f54[i]->Show(0);
        SetPos_0200d458(self->f54[i], 0x9e000, y);
        self->f54[i]->f24 = 0;
    }
    for (k = 2, j = 0; j < self->f4; k++, j++) {
        {
            UnkStruct_Handle4 h3;
            h3.v = NameHash_FromString(&h3, name);
            self->f2c[j] = Sprite_Load(name, h3, 2);
            SetPos_0200d458(self->f2c[j], 0x12000, y + 0x12000);
            Sprite_SetCell(self->f2c[j], 1);
            self->f2c[j]->Show(1);
            self->f2c[j]->f24 = 0;
        }
        y += 0x1c000;
        {
            UnkStruct_Handle4 h4;
            h4.v = NameHash_FromString(&h4, name);
            o = Sprite_Load(name, h4, 2);
            self->f40[j] = o;
            SetPos_0200d458(o, 0x11000, y);
            Sprite_SetCell(self->f40[j], k);
            self->f40[j]->Show(k);
            self->f40[j]->f24 = 0;
        }
        MakeRow_0200d458(self->f74[j], 2, 0, y);
    }
    self->f20 = self->f8;
    self->f24 = 0;
    self->f0 = 0;
}

#pragma thumb reset
