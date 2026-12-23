// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w17/obj57.h"

#pragma thumb on

struct UnkElem_020577f8 {
    virtual void v0();
};

extern "C" {
u32 iSAudioHeap_GetSize(void *res);
u8 *iSAudioHeap_GetBase(void *res);

s32 iSAL1_AudioManager_DestroyItemsInHeap(UnkObj_w17 *o, void *res, u32 len) {
    u8 *lo;
    u8 *hi;
    if (res == NULL) {
        return 1;
    }
    if (len == 0) {
        return 1;
    }
    if (iSAudioHeap_GetSize(res) == 0) {
        return 1;
    }
    lo = iSAudioHeap_GetBase(res);
    hi = lo + (iSAudioHeap_GetSize(res) - 1);
    o->v29(3);
    o->set[3].cur = -1;
    while (PtrSet_w17_Next(&o->set[3], &o->set[3].cur)) {
        UnkElem_020577f8 *e = (UnkElem_020577f8 *)PtrSet_w17_Get(&o->set[3]);
        if (e != NULL && (u8 *)e >= lo && (u8 *)e <= hi) {
            s32 j;
            e->v0();
            for (j = o->set[3].cur; j < o->set[3].cap - 1; j++) {
                o->set[3].arr[j] = o->set[3].arr[j + 1];
            }
            o->set[3].arr[o->set[3].cap - 1] = 0;
            if (o->set[3].cur >= 0) {
                o->set[3].cur--;
            }
            o->set[3].count--;
        }
    }
    o->v2a(3);
    return 0;
}
}

#pragma thumb reset
