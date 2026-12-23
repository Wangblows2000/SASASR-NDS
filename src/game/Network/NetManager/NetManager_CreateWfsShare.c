// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w11/netmgr.h"

#pragma thumb on

extern "C" {

void *WfsShare_ctor(void *p, void *a);

BOOL NetManager_CreateWfsShare(UnkMgr_w11 *o)
{
    void *p;
    o->flush(0, 0);
    if (o->f28 != 0) {
        return FALSE;
    }
    o->fc = NetHeap_Alloc(o->f0, 0x1c, 0x45);
    p = _ZnwmPv(0x1c, o->fc);
    if (p != 0) {
        p = WfsShare_ctor(p, o->f0);
    }
    o->f20 = p;
    return TRUE;
}

}

#pragma thumb reset
