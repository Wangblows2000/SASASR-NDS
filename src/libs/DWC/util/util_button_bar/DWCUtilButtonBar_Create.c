#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *obj[2];
    void *x8;
    void *xc;
    void *x10;
    u16 x14;
    s8 x16;
    u8 x17;
} UnkStruct_02120228;
extern UnkStruct_02120228 *sWork_util_button_bar;
extern u8 kDWCUtilButtonCounts[];
extern u8 kDWCUtilButtonCells[][2];
void *DWCUtilHeap_Alloc(u32 size, int align);
void *DWCUtilCell_CreateObj(int a, int b, int c);
void DWCUtilObj_SetPriority(void *obj, int a, int b);
void DWCUtilButtonBar_SetY(int y);
void *DWCUtilTask_Add(int a, void (*fn)(void *), int b, int prio);
void DWCUtilButtonBar_TaskSlideIn(void *task);

void DWCUtilButtonBar_Create(int idx) {
    int n = kDWCUtilButtonCounts[idx];
    int i;
    sWork_util_button_bar = DWCUtilHeap_Alloc(0x1c, 4);
    sWork_util_button_bar->x16 = -2;
    sWork_util_button_bar->x17 = idx;
    for (i = 0; i < n; i++) {
        sWork_util_button_bar->obj[i] = DWCUtilCell_CreateObj(0, kDWCUtilButtonCells[idx][i], 1);
        DWCUtilObj_SetPriority(sWork_util_button_bar->obj[i], -1, 1);
    }
    sWork_util_button_bar->x8 = DWCUtilCell_CreateObj(0, 1, 1);
    DWCUtilObj_SetPriority(sWork_util_button_bar->x8, -1, 1);
    DWCUtilButtonBar_SetY(0xc0);
    sWork_util_button_bar->xc = DWCUtilTask_Add(0, DWCUtilButtonBar_TaskSlideIn, 0, 0x78);
}

#pragma thumb reset
