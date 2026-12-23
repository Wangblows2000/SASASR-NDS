#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 id;
    u32 a;
    u32 b;
} UnkEnt_020c93b8;

typedef struct {
    u8 pad0[0x1c];
    u32 count;
    UnkEnt_020c93b8 tab[1];
} UnkStruct_020c93b8;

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
