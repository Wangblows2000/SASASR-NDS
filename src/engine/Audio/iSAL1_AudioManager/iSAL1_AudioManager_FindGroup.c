// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w17/obj57.h"

#pragma thumb on

extern "C" {
s32 iSAL1_Item_GetId(void *e);

void *iSAL1_AudioManager_FindGroup(UnkObj_w17 *o, s32 id) {
    o->v29(2);
    o->set[2].cur = -1;
    while (PtrSet_w17_Next(&o->set[2], &o->set[2].cur)) {
        void *e = PtrSet_w17_Get(&o->set[2]);
        if (e != 0 && id == iSAL1_Item_GetId(e)) {
            o->v2a(2);
            return e;
        }
    }
    o->v2a(2);
    o->v29(1);
    o->set[1].cur = -1;
    while (PtrSet_w17_Next(&o->set[1], &o->set[1].cur)) {
        void *e = PtrSet_w17_Get(&o->set[1]);
        if (e != 0 && id == iSAL1_Item_GetId(e)) {
            o->v2a(1);
            return e;
        }
    }
    o->v2a(1);
    return 0;
}
}

#pragma thumb reset
