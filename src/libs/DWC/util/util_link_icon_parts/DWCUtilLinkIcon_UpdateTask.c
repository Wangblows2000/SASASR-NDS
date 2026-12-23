#include <nitro/types.h>
#include "libs/DWC/util/util_link_icon.h"
#include "libs/DWC/util/util_cell.h"
#include "libs/NitroSDK/wm/wm_sync.h"
#include "libs/NitroSystem/g2d/types.h"

typedef struct UnkStruct_020fd4fc_DWCUtilLinkIcon_UpdateTask UnkStruct_020fd4fc_DWCUtilLinkIcon_UpdateTask;

struct UnkStruct_020fd4fc_DWCUtilLinkIcon_UpdateTask { u8 frame[4]; };

#pragma thumb on

#define REG_IME (*(vu16 *)0x04000208)

static inline u16 irq_disable(void) {
    u16 old = REG_IME;
    REG_IME = 0;
    return old;
}

static inline u16 irq_restore(u16 v) {
    u16 old = REG_IME;
    REG_IME = v;
    return old;
}

void DWCUtilLinkIcon_UpdateTask(void *task) {
    int frame = 0;
    u16 ime = irq_disable();
    if (WM_GetAllowedChannel() != 0x8000) {
        frame = WM_GetLinkLevel();
    }
    irq_restore(ime);
    DWCUtilCell_CopyToOam(0, ((UnkStruct_020fd4fc_DWCUtilLinkIcon_UpdateTask *)kCells_util_link_icon)[sWork_util_link_icon->kind].frame[frame], (u8 *)sWork_util_link_icon->oam);
    sWork_util_link_icon->oam->attr01 = (sWork_util_link_icon->oam->attr01 & 0xfe00ff00) | 0x00e50026;
    sWork_util_link_icon->oam->attr2 = (sWork_util_link_icon->oam->attr2 & ~0xc00) | (2 << 10);
}

#pragma thumb reset
