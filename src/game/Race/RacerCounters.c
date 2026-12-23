#include <nitro/types.h>
#include "game/Race/RacerCounters.h"
#include "game/Race/GameMode.h"
#include "game/Racer/Racer.h"

#pragma thumb on

void RacerCounters_Init(RacerCounters *p, s32 v)
{
    s32 i;
    p->racer = (Racer *)v;
    for (i = 0; i < 12; i++)
        p->values[i] = 0;
}

void RacerCounters_Set(UnkStruct_020208e0 *p, s32 idx, u32 val, BOOL force) {
    if (force || p->f0[0xacc] == 0) {
        p->vals[idx] = val;
    }
}

void RacerCounters_Add(UnkStruct_02020900 *p, s32 idx, s32 delta) {
    if (p->f0[0xacc] == 0) {
        if ((p->vals[idx] += delta) < 0) {
            p->vals[idx] = 0;
        }
    }
}

#pragma thumb reset

