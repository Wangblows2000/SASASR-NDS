// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w11/netmgr.h"

#pragma thumb on

extern "C" {

void *func_02046f88(void *p, void *a, u8 *b, void *q);
void func_02047160(u8 *p, u32 a, u32 b);
void *func_02040758(void *p, void *a);

BOOL func_02042e28(UnkMgr_w11 *o)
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
    func_02047160((u8 *)p, 0, 4);
    o->f10 = func_02043668(o->f0, 0x3c, 0x44);
    p = func_02038334(0x3c, o->f10);
    if (p != 0) {
        p = func_02040758(p, o->f0);
    }
    o->f14 = p;
    *(void **)(o->f1c + 0x31dc) = p;
    return TRUE;
}

}

#pragma thumb reset
