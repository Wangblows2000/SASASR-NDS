// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w11/netmgr.h"

#pragma thumb on

extern "C" {

void *WirelessHostLink_ctor(void *p, void *a, u8 *b, void *q);
void WirelessHostLink_RequestInit(u8 *p, u8 a, u8 b);

BOOL NetManager_StartHostLink(UnkMgr_w11 *o, u8 a, u8 b)
{
    void *p;
    o->flush(0, 0);
    if (o->f28 != 0) {
        return FALSE;
    }
    o->f8 = NetHeap_Alloc(o->f0, 0x31e4, 0x43);
    p = _ZnwmPv(0x31e4, o->f8);
    if (p != 0) {
        p = WirelessHostLink_ctor(p, o->f0, o->f4, o->q);
    }
    o->f1c = (u8 *)p;
    o->f28 = (UnkObj_w11 *)p;
    *(void **)((u8 *)p + 0x3190) = o->f20;
    WirelessHostLink_RequestInit(o->f1c, a, b);
    return TRUE;
}

}

#pragma thumb reset
