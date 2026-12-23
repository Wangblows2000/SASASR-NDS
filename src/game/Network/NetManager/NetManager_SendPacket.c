// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkObj_020431f4 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual s32 v6(s32, s32, s32);
};

struct UnkStruct_020431f4 {
    u8 pad[0x28];
    UnkObj_020431f4 *obj;
};

#pragma thumb on
extern "C" s32 NetManager_SendPacket(UnkStruct_020431f4 *p, s32 a, s32 b, s32 c)
{
    if (p->obj == NULL)
        return 0;
    return p->obj->v6(a, b, c);
}
#pragma thumb reset
