// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w11/netmgr.h"

#pragma thumb on

extern "C" {

void *func_020453a4(void *p, void *a, u8 *b, void *q);
void func_020455ec(void *p);

BOOL func_02042f38(UnkMgr_w11 *o)
{
    void *p;
    o->flush(0, 0);
    if (o->f28 != 0) {
        return FALSE;
    }
    o->f8 = func_02043668(o->f0, 0x3f1c, 0x47);
    p = func_02038334(0x3f1c, o->f8);
    if (p != 0) {
        p = func_020453a4(p, o->f0, o->f4, o->q);
    }
    o->f24 = (u32)p;
    o->f28 = (UnkObj_w11 *)p;
    *(void **)((u8 *)p + 0x3190) = o->f20;
    func_020455ec((void *)o->f24);
    return TRUE;
}

}

#pragma thumb reset
