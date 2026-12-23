#include <nitro/types.h>

typedef struct {
    s32 f0;
    s32 tab[12];
} UnkStruct_020208cc;

#pragma thumb on

void RacerCounters_Init(UnkStruct_020208cc *p, s32 v)
{
    s32 i;
    p->f0 = v;
    for (i = 0; i < 12; i++)
        p->tab[i] = 0;
}

#pragma thumb reset
