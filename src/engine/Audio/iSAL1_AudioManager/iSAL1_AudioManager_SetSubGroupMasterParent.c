// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w17/obj57.h"

#pragma thumb on

extern "C" {
s32 iSAL1_Item_GetId(void *e);
s32 iSAL1_Group_SetParent(void *a, void *b);
}

static inline BOOL Find_02057ec8(UnkObj_w17 *o, s32 k, s32 id, void **out) {
    u8 found = FALSE;
    void *e = 0;
    o->v29(k);
    o->set[k].cur = -1;
    while (PtrSet_w17_Next(&o->set[k], &o->set[k].cur)) {
        e = PtrSet_w17_Get(&o->set[k]);
        if (id == iSAL1_Item_GetId(e)) {
            found = TRUE;
            break;
        }
    }
    o->v2a(k);
    *out = e;
    return found;
}

extern "C" s32 iSAL1_AudioManager_SetSubGroupMasterParent(UnkObj_w17 *o, s32 idA, s32 idB) {
    void *a;
    void *b;
    if (!Find_02057ec8(o, 1, idA, &a)) {
        return 2;
    }
    if (!Find_02057ec8(o, 2, idB, &b)) {
        return 2;
    }
    return iSAL1_Group_SetParent(a, b);
}

#pragma thumb reset
