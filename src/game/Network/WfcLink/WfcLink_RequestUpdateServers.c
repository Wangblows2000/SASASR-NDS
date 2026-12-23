// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkThr_02043aec {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual BOOL v3();
};

extern "C" {

void *NetLink_NewMessage(UnkThr_02043aec *o, u16 size);
BOOL NetLink_PostMessage(UnkThr_02043aec *o, void *msg, s32 max);

void WfcLink_RequestUpdateServers(UnkThr_02043aec *o)
{
    if (((u8 *)o)[0x31af] == 0 && !o->v3()) {
        NetLink_PostMessage(o, NetLink_NewMessage(o, 8), 0x28);
    }
}

}

#pragma thumb reset
