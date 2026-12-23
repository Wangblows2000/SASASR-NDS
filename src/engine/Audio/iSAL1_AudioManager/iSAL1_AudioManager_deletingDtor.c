// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

#include "w17/obj57.h"
typedef UnkObj_w17 UnkObj_02057228;

extern "C" {
extern u8 iSAL1_AudioManager_vtable[];
void iSAL1_Item_dtorBase(UnkObj_02057228 *o);
void _ZdlPv(void *p);

UnkObj_02057228 *iSAL1_AudioManager_deletingDtor(UnkObj_02057228 *o) {
    *(void **)o = iSAL1_AudioManager_vtable;
    o->v2b();
    o->set[4].arr = 0; o->set[4].count = 0; o->set[4].cap = 0; o->set[4].cur = 0;
    o->set[3].arr = 0; o->set[3].count = 0; o->set[3].cap = 0; o->set[3].cur = 0;
    o->set[2].arr = 0; o->set[2].count = 0; o->set[2].cap = 0; o->set[2].cur = 0;
    o->set[1].arr = 0; o->set[1].count = 0; o->set[1].cap = 0; o->set[1].cur = 0;
    o->set[0].arr = 0; o->set[0].count = 0; o->set[0].cap = 0; o->set[0].cur = 0;
    iSAL1_Item_dtorBase(o);
    _ZdlPv(o);
    return o;
}
}

#pragma thumb reset
