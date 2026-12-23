// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w17/obj57.h"

#pragma thumb on

extern "C" {
const char *iSAL1_Item_GetName(void *p);
s32 AudioUtil_StrCmp(const char *a, const char *b);

void *iSAL1_AudioManager_FindSceneItemByName(UnkObj_w17 *o, const char *name) {
    o->v29(3);
    o->set[3].cur = -1;
    while (PtrSet_w17_Next(&o->set[3], &o->set[3].cur)) {
        void *e = PtrSet_w17_Get(&o->set[3]);
        if (AudioUtil_StrCmp(iSAL1_Item_GetName(e), name) == 0) {
            o->v2a(3);
            return e;
        }
    }
    o->v2a(3);
    return 0;
}
}

#pragma thumb reset
