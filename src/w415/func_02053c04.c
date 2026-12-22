// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w15/sglcpp.h"

#pragma thumb on
#pragma opt_propagation off

extern "C" void func_02053c04(s32 a) {
    if (data_02118a40.inst == NULL) {
        UnkSgl_w15 *p = (UnkSgl_w15 *)func_02038334(0x3c, data_02118a80);
        if (p) {
            UnkSglSub_w15 *s;
            void *v;
            p->vt = (UnkSglVt_w15 *)data_021088b8;
            p->b4 = 0;
            v = data_02108960;
            p->sub.vt = data_0210889c;
            s = &p->sub;
            s->f8 = v;
            s->fc = data_0210888c;
            p->sub.vt = data_0210a4e0;
            func_020d72a0(p->f24);
            p->vt = (UnkSglVt_w15 *)data_02108910;
        }
        data_02118a40.inst = p;
        ((UnkSglCpp_w15 *)p)->v13();
    }
    ((UnkSglCpp_w15 *)data_02118a40.inst)->v04(a);
}

#pragma thumb reset
