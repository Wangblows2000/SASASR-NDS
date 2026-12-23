// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

typedef struct { u32 v; } Hash_0200b670;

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

typedef struct Self_0200b670 {
    u8 pad0[0xc];
    fx32 x;
    fx32 y;
    u8 pad14[4];
    Obj_0200b670 *o[20];
} Self_0200b670;

extern "C" {
extern char data_021037ec[];
extern char data_02103800[];
extern char data_02103818[];
extern char data_02103830[];
extern char data_0210384c[];
extern char data_02103868[];
extern char data_0210387c[];
extern char data_02103894[];
extern char data_021038ac[];
extern char data_021038c4[];
extern char data_021038dc[];
extern char data_021038f4[];

u32 NameHash_FromString(Hash_0200b670 *h, const char *s);
Obj_0200b670 *Sprite_Load(const char *name, Hash_0200b670 h, s32 a);
void Sprite_SetCell(Obj_0200b670 *o, s32 mode);
}

#pragma thumb on

static inline Obj_0200b670 *Load_0200b670(const char *name)
{
    Hash_0200b670 h;
    h.v = NameHash_FromString(&h, name);
    return Sprite_Load(name, h, 1);
}

static inline void SetPos_0200b670(Obj_0200b670 *o, fx32 x, fx32 y)
{
    o->x = x;
    o->y = y;
}

extern "C" void HudItemPanel_LoadIcons(Self_0200b670 *self)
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
            Sprite_SetCell(self->o[i], 0);
            self->o[i]->v6(0);
            SetPos_0200b670(self->o[i], self->x, self->y);
            self->o[i]->f24 = 0;
        }
    }
}

#pragma thumb reset
