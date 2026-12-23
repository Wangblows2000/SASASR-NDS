#include <nitro/types.h>
#include "libs/DWC/util/util_icon.h"
#include "libs/DWC/util/util_cell.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSystem/g2d/types.h"

#pragma thumb on

static inline void setpal(GXOamAttr *o, int pal) {
    o->attr01 &= ~0xc00;
    o->attr2 = (o->attr2 & ~0xf000) | (pal << 12);
}

void DWCUtilIcon_Task(void *task) {
    int frame;
    sWork_util_icon->frame = FX_ModS32(sWork_util_icon->frame + 1, 0x28);
    frame = FX_DivS32(sWork_util_icon->frame, 5) + 0x47;
    DWCUtilCell_CopyToOam(0, frame, (u8 *)sWork_util_icon->oam);
    sWork_util_icon->oam->attr2 = (sWork_util_icon->oam->attr2 & ~0xc00) | (1 << 10);
    setpal(sWork_util_icon->oam, kDWCUtilIconPalettes[sWork_util_icon->palette]);
    sWork_util_icon->oam->attr01 = (sWork_util_icon->oam->attr01 & 0xfe00ff00) | 0x00e6008b;
}

#pragma thumb reset
