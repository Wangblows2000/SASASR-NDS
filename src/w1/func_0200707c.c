// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0200707c_Obj UnkStruct_0200707c_Obj;

typedef struct UnkStruct_0200707c_Vtbl {
    void *unk0;
    void (*dtor)(UnkStruct_0200707c_Obj *self);
} UnkStruct_0200707c_Vtbl;

struct UnkStruct_0200707c_Obj {
    UnkStruct_0200707c_Vtbl *vtbl;
};

typedef struct UnkStruct_0200707c {
    void *vtbl;
    u8 unk4[0x14];
    u8 unk18[4];
    void *unk1C;
    void *unk20;
    u8 unk24[0x1c];
    s32 count;
    u32 unk44;
    UnkStruct_0200707c_Obj **objs;
} UnkStruct_0200707c;

extern u8 data_021031ec[];
extern u8 data_0210320c[];
extern u32 data_021145f4;
extern u32 data_021145f8;
extern u32 data_021145fc;
extern u8 data_02118c0c[];
extern u8 data_02118c80[];
extern u32 data_027e0188;
void func_0203d634(void *p);
void func_0203f258(void *p);
void func_02064a74(void *a, u32 b);
void func_02065740(void *a, void *b);
void func_02038350(void *p);
void func_02039bd8(u32 a, void *b);

UnkStruct_0200707c *func_0200707c(UnkStruct_0200707c *self) {
    s32 i;

    self->vtbl = data_021031ec;
    func_0203d634(self->unk1C);
    func_0203d634(self->unk20);
    func_0203f258(self->unk1C);
    func_0203f258(self->unk20);
    data_021145f8 = 0;
    data_021145fc = 0;
    data_021145f4 = 0;
    for (i = 0; i < self->count; i++) {
        UnkStruct_0200707c_Obj *o = self->objs[i];
        if (o != NULL) {
            o->vtbl->dtor(o);
        }
    }
    self->count = 0;
    func_02064a74(data_02118c0c, 0x81b5abbd);
    func_02065740(data_02118c80, self->unk18);
    func_02038350(self->objs);
    self->objs = NULL;
    self->vtbl = data_0210320c;
    func_02039bd8(data_027e0188, self);
    return self;
}

#pragma thumb reset
