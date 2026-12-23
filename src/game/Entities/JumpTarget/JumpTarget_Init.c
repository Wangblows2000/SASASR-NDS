// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkObj_02017b7c {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13();
    virtual void v14(s32 a);
};

extern "C" {
void Entity_Init(UnkObj_02017b7c *o);
BOOL JumpTarget_Init(UnkObj_02017b7c *o);
}

#pragma thumb on

BOOL JumpTarget_Init(UnkObj_02017b7c *o)
{
    Entity_Init(o);
    o->v14(0);
    return TRUE;
}

#pragma thumb reset
