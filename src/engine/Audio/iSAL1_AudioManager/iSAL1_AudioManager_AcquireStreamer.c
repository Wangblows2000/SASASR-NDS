// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w17/obj57.h"
#include "w17/item.h"

#pragma thumb on

extern "C" {
BOOL iSAL1_Streamer_GetState(UnkItem_w17 *p);

s32 iSAL1_AudioManager_AcquireStreamer(UnkObj_w17 *o, UnkItem_w17 **out) {
    u8 found = FALSE;
    UnkItem_w17 *e = 0;
    o->v29(4);
    o->set[4].cur = -1;
    while (PtrSet_w17_Next(&o->set[4], &o->set[4].cur)) {
        e = (UnkItem_w17 *)PtrSet_w17_Get(&o->set[4]);
        if (!iSAL1_Streamer_GetState(e)) {
            found = TRUE;
            break;
        }
    }
    o->v2a(4);
    if (found == TRUE) {
        e->v17();
        *out = e;
        return 0;
    }
    return 0x10;
}
}

#pragma thumb reset
