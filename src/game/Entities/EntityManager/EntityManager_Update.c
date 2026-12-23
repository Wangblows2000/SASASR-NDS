// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

struct UnkStruct_0200f69c_Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    u8 unk4[0x40];
    u32 key;
    u8 unk48;
    u8 active;
};

struct UnkStruct_0200f69c {
    u8 unk0[0x248];
    UnkStruct_0200f69c_Obj *objs[256];
    s32 count;
    u8 paused;
};

extern "C" void EntityManager_Update(UnkStruct_0200f69c *s) {
    s32 i;
    if (s->paused == 1) {
        return;
    }
    for (i = 0; i < s->count; i++) {
        UnkStruct_0200f69c_Obj *o = s->objs[i];
        if (o->active) {
            o->f2();
        }
    }
}

#pragma thumb reset
