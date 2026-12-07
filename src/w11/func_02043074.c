// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w11/netmgr.h"

#pragma thumb on

extern "C" {

void func_020405dc(void *p);
void func_020435a4(UnkObj_w11 *p);
void func_020418cc(u8 *p);
BOOL func_0204350c(UnkObj_w11 *p);
void func_020407b0(void *p);
void func_020436c4(void *heap, void *p);
void func_02041810(u8 *p);

void func_02043074(UnkMgr_w11 *o)
{
    if (o->f20 != 0) {
        func_020405dc(o->f20);
    }
    if (o->f28 != 0) {
        func_020435a4(o->f28);
        func_020418cc(o->f4);
        if (!func_0204350c(o->f28)) {
            o->f28->v0();
            if (o->f14 != 0) {
                func_020407b0(o->f14);
                func_020436c4(o->f0, o->f10);
            }
            o->f14 = 0;
            o->f10 = 0;
            if (o->f20 != 0) {
                func_020436c4(o->f0, o->fc);
            }
            o->f20 = 0;
            o->fc = 0;
            func_020436c4(o->f0, o->f8);
            o->f28 = 0;
            o->f24 = 0;
            o->f1c = 0;
            o->f18 = 0;
            o->f14 = 0;
            func_02041810(o->f4);
        }
    }
}

}

#pragma thumb reset
