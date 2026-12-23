#include <nitro/types.h>

typedef struct {
    u8 pad0[0xacc];
    u8 facc;
} UnkRacer_02030334;

typedef struct {
    u8 pad0[0x774];
    s32 f774;
} UnkStruct_02030334;

extern UnkRacer_02030334 *gRacers[];

#pragma thumb on
s32 Race_CountNotFinished(UnkStruct_02030334 *o)
{
    s32 n = 0;
    s32 i;
    for (i = 0; i < o->f774; i++) {
        if (gRacers[i]->facc == 0) {
            n++;
        }
    }
    return n;
}
#pragma thumb reset
