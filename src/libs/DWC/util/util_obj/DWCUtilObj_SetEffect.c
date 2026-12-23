#include <nitro/types.h>
#include "w30/oamobj.h"

#pragma thumb on

void DWCUtilObj_SetEffect(UnkOamObj_W30 *o, s32 idx, u32 mode, u32 aff) {
    UnkOam_W30 *oam = o->oam;
    s32 i;
    if (idx >= 0) {
        if (mode != 0x100 && mode != 0x300) {
            oam[idx].attr01 = (oam[idx].attr01 & 0xc1fffcff) | mode;
        } else {
            oam[idx].attr01 = mode | (oam[idx].attr01 & 0xc1fffcff) | (aff << 25);
        }
        return;
    }
    for (i = 0; i < o->count; i++) {
        if (mode != 0x100 && mode != 0x300) {
            oam[i].attr01 = (oam[i].attr01 & 0xc1fffcff) | mode;
        } else {
            oam[i].attr01 = (oam[i].attr01 & 0xc1fffcff) | mode | (aff << 25);
        }
    }
}

#pragma thumb reset
