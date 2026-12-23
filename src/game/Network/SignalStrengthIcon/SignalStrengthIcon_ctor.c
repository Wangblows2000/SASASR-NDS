// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

struct UnkStruct_0200e114_Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6(u32 a);
    u8 unk4[0xc];
    fx32 x;
    fx32 y;
    u8 unk18[8];
    u32 unk20;
    u32 unk24;
};

struct UnkStruct_0200e114 {
    void *vtbl;
    u8 unk4;
    s32 unk8;
    s16 unkC;
    u8 unkE;
    u8 unkF;
    UnkStruct_0200e114_Obj *obj;
};

extern "C" {
extern u8 SignalStrengthIcon_vtable[];
extern u32 data_027e018c;
extern u32 gRenderList;
extern char data_02103c9c[];
extern char data_02103cbc[];
extern char data_02103cec[];
extern char data_02103d08[];
s32 NetManager_GetLinkType(u32 a);
u32 NameHash_FromString(UnkStruct_Handle4 *h, const char *s);
UnkStruct_0200e114_Obj *AnimatedSprite_Load(const char *name, UnkStruct_Handle4 h, u32 a);
void Sprite_SetCell(UnkStruct_0200e114_Obj *obj, s32 n);
void RenderList_Add(u32 a, void *p, u32 b);
}

static inline void SetPos_0200e114(UnkStruct_0200e114_Obj *o, fx32 x, fx32 y) {
    o->x = x;
    o->y = y;
}

extern "C" UnkStruct_0200e114 *SignalStrengthIcon_ctor(UnkStruct_0200e114 *self) {
    self->unk4 = 1;
    self->unk8 = -1;
    self->unkC = -1;
    self->unkE = 0;
    self->vtbl = SignalStrengthIcon_vtable;
    self->unkF = 1;
    self->obj = 0;
    if (NetManager_GetLinkType(data_027e018c) != 3) {
        UnkStruct_Handle4 h;
        h.v = NameHash_FromString(&h, data_02103c9c);
        self->obj = AnimatedSprite_Load(data_02103cbc, h, 1);
    } else {
        UnkStruct_Handle4 h2;
        h2.v = NameHash_FromString(&h2, data_02103cec);
        self->obj = AnimatedSprite_Load(data_02103d08, h2, 1);
    }
    Sprite_SetCell(self->obj, 0);
    self->obj->f6(0);
    SetPos_0200e114(self->obj, 0xf5000, 0x9000);
    self->obj->unk24 = 0;
    self->obj->unk20 = 0;
    self->obj->f2();
    RenderList_Add(gRenderList, self, 3);
    return self;
}

#pragma thumb reset
