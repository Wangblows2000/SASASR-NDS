#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 attr3; } OamAttr;
typedef struct { void *task; OamAttr *oam; u8 x8; u8 x9; } UnkStruct_02120224;

extern UnkStruct_02120224 *sWork_util_icon;
extern u8 kDWCUtilIconPalettes[];
int FX_ModS32(int a, int b);
int FX_DivS32(int a, int b);
void DWCUtilCell_CopyToOam(int a, int b, OamAttr *o);

static inline void setpal(OamAttr *o, int pal) {
    o->attr01 &= ~0xc00;
    o->attr2 = (o->attr2 & ~0xf000) | (pal << 12);
}

void DWCUtilIcon_Task(void *task) {
    int frame;
    sWork_util_icon->x9 = FX_ModS32(sWork_util_icon->x9 + 1, 0x28);
    frame = FX_DivS32(sWork_util_icon->x9, 5) + 0x47;
    DWCUtilCell_CopyToOam(0, frame, sWork_util_icon->oam);
    sWork_util_icon->oam->attr2 = (sWork_util_icon->oam->attr2 & ~0xc00) | (1 << 10);
    setpal(sWork_util_icon->oam, kDWCUtilIconPalettes[sWork_util_icon->x8]);
    sWork_util_icon->oam->attr01 = (sWork_util_icon->oam->attr01 & 0xfe00ff00) | 0x00e6008b;
}

#pragma thumb reset
