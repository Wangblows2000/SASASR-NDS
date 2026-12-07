// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w15/sglcpp.h"

#pragma thumb on

extern "C" {
void func_020d72bc(void *m);
void func_020d72f8(void *m);

void func_02053ea4(UnkSglCpp_w15 *p, s32 a) {
    func_020d72bc(p->f24);
    ((UnkSglSubCpp_w15 *)&p->sub)->v0(a);
    func_020d72f8(p->f24);
}
}

#pragma thumb reset
