// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_02044328 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void *v5(u32 idx);
};

struct UnkSub_02044328 {
    u8 pad[0x28];
    UnkObj_02044328 *f28;
};

struct UnkStruct_02044328 {
    u8 pad[0x3370];
    UnkSub_02044328 *f3370;
};

extern "C" {

void DWC_GetFriendStatusSC(void *p, u8 *out, u8 *r, s32 d);

u8 WfcLink_GetFriendPlayerCount(UnkStruct_02044328 *o, u32 idx, u8 *out)
{
    u8 r = 0;
    if (idx < 0x40) {
        DWC_GetFriendStatusSC(o->f3370->f28->v5(idx), out, &r, 0);
    } else {
        *out = 0;
    }
    return r;
}

}

#pragma thumb reset
