// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w17/obj57.h"
#include "w17/item.h"

#pragma thumb on

extern "C" s32 iSAL1_AudioManager_ReleaseStreamer(UnkObj_w17 *o, UnkItem_w17 *item) {
    u8 found = FALSE;
    UnkItem_w17 *e = 0;
    o->v29(4);
    o->set[4].cur = -1;
    while (PtrSet_w17_Next(&o->set[4], &o->set[4].cur)) {
        e = (UnkItem_w17 *)PtrSet_w17_Get(&o->set[4]);
        if (e == item) {
            found = TRUE;
            break;
        }
    }
    o->v2a(4);
    if (found == TRUE) {
        return e->v18();
    }
    return 0x15;
}

#pragma thumb reset
