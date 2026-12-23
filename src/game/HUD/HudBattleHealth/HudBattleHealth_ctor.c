// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

typedef struct { u32 v; } Hash_0200a368;
typedef struct { char c[0x17]; } Str23_0200a368;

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

typedef struct Ent_02106130 {
    const char *name;
    u8 pad[0x14];
} Ent_02106130;

typedef struct Self_0200a368 {
    void *vtbl;
    u8 pad4[3];
    u8 f7;
    Obj_0200a368 *a[11];
    Obj_0200a368 *b[6];
    Obj_0200a368 *c[6];
} Self_0200a368;

extern "C" {
extern u8 HudBattleHealth_vtable[];
extern char data_02103638[];
extern char data_0210365c[];
extern char data_02103678[];
extern char data_0210368c[];
extern Str23_0200a368 data_02103694;
extern Ent_02106130 kCharacters[];
extern u8 *gRace;
extern u8 *gRacers[];

u32 NameHash_FromString(Hash_0200a368 *h, const char *s);
Obj_0200a368 *Sprite_Load(const char *name, Hash_0200a368 h, s32 a);
void Sprite_SetCell(Obj_0200a368 *o, s32 mode);
s32 OS_SPrintf(char *dst, const char *fmt, ...);
BOOL FileSystem_Exists(const char *path);

#pragma thumb on

Self_0200a368 *HudBattleHealth_ctor(Self_0200a368 *self)
{
    char name[0x40];
    char path[0x40];
    Hash_0200a368 h3;
    Hash_0200a368 h1;
    Hash_0200a368 h2;
    s32 base;
    s32 step;
    s32 n;
    s32 i;
    Obj_0200a368 *o;

    self->vtbl = HudBattleHealth_vtable;
    for (i = 0; i < 11; i++) {
        s32 mode;
        h1.v = NameHash_FromString(&h1, data_02103638);
        o = Sprite_Load(data_02103638, h1, 2);
        o->x = 0x8000;
        o->y = ((i << 4) + 0xc8) << 12;
        if (i == 0) {
            mode = 0;
        } else if (i == 10) {
            mode = 2;
        } else {
            mode = 1;
        }
        Sprite_SetCell(o, mode);
        o->v6(0);
        o->f24 = 0;
        self->a[i] = o;
    }
    n = *(s32 *)(gRace + 0x774);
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
            h2.v = NameHash_FromString(&h2, data_0210365c);
            o = Sprite_Load(data_0210365c, h2, 2);
            o->x = 0x18000;
            o->y = (base + step * i) << 12;
            Sprite_SetCell(o, 2);
            o->v6(0);
            o->f24 = 0;
        }
        self->b[i] = o;
    }
    for (i = 0; i < 6; i++) {
        o = 0;
        if (i < n) {
            OS_SPrintf(name, data_02103678, kCharacters[*(s32 *)(gRacers[i] + 0x83c)].name);
            h3.v = NameHash_FromString(&h3, name);
            OS_SPrintf(path, data_0210368c, name);
            if (!FileSystem_Exists(path)) {
                *(Str23_0200a368 *)name = data_02103694;
            }
            o = Sprite_Load(name, h3, 2);
            o->x = 0x18000;
            o->y = (base + step * i) << 12;
            Sprite_SetCell(o, 0);
            o->f24 = 0;
        }
        self->c[i] = o;
    }
    self->f7 = 0;
    return self;
}

#pragma thumb reset
}
