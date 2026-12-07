// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w15/sglcpp.h"

#pragma thumb on

extern "C" {
void func_020d72bc(void *m);
void func_0205e880(UnkSglSub_w15 *s);

void func_02053f00(UnkSglCpp_w15 *p) {
    func_020d72bc(p->f24);
    if (!p->b4) {
        p->v13();
    }
    func_0205e880(&p->sub);
}
}

#pragma thumb reset
