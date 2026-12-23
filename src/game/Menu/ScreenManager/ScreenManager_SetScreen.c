// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkObj_0203b2e0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};

struct UnkStruct_0203b2e0 {
    UnkObj_0203b2e0 *tab[2];
    UnkObj_0203b2e0 *cur;
};

#pragma thumb on
extern "C" void ScreenManager_SetScreen(UnkStruct_0203b2e0 *p, s32 i)
{
    UnkObj_0203b2e0 *o = p->tab[i];
    p->cur = o;
    o->v2();
}
#pragma thumb reset
