#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 attr3; } OamAttr;
typedef struct { OamAttr *oam; void *task; u8 x8; } UnkStruct_02120278;
typedef struct { u8 x0; u8 x1; u8 x2; u8 x3; } UnkStruct_020fd4fc;

extern UnkStruct_02120278 *sWork_util_link_icon;
extern UnkStruct_020fd4fc kCells_util_link_icon[];
void *DWCUtilHeap_Alloc(u32 size, int align);
OamAttr *DWCUtilCell_CreateOam(int a, int b);
void *DWCUtilTask_Add(int a, void (*fn)(void *), int b, int prio);
void DWCUtilLinkIcon_UpdateTask(void *task);

void DWCUtilLinkIcon_Create(int idx) {
    if (sWork_util_link_icon == NULL) {
        sWork_util_link_icon = DWCUtilHeap_Alloc(0xc, 4);
        sWork_util_link_icon->x8 = idx;
        sWork_util_link_icon->oam = DWCUtilCell_CreateOam(0, kCells_util_link_icon[idx].x0);
        sWork_util_link_icon->oam->attr01 = (sWork_util_link_icon->oam->attr01 & 0xfe00ff00) | 0x00e50026;
        sWork_util_link_icon->oam->attr2 = (sWork_util_link_icon->oam->attr2 & ~0xc00) | (2 << 10);
        sWork_util_link_icon->task = DWCUtilTask_Add(0, DWCUtilLinkIcon_UpdateTask, 0, 0x78);
    }
}

#pragma thumb reset
