// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w15/sglcpp.h"

#pragma thumb on

extern "C" {
void func_020d72bc(void *m);
void func_020d72f8(void *m);
s32 func_0205e680(UnkSglSub_w15 *s, s32 a, s32 b);

s32 func_02053e20(UnkSglCpp_w15 *p, s32 a, s32 b) {
    s32 r;
    func_020d72bc(p->f24);
    if (!p->b4) {
        p->v13();
    }
    r = func_0205e680(&p->sub, a, b);
    func_020d72f8(p->f24);
    return r;
}
}

#pragma thumb reset
