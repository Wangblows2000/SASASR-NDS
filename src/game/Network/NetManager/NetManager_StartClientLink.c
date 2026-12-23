// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w11/netmgr.h"

#pragma thumb on

extern "C" {

void *WirelessClientLink_ctor(void *p, void *a, u8 *b, void *q);
void WirelessClientLink_RequestInit(void *p);

BOOL NetManager_StartClientLink(UnkMgr_w11 *o)
{
    void *p;
    o->flush(0, 0);
    if (o->f28 != 0) {
        return FALSE;
    }
    o->f8 = NetHeap_Alloc(o->f0, 0x3f1c, 0x47);
    p = _ZnwmPv(0x3f1c, o->f8);
    if (p != 0) {
        p = WirelessClientLink_ctor(p, o->f0, o->f4, o->q);
    }
    o->f24 = (u32)p;
    o->f28 = (UnkObj_w11 *)p;
    *(void **)((u8 *)p + 0x3190) = o->f20;
    WirelessClientLink_RequestInit((void *)o->f24);
    return TRUE;
}

}

#pragma thumb reset
