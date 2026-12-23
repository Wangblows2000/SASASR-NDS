// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

struct UnkStruct_0200f718_Type {
    u32 v;
    UnkStruct_0200f718_Type() {}
    UnkStruct_0200f718_Type(const UnkStruct_0200f718_Type &o) : v(o.v) {}
    bool operator==(const UnkStruct_Handle4 &h) const { return v == h.v; }
};

struct UnkStruct_0200f718_Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual UnkStruct_0200f718_Type GetType();
};

struct UnkStruct_0200f718 {
    u8 unk0[0x248];
    UnkStruct_0200f718_Obj *objs[256];
    s32 count;
};

extern "C" UnkStruct_0200f718_Obj *EntityManager_FindFirstByType(UnkStruct_0200f718 *s, UnkStruct_Handle4 type) {
    s32 i;
    for (i = 0; i < s->count; i++) {
        if (s->objs[i]->GetType() == type) {
            return s->objs[i];
        }
    }
    return 0;
}

#pragma thumb reset
