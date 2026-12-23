#include <nitro/types.h>
#include "w30/oamobj.h"

#pragma thumb on

static inline void SetModePal_0208c8d8(UnkOam_W30 *p, u32 mode, u32 pal) {
    p->attr01 = (p->attr01 & 0xfffff3ff) | (mode << 10);
    p->attr2 = (p->attr2 & 0xffff0fff) | (pal << 12);
}

void DWCUtilObj_SetModeAndPalette(UnkOamObj_W30 *o, s32 idx, u32 mode, u32 pal) {
    UnkOam_W30 *oam = o->oam;
    s32 i;
    if (idx >= 0) {
        SetModePal_0208c8d8(&oam[idx], mode, pal);
        return;
    }
    for (i = 0; i < o->count; i++) {
        SetModePal_0208c8d8(&oam[i], mode, pal);
    }
}

#pragma thumb reset
