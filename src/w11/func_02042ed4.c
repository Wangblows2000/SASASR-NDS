// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w11/netmgr.h"

#pragma thumb on

extern "C" {

void *func_0204056c(void *p, void *a);

BOOL func_02042ed4(UnkMgr_w11 *o)
{
    void *p;
    o->flush(0, 0);
    if (o->f28 != 0) {
        return FALSE;
    }
    o->fc = func_02043668(o->f0, 0x1c, 0x45);
    p = func_02038334(0x1c, o->fc);
    if (p != 0) {
        p = func_0204056c(p, o->f0);
    }
    o->f20 = p;
    return TRUE;
}

}

#pragma thumb reset
