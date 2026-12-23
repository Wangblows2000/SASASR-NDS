// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w11/netmgr.h"

#pragma thumb on

extern "C" {

u8 *WfcLink_ctor(void *p, void *a, u8 *b, void *q, u32 arg, u8 *c);
void WfcLink_RequestLogin(u8 *p);

BOOL NetManager_StartWfcLink(UnkMgr_w11 *o, u32 arg)
{
    void *p;
    o->flush(0, 0);
    if (o->f28 != 0) {
        return FALSE;
    }
    o->f8 = NetHeap_Alloc(o->f0, 0x3374, 0x42);
    p = _ZnwmPv(0x3374, o->f8);
    if (p != 0) {
        p = WfcLink_ctor(p, o->f0, o->f4, o->q, arg, *(u8 **)((u8 *)o + 4) + 0x440);
    }
    o->f18 = (u8 *)p;
    o->f28 = (UnkObj_w11 *)p;
    *(void **)((u8 *)p + 0x3190) = o->f20;
    WfcLink_RequestLogin(o->f18);
    return TRUE;
}

}

#pragma thumb reset
