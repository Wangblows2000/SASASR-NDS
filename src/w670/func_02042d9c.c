// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w11/netmgr.h"

#pragma thumb on

extern "C" {

void *func_02046f88(void *p, void *a, u8 *b, void *q);
void func_02047160(u8 *p, u8 a, u8 b);

BOOL func_02042d9c(UnkMgr_w11 *o, u8 a, u8 b)
{
    void *p;
    o->flush(0, 0);
    if (o->f28 != 0) {
        return FALSE;
    }
    o->f8 = func_02043668(o->f0, 0x31e4, 0x43);
    p = func_02038334(0x31e4, o->f8);
    if (p != 0) {
        p = func_02046f88(p, o->f0, o->f4, o->q);
    }
    o->f1c = (u8 *)p;
    o->f28 = (UnkObj_w11 *)p;
    *(void **)((u8 *)p + 0x3190) = o->f20;
    func_02047160(o->f1c, a, b);
    return TRUE;
}

}

#pragma thumb reset
