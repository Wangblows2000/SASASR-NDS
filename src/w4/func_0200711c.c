// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkStruct_0200711c_Child {
    virtual void f0();
    virtual void f1();
};

struct UnkStruct_0200711c {
    void *vtbl;
    u8 unk4[0x14];
    u8 unk18[4];
    u32 unk1C;
    u32 unk20;
    u8 unk24[0x1c];
    s32 numChildren;
    u32 unk44;
    UnkStruct_0200711c_Child **children;
};

extern "C" {
extern u8 data_021031ec[];
extern u8 data_0210320c[];
extern u32 data_021145f8;
extern u32 data_021145fc;
extern u32 data_021145f4;
extern u8 data_02118c0c[];
extern u8 data_02118c80[];
extern u32 data_027e0188;
void func_0203d634(u32 a);
void func_0203f258(u32 a);
void func_02064a74(void *a, u32 hash);
void func_02065740(void *a, void *b);
void func_02038350(void *p);
void func_02039bd8(u32 a, void *p);
void func_02038344(void *p);
}

extern "C" UnkStruct_0200711c *func_0200711c(UnkStruct_0200711c *self) {
    s32 i;
    self->vtbl = data_021031ec;
    func_0203d634(self->unk1C);
    func_0203d634(self->unk20);
    func_0203f258(self->unk1C);
    func_0203f258(self->unk20);
    data_021145f8 = 0;
    data_021145fc = 0;
    data_021145f4 = 0;
    for (i = 0; i < self->numChildren; i++) {
        if (self->children[i] != 0) {
            self->children[i]->f1();
        }
    }
    self->numChildren = 0;
    func_02064a74(data_02118c0c, 0x81b5abbd);
    func_02065740(data_02118c80, self->unk18);
    func_02038350(self->children);
    self->children = 0;
    self->vtbl = data_0210320c;
    func_02039bd8(data_027e0188, self);
    func_02038344(self);
    return self;
}

#pragma thumb reset
