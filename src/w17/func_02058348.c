// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w17/obj57.h"

#pragma thumb on

extern "C" {
s32 func_02058f90(void *p);

void *func_02058348(UnkObj_w17 *o, s32 id) {
    o->v29(3);
    o->set[3].cur = -1;
    while (PtrSet_w17_Next(&o->set[3], &o->set[3].cur)) {
        void *e = PtrSet_w17_Get(&o->set[3]);
        if (e != 0 && func_02058f90(e) == id) {
            o->v2a(3);
            return e;
        }
    }
    o->v2a(3);
    return 0;
}
}

#pragma thumb reset
