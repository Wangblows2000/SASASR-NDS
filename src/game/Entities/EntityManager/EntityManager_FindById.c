// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

struct UnkStruct_0200f6dc_Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    u8 unk4[0x40];
    u32 key;
    u8 unk48;
    u8 active;
};

struct UnkStruct_0200f6dc {
    u8 unk0[0x248];
    UnkStruct_0200f6dc_Obj *objs[256];
    s32 count;
    u8 paused;
};

extern "C" UnkStruct_0200f6dc_Obj *EntityManager_FindById(UnkStruct_0200f6dc *s, UnkStruct_Handle4 key) {
    s32 i;
    for (i = 0; i < s->count; i++) {
        UnkStruct_0200f6dc_Obj *o = s->objs[i];
        if (o->key == key.v) {
            return o;
        }
    }
    return 0;
}

#pragma thumb reset
