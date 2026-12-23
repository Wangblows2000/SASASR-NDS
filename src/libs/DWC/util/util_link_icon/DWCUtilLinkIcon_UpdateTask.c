#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 attr3; } OamAttr;
typedef struct { OamAttr *oam; void *task; s8 x8; } UnkStruct_02120278;
typedef struct { u8 frame[4]; } UnkStruct_020fd4fc;

extern UnkStruct_02120278 *sWork_util_link_icon;
extern UnkStruct_020fd4fc kCells_util_link_icon[];
int WM_GetAllowedChannel(void);
int WM_GetLinkLevel(void);
void DWCUtilCell_CopyToOam(int a, int b, OamAttr *o);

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
    DWCUtilCell_CopyToOam(0, kCells_util_link_icon[sWork_util_link_icon->x8].frame[frame], sWork_util_link_icon->oam);
    sWork_util_link_icon->oam->attr01 = (sWork_util_link_icon->oam->attr01 & 0xfe00ff00) | 0x00e50026;
    sWork_util_link_icon->oam->attr2 = (sWork_util_link_icon->oam->attr2 & ~0xc00) | (2 << 10);
}

#pragma thumb reset
