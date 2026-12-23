#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 attr3; } OamAttr;
typedef struct { void *task; OamAttr *oam; u8 x8; u8 x9; } UnkStruct_02120224;

extern UnkStruct_02120224 *sWork_util_icon;
extern u8 kDWCUtilIconPalettes[];
void *DWCUtilHeap_Alloc(u32 size, int align);
OamAttr *DWCUtilCell_CreateOam(int a, int b);
void *DWCUtilTask_Add(int a, void (*fn)(void *), int b, int prio);
void DWCUtilIcon_Task(void *task);

static inline void setpal(OamAttr *o, int pal) {
    o->attr01 &= ~0xc00;
    o->attr2 = (o->attr2 & ~0xf000) | (pal << 12);
}

void DWCUtilIcon_Create(int idx) {
    sWork_util_icon = DWCUtilHeap_Alloc(0xc, 4);
    sWork_util_icon->x8 = idx;
    sWork_util_icon->oam = DWCUtilCell_CreateOam(0, 0x47);
    sWork_util_icon->oam->attr2 = (sWork_util_icon->oam->attr2 & ~0xc00) | (1 << 10);
    setpal(sWork_util_icon->oam, kDWCUtilIconPalettes[idx]);
    sWork_util_icon->oam->attr01 = (sWork_util_icon->oam->attr01 & 0xfe00ff00) | 0x00e6008b;
    sWork_util_icon->task = DWCUtilTask_Add(1, DWCUtilIcon_Task, 0, 0x78);
}

#pragma thumb reset
