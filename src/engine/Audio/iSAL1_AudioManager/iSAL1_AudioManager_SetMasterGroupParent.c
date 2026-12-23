// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w17/obj57.h"

#pragma thumb on

extern "C" {
s32 iSAL1_Item_GetId(void *p);
s32 iSAL1_Group_SetParent(void *a, void *b);

s32 iSAL1_AudioManager_SetMasterGroupParent(UnkObj_w17 *o, s32 ka, s32 kb) {
    void *a = 0;
    void *b = 0;
    s32 ret;
    o->v29(2);
    o->set[2].cur = -1;
    while (PtrSet_w17_Next(&o->set[2], &o->set[2].cur)) {
        void *e = PtrSet_w17_Get(&o->set[2]);
        if (ka == iSAL1_Item_GetId(e)) {
            a = e;
        } else if (kb == iSAL1_Item_GetId(e)) {
            b = e;
        }
        if (a != 0 && b != 0) {
            break;
        }
    }
    o->v2a(2);
    ret = 2;
    if (a == 0) {
        return ret;
    }
    if (b != 0) {
        ret = iSAL1_Group_SetParent(a, b);
    }
    return ret;
}
}

#pragma thumb reset
