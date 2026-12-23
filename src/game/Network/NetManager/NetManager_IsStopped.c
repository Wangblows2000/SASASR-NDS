// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w11/netmgr.h"

#pragma thumb on

extern "C" {

extern UnkMgr_w11 *data_027e018c;
BOOL NetLink_GetType(UnkObj_w11 *p);
void NetManager_Update(UnkMgr_w11 *o);

static inline BOOL isBusy(void)
{
    if (data_027e018c->f28 == 0) {
        return FALSE;
    }
    return NetLink_GetType(data_027e018c->f28);
}

BOOL NetManager_IsStopped(UnkMgr_w11 *o, BOOL force)
{
    if (isBusy()) {
        if (force) {
            NetManager_Update(o);
        }
        return FALSE;
    }
    o->flush(0, 0);
    return TRUE;
}

}

#pragma thumb reset
