// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w11/netmgr.h"

#pragma thumb on

extern "C" {

extern UnkMgr_w11 *data_027e018c;
BOOL func_02043500(UnkObj_w11 *p);
void func_02043074(UnkMgr_w11 *o);

static inline BOOL isBusy(void)
{
    if (data_027e018c->f28 == 0) {
        return FALSE;
    }
    return func_02043500(data_027e018c->f28);
}

BOOL func_02043014(UnkMgr_w11 *o, BOOL force)
{
    if (isBusy()) {
        if (force) {
            func_02043074(o);
        }
        return FALSE;
    }
    o->flush(0, 0);
    return TRUE;
}

}

#pragma thumb reset
