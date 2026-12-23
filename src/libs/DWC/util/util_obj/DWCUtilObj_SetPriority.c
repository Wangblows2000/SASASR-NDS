#include <nitro/types.h>
#include "w30/oamobj.h"

#pragma thumb on

static inline void SetPrio(UnkOam_W30 *p, u32 prio) {
    p->attr2 = (p->attr2 & 0xfffff3ff) | (prio << 10);
}

void DWCUtilObj_SetPriority(UnkOamObj_W30 *o, s32 idx, u32 prio) {
    UnkOam_W30 *oam = o->oam;
    s32 i;
    if (idx >= 0) {
        SetPrio(&oam[idx], prio);
        return;
    }
    for (i = 0; i < o->count; i++) {
        SetPrio(&oam[i], prio);
    }
}

#pragma thumb reset
