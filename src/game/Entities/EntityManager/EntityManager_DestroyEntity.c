// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w1/handle.h>

#pragma thumb on

struct UnkStruct_0200f23c_Obj {
    virtual void f0();
    virtual void f1();
    u8 unk4[0x40];
    u32 key;
};

struct UnkStruct_0200f23c {
    u8 unk0[0x248];
    UnkStruct_0200f23c_Obj *objs[256];
    s32 count;
};

static inline void RemoveAt_0200f23c(UnkStruct_0200f23c *s, s32 i) {
    UnkStruct_0200f23c_Obj *obj = s->objs[i];
    s->objs[i] = s->objs[(u32)(s->count - 1)];
    s->count--;
    if (obj != 0) {
        obj->f1();
    }
}

extern "C" void EntityManager_DestroyEntity(UnkStruct_0200f23c *s, UnkStruct_Handle4 key) {
    s32 i;
    for (i = 0; i < s->count; i++) {
        UnkStruct_0200f23c_Obj *o = s->objs[i];
        if (o->key == key.v) {
            RemoveAt_0200f23c(s, i);
            return;
        }
    }
}

#pragma thumb reset
