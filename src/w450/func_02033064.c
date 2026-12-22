// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_02033064 {
    u32 v;
};

struct Obj_02033064 {
    virtual void f0();
    virtual void f1();
    u8 pad4[0x40];
    Hash_02033064 key;
};

struct Self_02033064 {
    void *vtbl;
    u8 pad4[0x50];
    Obj_02033064 *a[32];
    Obj_02033064 *b[32];
    s32 count;
    u8 pad158[0x10];
    void *f168;
    u8 pad16c[0x28];
    Obj_02033064 *f194;
    u8 pad198[0x265c - 0x198];
    Obj_02033064 *objs[48];
    s32 numObjs;
};

extern "C" {
extern u8 data_02106f0c[];
extern s32 data_02114ed8;
extern s32 *data_027e0094;
extern const char data_0210702c[];
extern Hash_02033064 data_02106ebc;
extern void *data_021145cc;
extern const char data_02106fe4[];
extern void *data_027e0060;

u32 func_0203b000(Hash_02033064 *, const char *);
s32 func_02005c60(void *, Hash_02033064, Hash_02033064);
void func_0200f23c(void *, Hash_02033064);
void func_02005aac(void *, Hash_02033064);
void func_02038350(void *);
void *func_0200ef00(void *);
void func_02038344(void *);
Self_02033064 *func_02033064(Self_02033064 *self);
}

#pragma thumb on

static inline Hash_02033064 MakeHash_02033064(const char *s)
{
    Hash_02033064 h;
    h.v = func_0203b000(&h, s);
    return h;
}

static inline Hash_02033064 GetKey_02033064(Obj_02033064 *o)
{
    Hash_02033064 h;
    h.v = o->key.v;
    return h;
}

static inline void Delete_02033064(Obj_02033064 *o)
{
    if (o != 0) {
        o->f1();
    }
}

Self_02033064 *func_02033064(Self_02033064 *self)
{
    s32 i;

    self->vtbl = data_02106f0c;
    data_02114ed8 = 0;
    *data_027e0094 = -1;
    func_02005c60(data_021145cc, data_02106ebc, MakeHash_02033064(data_0210702c));
    func_02005c60(data_021145cc, data_02106ebc, MakeHash_02033064(data_02106fe4));
    for (i = 0; i < self->numObjs; i++) {
        func_0200f23c(data_027e0060, GetKey_02033064(self->objs[i]));
    }
    for (i = 0; i < self->count; i++) {
        Delete_02033064(self->a[i]);
        Delete_02033064(*(Obj_02033064 **)((u8 *)self->b + i * 4));
    }
    Delete_02033064(self->f194);
    func_02005aac(data_021145cc, data_02106ebc);
    func_02038350(self->f168);
    self->f168 = 0;
    func_0200ef00(self);
    func_02038344(self);
    return self;
}

#pragma thumb reset
