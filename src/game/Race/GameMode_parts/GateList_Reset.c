#include <nitro/types.h>
#include "game/Race/GameMode.h"

/* Object list used by GateList_Reset..func_02021xxx. */

#pragma thumb on

void GateList_Reset(GateList *p) {
    s32 i;
    for (i = 0; i < 100; i++) {
        p->passed[i] = 0;
        p->items[i] = NULL;
    }
    p->count = 0;
    p->passedCount = 0;
}

#pragma thumb reset
