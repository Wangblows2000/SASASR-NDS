#include <nitro/types.h>

typedef struct {
    u8 pad0[0x834];
    s32 f834;
} UnkRacer_02031e64;

typedef struct {
    u8 pad0[0x774];
    s32 f774;
} UnkStruct_02031e64;

extern UnkRacer_02031e64 *gRacers[];

#pragma thumb on
UnkRacer_02031e64 *Race_GetLocalRacer(UnkStruct_02031e64 *o)
{
    s32 i;
    for (i = 0; i < o->f774; i++) {
        if (gRacers[i]->f834 == 0) {
            return gRacers[i];
        }
    }
    return gRacers[0];
}
#pragma thumb reset
