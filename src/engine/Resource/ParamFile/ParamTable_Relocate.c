#include <nitro/types.h>
#include "w9/kset.h"

#pragma thumb on

typedef struct UnkStruct_0203ae94 {
    u8 unk0[0xc];
    u32 kC;
    u32 k10;
    u32 k14;
    u32 k18;
} UnkStruct_0203ae94;

void ParamTable_Relocate(UnkStruct_0203ae94 *ids, u32 base, W9KSet *s) {
    u32 n = s->count;
    u32 i;
    for (i = 0; i < n; i++) {
        W9KTab *t;
        u32 m;
        u32 j;
        s->objs[i] = (W9KTab *)(base + (u32)s->objs[i]);
        t = s->objs[i];
        m = t->count;
        for (j = 0; j < m; j++) {
            u32 k = t->ents[j].unk4;
            if (k != ids->kC && k != ids->k14 && k != ids->k18 && k == ids->k10) {
                t->ents[j].value += base;
            }
        }
    }
}

#pragma thumb reset
