#include <nitro/types.h>

typedef struct {
    u8 pad0[0xacc];
    u8 facc;
} UnkRacer_02031f28;

typedef struct {
    u8 pad0[0x774];
    s32 f774;
} UnkStruct_02031f28;

extern UnkRacer_02031f28 *gRacers[];

void Racer_UpdateRacePosition(UnkRacer_02031f28 *);
BOOL Racer_IsDisconnected(UnkRacer_02031f28 *);

#pragma thumb on
s32 Race_CountStillRacing(UnkStruct_02031f28 *o)
{
    s32 n = 0;
    s32 i;
    UnkRacer_02031f28 *r;
    for (i = 0; i < o->f774; i++) {
        r = gRacers[i];
        Racer_UpdateRacePosition(r);
        if (r->facc == 0 && !Racer_IsDisconnected(r)) {
            n++;
        }
    }
    return n;
}
#pragma thumb reset
