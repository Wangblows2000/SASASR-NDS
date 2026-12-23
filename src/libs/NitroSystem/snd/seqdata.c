#include <nitro/types.h>
#include "libs/NitroSystem/snd/seqdata.h"

#pragma thumb on

UnkEnt_020c93b8 *NNSi_SndSeqArcGetSeqInfo(UnkStruct_020c93b8 *o, s32 i) {
    UnkEnt_020c93b8 *e;
    if (i < 0) {
        return 0;
    }
    if (i >= o->count) {
        return 0;
    }
    e = &o->tab[i];
    if (e->id == -1) {
        e = 0;
    }
    return e;
}

#pragma thumb reset
