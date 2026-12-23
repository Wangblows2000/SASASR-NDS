// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w11/netmgr.h"

#pragma thumb on

extern "C" {

void *WirelessHostLink_ctor(void *p, void *a, u8 *b, void *q);
void WirelessHostLink_RequestInit(u8 *p, u32 a, u32 b);
void *MultibootParent_ctor(void *p, void *a);

BOOL NetManager_StartMultibootHost(UnkMgr_w11 *o)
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
    WirelessHostLink_RequestInit((u8 *)p, 0, 4);
    o->f10 = NetHeap_Alloc(o->f0, 0x3c, 0x44);
    p = _ZnwmPv(0x3c, o->f10);
    if (p != 0) {
        p = MultibootParent_ctor(p, o->f0);
    }
    o->f14 = p;
    *(void **)(o->f1c + 0x31dc) = p;
    return TRUE;
}

}

#pragma thumb reset
