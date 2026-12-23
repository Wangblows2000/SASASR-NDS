// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w15/sglcpp.h"

#pragma thumb on
#pragma opt_propagation off

extern "C" void ScriptHeap_Alloc(s32 a) {
    if (sScriptHeap.inst == NULL) {
        UnkSgl_w15 *p = (UnkSgl_w15 *)_ZnwmPv(0x3c, sScriptHeapStorage);
        if (p) {
            UnkSglSub_w15 *s;
            void *v;
            p->vt = (UnkSglVt_w15 *)LockedHeap_vtable;
            p->b4 = 0;
            v = data_02108960;
            p->sub.vt = Allocator_vtable;
            s = &p->sub;
            s->f8 = v;
            s->fc = data_0210888c;
            p->sub.vt = BlockHeap_vtable;
            OS_InitMutex(p->f24);
            p->vt = (UnkSglVt_w15 *)ScriptHeap_vtable;
        }
        sScriptHeap.inst = p;
        ((UnkSglCpp_w15 *)p)->v13();
    }
    ((UnkSglCpp_w15 *)sScriptHeap.inst)->v00(a);
}

#pragma thumb reset
