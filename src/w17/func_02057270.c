// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

#include "w17/obj57.h"
typedef UnkObj_w17 UnkObj_02057228;

extern "C" {
extern u8 data_02109478[];
void func_02058f54(UnkObj_02057228 *o);
void func_02038344(void *p);

UnkObj_02057228 *func_02057270(UnkObj_02057228 *o) {
    *(void **)o = data_02109478;
    o->v2b();
    o->set[4].arr = 0; o->set[4].count = 0; o->set[4].cap = 0; o->set[4].cur = 0;
    o->set[3].arr = 0; o->set[3].count = 0; o->set[3].cap = 0; o->set[3].cur = 0;
    o->set[2].arr = 0; o->set[2].count = 0; o->set[2].cap = 0; o->set[2].cur = 0;
    o->set[1].arr = 0; o->set[1].count = 0; o->set[1].cap = 0; o->set[1].cur = 0;
    o->set[0].arr = 0; o->set[0].count = 0; o->set[0].cap = 0; o->set[0].cur = 0;
    func_02058f54(o);
    func_02038344(o);
    return o;
}
}

#pragma thumb reset
