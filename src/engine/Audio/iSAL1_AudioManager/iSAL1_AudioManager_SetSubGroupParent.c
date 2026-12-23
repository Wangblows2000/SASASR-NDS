// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w17/obj57.h"

#pragma thumb on

extern "C" {
s32 iSAL1_Item_GetId(void *p);
s32 iSAL1_Group_SetParent(void *a, void *b);

s32 iSAL1_AudioManager_SetSubGroupParent(UnkObj_w17 *o, s32 ka, s32 kb) {
    void *a = 0;
    void *b = 0;
    o->v29(1);
    o->set[1].cur = -1;
    while (PtrSet_w17_Next(&o->set[1], &o->set[1].cur)) {
        void *e = PtrSet_w17_Get(&o->set[1]);
        if (ka == iSAL1_Item_GetId(e)) {
            a = e;
        } else if (kb == iSAL1_Item_GetId(e)) {
            b = e;
        }
        if (a != 0 && b != 0) {
            break;
        }
    }
    o->v2a(1);
    if (a == 0) {
        return 2;
    }
    if (b == 0) {
        return 2;
    }
    return iSAL1_Group_SetParent(a, b);
}
}

#pragma thumb reset
